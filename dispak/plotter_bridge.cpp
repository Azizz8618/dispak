/*
 * Minimal C bridge to the proven Dubna plotter back end.
 * See the MIT license notice in plotter.h for the copied back end.
 */
#include "plotter_bridge.h"

#include "plotter.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#define DUBNA_DEVICE_CALCOMP   0
#define DUBNA_DEVICE_TEKTRONIX 1
#define DUBNA_DEVICE_WATANABE  2

/* One process, one plotter: a dispak run handles one batch of tasks. */
static Plotter dubna_plotter;

enum PlotterKind {
    PLOTTER_NONE,
    PLOTTER_BENSON,
    PLOTTER_RPG,
};

static PlotterKind selected_plotter = PLOTTER_NONE;

extern "C" void
dubna_plot_put(int device, unsigned char byte)
{
        switch (device) {
        case DUBNA_DEVICE_TEKTRONIX:
                dubna_plotter.tektronix_putch((char) byte);
                break;
        case DUBNA_DEVICE_WATANABE:
                dubna_plotter.watanabe_putch((char) byte);
                break;
        case DUBNA_DEVICE_CALCOMP:
        default:
                dubna_plotter.calcomp_putch((char) byte);
                break;
        }
}

extern "C" void
dubna_plot_page(void)
{
        dubna_plotter.change_page(false);
}

extern "C" void
dubna_plot_finish(int keep_raw)
{
        dubna_plotter.finish(keep_raw != 0);
}

namespace {

using RpgPoint = std::pair<double, double>;

struct RpgStroke {
    int pen;
    std::vector<RpgPoint> points;
};

std::vector<RpgStroke> rpg_strokes;
std::vector<unsigned char> rpg_raw;
std::vector<RpgPoint> rpg_current_points;
int rpg_pen = 1;
int rpg_drawing_pen = 1;
bool rpg_pen_down = false;
bool rpg_drawing = false;
bool rpg_frame_mode = false;
unsigned rpg_dx_lo = 0;
unsigned rpg_dx_hi = 0;
unsigned rpg_dy_lo = 0;
unsigned rpg_dy_hi = 0;
double rpg_x = 0.0;
double rpg_y = 0.0;

void
rpg_flush_stroke(void)
{
    if (rpg_drawing && rpg_current_points.size() >= 2) {
        RpgStroke stroke;
        stroke.pen = rpg_drawing_pen;
        stroke.points = rpg_current_points;
        rpg_strokes.push_back(stroke);
    }
    rpg_current_points.clear();
    rpg_drawing = false;
}

void
rpg_emit_svg(void)
{
    rpg_flush_stroke();

    double min_x = 0.0;
    double min_y = 0.0;
    double max_x = 1.0;
    double max_y = 1.0;
    bool first = true;
    for (size_t s = 0; s < rpg_strokes.size(); ++s) {
        const RpgStroke &stroke = rpg_strokes[s];
        for (size_t p = 0; p < stroke.points.size(); ++p) {
            double x = stroke.points[p].first;
            double y = stroke.points[p].second;
            if (first) {
                min_x = max_x = x;
                min_y = max_y = y;
                first = false;
            } else {
                min_x = std::min(min_x, x);
                min_y = std::min(min_y, y);
                max_x = std::max(max_x, x);
                max_y = std::max(max_y, y);
            }
        }
    }

    const double pad = 1.0;
    const double view_x = min_x - pad;
    const double view_y = min_y - pad;
    const double view_w = (max_x - min_x) + 2.0 * pad;
    const double view_h = (max_y - min_y) + 2.0 * pad;
    static const char *colors[] = { "black", "black", "red", "blue" };

    std::ofstream raw("rpg.out", std::ios::binary);
    for (size_t i = 0; i < rpg_raw.size(); ++i) {
        raw.put((char)rpg_raw[i]);
    }

    std::ofstream out("rpg.svg");
    out << "<?xml version=\"1.0\" encoding=\"utf-8\" ?>\n"
        << "<svg xmlns=\"http://www.w3.org/2000/svg\""
        << " width=\"" << view_w << "\" height=\"" << view_h
        << "\" viewBox=\"" << view_x << ' ' << view_y << ' '
        << view_w << ' ' << view_h << "\">\n"
        << "<g fill=\"none\" stroke-linecap=\"round\" stroke-linejoin=\"round\""
        << " stroke-width=\"1\">\n";

    for (size_t s = 0; s < rpg_strokes.size(); ++s) {
        const RpgStroke &stroke = rpg_strokes[s];
        int pen = stroke.pen;
        if (pen < 1 || pen > 3)
            pen = 1;
        std::ostringstream d;
        d << 'M' << ' ' << stroke.points[0].first << ' ' << stroke.points[0].second;
        for (size_t p = 1; p < stroke.points.size(); ++p)
            d << " L " << stroke.points[p].first << ' ' << stroke.points[p].second;
        out << "<path stroke=\"" << colors[pen] << "\" d=\"" << d.str() << "\"/>\n";
    }
    out << "</g>\n</svg>\n";
}

} /* namespace */

