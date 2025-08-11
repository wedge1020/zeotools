#include "zeograph.h"

void display_usage(void)
{
	fprintf(stdout, "Usage: zeograph [OPTION]...\n");
	fprintf(stdout, "Process Zeo data into pretty charts.\n\n");

	fprintf(stdout, "  -h, --help                   display this help and exit\n");
	fprintf(stdout, "  -V, --version                output version information and exit\n");
	fprintf(stdout, "  -f, --format=png|jpg         output file type (default: png)\n"); 
	fprintf(stdout, "  -i, --in=FILE                specify input file (default: STDIN)\n");
	fprintf(stdout, "  -o, --out=FILE               specify output file (default: STDOUT)\n"); 
	fprintf(stdout, "  -I, --interval=MINS          specify graph time axis interval\n");
	fprintf(stdout, "  -O, --overview=on|off        display overview chart (default: off)\n");
	fprintf(stdout, "  -p, --piechart=on|off        display pie chart (default: off)\n");
	fprintf(stdout, "  -s, --summary=on|off         display summary chart (default: off)\n");
	fprintf(stdout, "  -T, --title=LABEL            specify chart title text\n"); 
	fprintf(stdout, "  -Q, --show-sqi=on|off        show SQI data on chart (default: off)\n"); 
	fprintf(stdout, "  -M, --show-markers=CRITERIA  show other session attributes (all,\n"); 
	fprintf(stdout, "                               headband, nightstart, sleeponset, none)\n"); 
	fprintf(stdout, "  -S, --contain-session        optimize chart for active session data\n"); 
	fprintf(stdout, "  -U, --show-undefined=on|off  display undefined data (default: off)\n"); 
	fprintf(stdout, "  -t, --type=core|nap          select sleep type (default: nap)\n"); 
	fprintf(stdout, "  -G, --graph-style=TYPE       set graph type (fancy, standard)\n"); 
	fprintf(stdout, "  -v, --verbose                enable verbose mode\n");
	fprintf(stdout, "  -D, --debug                  enable debug mode\n");
	fprintf(stdout, "  -q, --quiet                  try to run as quietly as possible\n");

	fprintf(stdout, "\nIf no file is specified, reading data from STDIN is assumed.\n");
	fprintf(stdout, "\nReport zeograph bugs to %s\n", EMAIL);
	fprintf(stdout, "zeotools github repo: <%s>\n", URL);
}
