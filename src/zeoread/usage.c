#include "zeoread.h"

void display_usage (void)
{
    fprintf (stdout, "Usage: zeoread [OPTION]...\n");
    fprintf (stdout, "Read/decipher raw data from Zeo Bedside serial port.\n\n");

    fprintf (stdout, "  -h, --help                     display this help and exit\n");
    fprintf (stdout, "  -V, --version                  output version information and exit\n");
    fprintf (stdout, "  -i, --in=FILE                  specify input file (default: STDIN)\n");
    fprintf (stdout, "  -o, --out=FILE                 specify output file (default: STDOUT)\n"); 
    fprintf (stdout, "  -v, --verbose                  enable verbose mode\n");
    fprintf (stdout, "  -l, --list                     list available sleep sessions\n");
    fprintf (stdout, "  -k, --seek=TIMEINDEX           start analyzing data at TIMEINDEX\n");
    fprintf (stdout, "  -D, --debug                    enable debug mode\n");
    fprintf (stdout, "  -q, --quiet                    try to run as quietly as possible\n");
    fprintf (stdout, "  -g, --graph                    generate zeograph-friendly data\n");
    fprintf (stdout, "  -S, --summary                  provide session tallies at end\n");
    fprintf (stdout, "  -d, --daemon                   daemonize and run in background\n");
    fprintf (stdout, "  -N, --show-none                disable display of all display flags\n");
    fprintf (stdout, "  -a, --auto-session [NUM]       process and lock in specified session\n");
    fprintf (stdout, "  -b, --show-badsignal=on|off    toggle BadSignal events (default: on)\n");
    fprintf (stdout, "  -E, --show-events=on|off       toggle Events (default: on)\n");
    fprintf (stdout, "  -F, --show-freqbins=on|off     toggle FreqBins events (default: on)\n");
    fprintf (stdout, "  -I, --show-impedance=on|off    toggle Impedance events (default: on)\n");
    fprintf (stdout, "  -s, --show-sleepstage=on|off   toggle SleepStage events (default: on)\n");
    fprintf (stdout, "  -L, --show-slice=on|off        toggle Slice events (default: on)\n");
    fprintf (stdout, "  -Q, --show-sqi=on|off          toggle SQI events (default: on)\n");
    fprintf (stdout, "  -t, --show-timestamp=on|off    toggle TimeStamp events (default: on)\n");
    fprintf (stdout, "  -e, --show-version=on|off      toggle Version events (default: on)\n");
    fprintf (stdout, "  -w, --show-waveform=on|off     toggle Waveform events (default: on)\n");
    fprintf (stdout, "  -u, --show-undefined=on|off    toggle Undefined events (default: off)\n");

    fprintf (stdout, "\nIf no file is specified, reading data from STDIN is assumed.\n");
    fprintf (stdout, "\nReport zeoread bugs to %s <%s>\n", AUTHOR, EMAIL);
	fprintf (stdout, "zeotools github repo: <%s>\n", URL);
}

void display_version (void)
{
    fprintf (stdout, "zeoread %11s written by %s (%s)\n", RELEASE, AUTHOR, EMAIL);
	fprintf (stdout, "zeotools github repo: <%s>\n", URL);
}
