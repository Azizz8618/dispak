#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXTERN extern
#include "defs.h"
#include "disk.h"

#include "input.c"

reg_t reg[NREGS];
reg_t pc;
uint right;
alureg_t acc;
alureg_t accex;
reg_t supmode;
reg_t sup_mmap;
uchar bootstrap;
ushort intercept;
ushort ninter;
int notty;
int spec;
int spec_saved;
int pspspec;
alureg_t user;
ushort phdrum;
void *drumh;
ddisk_t phys_dd;
ddisk_t disks[NDISKS];
word_t core[CORESZ * 2];
uchar cflags[CORESZ * 2];
uchar convol[CORESZ * 2];

static int fclose_calls;
static int unlink_calls;
static FILE *closed_stream;
static char unlinked_path[MAXPATHLEN];

int
fclose(FILE *stream)
{
	fclose_calls++;
	closed_stream = stream;
	return 0;
}

int
unlink(const char *path)
{
	unlink_calls++;
	strncpy(unlinked_path, path, sizeof(unlinked_path) - 1);
	unlinked_path[sizeof(unlinked_path) - 1] = '\0';
	return 0;
}

void
disk_local_path(char *buf)
{
	(void)buf;
}

void *
disk_open(u_int diskno, u_int mode)
{
	(void)diskno;
	(void)mode;
	return NULL;
}

int
disk_close(void *disk_descr)
{
	(void)disk_descr;
	return 0;
}

static void
reset(void)
{
	ibuf = NULL;
	ibufname[0] = '\0';
	memset(&psp, 0, sizeof(psp));
	fclose_calls = 0;
	unlink_calls = 0;
	closed_stream = NULL;
	unlinked_path[0] = '\0';
}

static int
check(int condition, const char *message)
{
	if (!condition) {
		fprintf(stderr, "%s\n", message);
		return 1;
	}
	return 0;
}

int
main(void)
{
	int failed = 0;

	reset();
	ib_cleanup();
	failed |= check(fclose_calls == 0, "null ibuf must not be closed");
	failed |= check(unlink_calls == 0, "null ibuf must not unlink input");

	reset();
	ibuf = tmpfile();
	if (!ibuf)
		return 1;
	ib_cleanup();
	failed |= check(fclose_calls == 1, "open ibuf must be closed");
	failed |= check(closed_stream == ibuf, "fclose must receive open ibuf");
	failed |= check(unlink_calls == 0, "empty ibufname must not be unlinked");

	reset();
	ibuf = tmpfile();
	if (!ibuf)
		return 1;
	strcpy(ibufname, "input_queue/000");
	ib_cleanup();
	failed |= check(fclose_calls == 1, "temporary input must be closed");
	failed |= check(unlink_calls == 1, "temporary input must be removed");
	failed |= check(strcmp(unlinked_path, "input_queue/000") == 0,
	    "unlink must receive ibufname");

	reset();
	ibuf = tmpfile();
	if (!ibuf)
		return 1;
	strcpy(ibufname, "input_queue/000");
	psp.keep = 1;
	ib_cleanup();
	failed |= check(fclose_calls == 1, "kept input must still be closed");
	failed |= check(unlink_calls == 0, "kept input must not be removed");

	return failed;
}