extern "C" int
plotter_set(const char *name)
{
    if (name == 0)
        return -1;
    if (std::strcmp(name, "benson") == 0) {
        selected_plotter = PLOTTER_BENSON;
        return 0;
    }
    if (std::strcmp(name, "rpg") == 0) {
        selected_plotter = PLOTTER_RPG;
        return 0;
    }
    if (std::strcmp(name, "none") == 0) {
        selected_plotter = PLOTTER_NONE;
        return 0;
    }
    return -1;
}

extern "C" int
plotter_benson_mode(void)
{
    if (selected_plotter != PLOTTER_NONE)
        return selected_plotter == PLOTTER_BENSON;
    const char *env = std::getenv("BESM6_DUDKA_PLOT");
    return env != 0 && std::strcmp(env, "benson") == 0;
}

extern "C" int
plotter_rpg_mode(void)
{
    if (selected_plotter != PLOTTER_NONE)
        return selected_plotter == PLOTTER_RPG;
    const char *env = std::getenv("BESM6_DUDKA_PLOT");
    return env != 0 && std::strcmp(env, "rpg") == 0;
}

void
rpg_move(int dx, int dy)
{
    int moving = (dx != 0 || dy != 0);

    if (rpg_pen_down && moving) {
        if (!rpg_drawing) {
            rpg_current_points.clear();
            rpg_current_points.push_back(RpgPoint(rpg_x, rpg_y));
            rpg_drawing = true;
            rpg_drawing_pen = rpg_pen;
        } else if (rpg_drawing_pen != rpg_pen) {
            rpg_flush_stroke();
            rpg_current_points.push_back(RpgPoint(rpg_x, rpg_y));
            rpg_drawing = true;
            rpg_drawing_pen = rpg_pen;
        }

        rpg_x += dx;
        rpg_y += dy;
        rpg_current_points.push_back(RpgPoint(rpg_x, rpg_y));
    } else {
        rpg_x += dx;
        rpg_y += dy;
    }
}

void
rpg_step_byte(unsigned char command)
{
    unsigned int cmd = command;
    int dx = 0;
    int dy = 0;
    int pen;

    pen = (int)((cmd >> 5) & 3);
    if (pen != 0)
        rpg_pen = pen;

    if (cmd & 0x01)
        dx += 1;
    if (cmd & 0x02)
        dx -= 1;
    if (cmd & 0x04)
        dy += 1;
    if (cmd & 0x08)
        dy -= 1;

    if (cmd & 0x40) {
        rpg_pen_down = false;
        rpg_flush_stroke();
    } else {
        rpg_pen_down = true;
    }

    rpg_move(dx, dy);
}

/* Packed GP4 frames: 011 v5=-DY v4=-DX v2v1=pen; 00 lifts
 * the pen; |DX|/|DY| accumulate in classes 1/5 and 2/6. */
void
rpg_frame_pen(unsigned int v)
{
    int dx;
    int dy;
    unsigned int pen = v & 3;

    dx = (int)(rpg_dx_lo | (rpg_dx_hi << 5));
    dy = (int)(rpg_dy_lo | (rpg_dy_hi << 5));
    if (v & 0x08)
        dx = -dx;
    if (v & 0x10)
        dy = -dy;

    if (pen == 0) {
        rpg_pen_down = false;
        rpg_flush_stroke();
    } else {
        rpg_pen_down = true;
        rpg_pen = (int)pen;
    }

    rpg_move(dx, dy);
    rpg_dx_lo = rpg_dx_hi = rpg_dy_lo = rpg_dy_hi = 0;
}

extern "C" void
rpg_plot_put(unsigned char command)
{
    unsigned int cmd = command;
    unsigned int cls = cmd >> 5;
    unsigned int v = cmd & 0x1f;

    rpg_raw.push_back(command);

    /* Simh BESM-6 RPG GP4 decoder: classes 1/2 or a pen byte
     * select packed-frame mode; classes 5/6 carry high parts. */
    if (cls == 1 || cls == 2 || cls == 3)
        rpg_frame_mode = true;

    if (cls == 3) {
        rpg_frame_pen(v);
        return;
    }

    if (rpg_frame_mode) {
        switch (cls) {
        case 1:
            rpg_dx_lo = v;
            break;
        case 5:
            rpg_dx_hi = v;
            break;
        case 2:
            rpg_dy_lo = v;
            rpg_dx_lo = rpg_dx_hi = 0;
            rpg_dy_hi = 0;
            break;
        case 6:
            rpg_dy_hi = v;
            break;
        default:
            break;
        }
        return;
    }

    rpg_step_byte(command);
}

extern "C" void
rpg_plot_page(void)
{
    rpg_flush_stroke();
}

extern "C" int
rpg_jam(void)
{
    return 0; /* no paper-jam conditions are modeled */
}

extern "C" void
rpg_plot_finish(void)
{
    rpg_emit_svg();
    rpg_raw.clear();
    rpg_strokes.clear();
    rpg_current_points.clear();
    rpg_drawing = false;
    rpg_pen_down = false;
    rpg_x = 0.0;
    rpg_y = 0.0;
    rpg_pen = 1;
    rpg_drawing_pen = 1;
    rpg_frame_mode = false;
    rpg_dx_lo = rpg_dx_hi = rpg_dy_lo = rpg_dy_hi = 0;
}
