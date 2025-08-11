#include "zeograph.h"

void display_version(void)
{
	fprintf(stdout, "%s %11s written by %s (%s)\n", PROGNAME, RELEASE, AUTHOR, EMAIL);
}
