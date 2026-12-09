# Graph plotters

Select a backend on the dispak command line:

```sh
dispak --plotter=benson task.b6
dispak --plotter=rpg task.b6
```

Unknown names are rejected. With no `--plotter`, the existing Calcomp/NITI
backend and environment-based Benson selection remain unchanged.

The `BESM6_DUDKA_PLOT` environment variable also accepts `benson` or `rpg`.
An explicit `--plotter` selection takes precedence. `BESM6_DUDKA_TEST=1`
allows supervisor extracodes in test decks; `BESM6_DUDKA_PLOT_KEEP` retains
optional raw output for backends that support it.

## Benson

`--plotter=benson` selects the Benson-501 analogue renderer. It uses the
existing NITI frame path, not a separate Benson decoder. Output is `benson.svg`
and `benson.out`; `plot.dat` is written by the shared NITI frame writer.

Corresponding extracodes in `dispak/extra.c` include:

- `E50 1200` through `E50 1207`, octal `01200` through `01207`;
- `E50 1210`, `E50 1211`, octal `01210`, `01211`;
- `E50 1215`, `E50 1216`, `E50 1217`, octal `01215`, `01216`, `01217`;
- current test hooks `E50 1213`, `E50 1214`, octal `01213`, `01214`;
- printing `УВВ` devices `0155`, `0164`, `0165`, `04102`, and related
  DUDKA/NITI service codes already accepted by `ext_plot()`.

`E50 1211`, octal `01211`, takes a 64-word frame address. The frame layout for
the Benson coordinate route is X, Y, pen, then zero padding; X and Y are in
0.1 mm steps. The original `*CALL OVERLAY*` overlay path is unaffected.

The Benson renderer is marked `[аналог NASA, БЕНСОН-501]` in project
materials. It is not a proof of the original NITI wire protocol.

## RPG

`--plotter=rpg` renders the RPG GP1/GP4 `УК` byte stream. Input is accepted on
`УВВ '170'`, octal `0170`, and `УВВ '171'`, octal `0171`. Output is `rpg.svg`;
raw accepted commands are written to `rpg.out`.

### PL step bytes

One byte per `УВВ 170`, output on GP1, is one RPG `УК` command. The same PL
step-byte layout is accepted on `УВВ 171`, output on GP1/PL1:

| Bit | BESM-6 bit number | Meaning |
| --- | --- | --- |
| `0x01` | 1 | step +X |
| `0x02` | 2 | step -X |
| `0x04` | 3 | step +Y |
| `0x08` | 4 | step -Y |
| `0x30` | 6-5 | pen number 1-3; `0` leaves pen unchanged |
| `0x40` | 7 | pen up; `0` means pen down |
| `0x80` | 8 | step/pen marker accepted by the hardware format |

Final pen-up `0100`, octal, hex `0x40`, flushes the last stroke. Steps are
rendered as SVG line segments; pen number selects black, red, or blue. Each
RPG step is 0.125 mm on the physical plotter; this SVG backend renders one
SVG unit per step, not a physical paper simulation.

### Packed GP4 frames

Packed GP4 `УК` frames are converted into shared rendering output. Frame byte
classes use `vvvvv` as payload:

- `001vvvvv`, class `1`: low five bits of absolute `DX`;
- `101vvvvv`, class `5`: high bits of absolute `DX`;
- `010vvvvv`, class `2`: low five bits of absolute `DY`, starting a frame and
  clearing accumulated X/Y high parts; frames send `DY` before `DX`;
- `110vvvvv`, class `6`: high bits of absolute `DY`;
- `011vvvvv`, class `3`: `v5` sign of `DY`, `v4` sign of `DX`, `v3`
  reserved, `v2v1` pen number 1-3, or pen number `0` for pen up; this
  frame byte supplies the accumulated `DX`/`DY` movement and pen state.

Classes `0`, `4`, and `7` carry no packed-frame information. `v3`
is not used; six-colour output is not implemented. Signed movement is recovered from
the accumulated magnitudes and `v4`/`v5`; pen number remains black/red/blue.

Related accepted RPG extracodes in `ext_plot()`:

- `УВВ '170'`, octal `0170`: output `УК` byte on GP1/PL0;
- `УВВ '171'`, octal `0171`: output `УК` byte on GP1/PL1;
- `УВВ '4102'`, octal `04102`: readiness check. In RPG/GP1 mode returns the
  GP1 bit E12 (`gp1.be`: `УВВ '4102' ... И Е12(М4)`); in Benson mode returns
  E13 (`benson.be`: `увв '4102' ... И Е13`). Exact hardware bit assignment
  remains unverified;
- `УВВ '4170'`, `УВВ '4171'`, `УВВ '4172'`, `УВВ '4173'`, octal
  `04170` through `04173`: jam checks; return `rpg_jam()` (currently zero,
  no jam); no jam conditions are modeled;
- `УВВ '4102'`, `УВВ '4170'`, `УВВ '170'`, `УВВ '171'`, and other listed
  DUDKA/RPG service codes can appear in GP1; `УВВ 170`, `УВВ 171`, and
  `УВВ 4102` follow the currently implemented paths above.

Pen correction, printer `ГРИФ`, wide RPG, six-colour output, multi-page
output, physical paper motion, physical motor control, and paper-jam recovery
are not implemented here.

Sources studied: `re-niti-graph`, `simh/BESM6/doc/ГП.md`, `re-dispak/gp1.be`,
`re-dispak/gp4.be`, `re-dispak/gp3.be`, `re-dispak/dudka.be`, `re-dispak/benson.be`,
`re-dispak/trubka.be`, `re-dispak/gens.be`, `re-dispak/disp70.be`, and the Benson
materials in `re-niti-graph/docs/BENSON-*`.

### GP1 replaces DUDKA tracing (OS Диспак configuration)

In real ОС Диспак-117/А the nonresident ГП1/ГП4 pair is not loaded; instead
the Benson/DUDKA chain handles graphics (`ТРУБКА → ДУДКА → БЕНСОН`). In another
OS Диспак configuration, ГП1 can be loaded as the nonresident instead of DUDKA:

- `trubka.be` compiles with global `∧RPG`. When set, the КУС for the graphics
  exchange zone is the zone `730` КУС (`4073001400000`, ГП1/ГП4 on лист `30₈`)
  instead of the default zone `564`.
- `dudka.be` entry `RPGO` checks ГЕНС cells `72015` (ТРАКТЫ bits Е3/Е34/Е36 =
  РПГ/РПГБ/РПГ БЭСМ) and `72011` (ЯРАСПП younger bit = РПГБ). When РПГ is set,
  `РПГЗАГ` reads zone `730` into лист `30₈` via ФИЗОБМ — i.e. ГП1/ГП4 replace
  the Benson/DUDKA graphics path.
- `gens.be` reads nonresident modules from the load disk. When ТРАКТЫ bit Е36
  (графопостроитель) is set, it writes the РПГ flag and reads ГП1/ГП4 from zone
  `730` into лист `30₈`.

The dispak `--plotter=rpg` backend therefore implements the РПГ/GP1/GP4 path
(УК byte stream via `УВВ 0170/0171`, readiness via `УВВ 04102` E12, jam checks
via `УВВ 04170–04173`), while the Benson backend implements the DUDKA path
(`E50 1200–01217`, РЕГ '34'/'240', `УВВ 04102` E13).
