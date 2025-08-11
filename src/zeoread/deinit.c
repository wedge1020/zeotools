#include "zeoread.h"

void wrapup (int sig)
{
    signal (SIGINT, SIG_IGN);
    fprintf (io.verbose, "[verbose] Signal Generated: SIGINT\n");
    quit  = 1;
}
