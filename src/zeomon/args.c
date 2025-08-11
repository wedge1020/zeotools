#include <getopt.h>
#include "zeoread.h"

void process_args(int argc, char **argv)
{
	// Declare some locally useful variables
	//
	int i, option_index = 0, this_option_optind;
	char opt;

	// Might as well use some arguments. I intend to use them as means
	// of enabling/disabling various combinations of output.
	//
	static struct option long_options[] = {
		{ "help",            0, 0, 'h' },
		{ "version",         0, 0, 'V' },
		{ "out",             1, 0, 'o' },
		{ "verbose",         0, 0, 'v' },
		{ "daemon",          0, 0, 'd' },
		{ "debug",           0, 0, 'D' },
		{ "quiet",           0, 0, 'q' },
		{ "graph",           0, 0, 'g' },
		{ "auto-detect",     0, 0, 'a' },
		{ "serial",          0, 0, 'S' },
		{ "in",              1, 0, 'i' },
		{ "show-none",       0, 0, 'N' },
		{ "show-badsignal",  1, 0, 'b' },
		{ "show-events",     1, 0, 'E' },
		{ "show-freqbins",   1, 0, 'F' },
		{ "show-impedance",  1, 0, 'I' },
		{ "show-sleepstage", 1, 0, 's' },
		{ "show-slice",      1, 0, 'L' },
		{ "show-sqi",        1, 0, 'Q' },
		{ "show-timestamp",  1, 0, 't' },
		{ "show-version",    1, 0, 'e' },
		{ "show-waveform",   1, 0, 'w' },
		{ "show-undefined",  1, 0, 'u' },
		{ 0,                 0, 0, 0   }
	};

	// Use getopt to process the arguments and determine
	// runtime behavior
	//
	while((opt=getopt_long(argc,argv,":NaghdDvVqSi:o:b:E:F:I:L:u:Q:s:t:e:w:",long_options,&option_index)) != -1)
	{
		this_option_optind = optind ? optind : 1;
		option_index = 0;

		switch(opt)
		{
			case '?':
			case 'h':	// Display usage information and exit
				display_usage();
				exit(0);
				break;

			case 'V':	// Display version information and exit
				display_version();
				exit(0);
				break;

			case 'i':	// Specify input file
				io.infile = (char *) malloc(sizeof(char)*(strlen(optarg)+1));
				snprintf(io.infile, strlen(optarg)+1, "%s", optarg);
				break;

			case 'o':	// Specify output file
				io.outfile = (char *) malloc(sizeof(char)*(strlen(optarg)+1));
				snprintf(io.outfile, strlen(optarg)+1, "%s", optarg);
				break;

			case 'a':	// Enable smart reporting of sleep session data
				io.flags[SESSION] = ENABLED;
				io.sessionstart   = DISABLED;
				break;

			case 'g':	// Enable graph output
				io.flags[GRAPH] = ENABLED;
				break;

			case 'S':	// Enable serial access (on input)
				io.flags[SERIAL] = ENABLED;
				break;

			case 'v':	// Enable verbose operation
				io.verbose = stdout;
				break;

			case 'E':	// Specify badsignal toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[EVENT] = CUSTSHOW;
				else
					io.flags[EVENT] = NOSHOW;
				break;

			case 'b':	// Specify badsignal toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[BADSIGNAL] = PARTSHOW;
				else
					io.flags[BADSIGNAL] = NOSHOW;
				break;

			case 'F':	// Specify frequencybins toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[FREQBINS] = FULLSHOW;
				else
					io.flags[FREQBINS] = NOSHOW;
				break;

			case 'I':	// Specify impedance toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[IMPEDANCE] = PARTSHOW;
				else
					io.flags[IMPEDANCE] = NOSHOW;
				break;

			case 'w':	// Specify waveform toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[WAVEFORM] = FULLSHOW;
				else
					io.flags[WAVEFORM] = NOSHOW;
				break;

			case 't':	// Specify timestamp toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[TIMESTAMP] = PARTSHOW;
				else
					io.flags[TIMESTAMP] = NOSHOW;
				break;

			case 'e':	// Specify version toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[VERSION] = PARTSHOW;
				else
					io.flags[VERSION] = NOSHOW;
				break;

			case 'Q':	// Specify sqi toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[SQI] = CUSTSHOW;
				else
					io.flags[SQI] = NOSHOW;
				break;

			case 'L':	// Specify slice toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[SLICE] = PARTSHOW;
				else
					io.flags[SLICE] = NOSHOW;
				break;

			case 's':	// Specify sleepstage toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[SLEEPSTAGE] = CUSTSHOW;
				else
					io.flags[SLEEPSTAGE] = NOSHOW;
				break;

			case 'u':	// Specify undefined toggle
				if (strcasecmp(optarg, "on") == 0)
					io.flags[UNDEFINED] = FULLSHOW;
				else
					io.flags[UNDEFINED] = NOSHOW;
				break;

			case 'q':	// Disable verbose operation
				io.verbose = NULL;
				break;

			case 'd':	// Daemonize
				break;

			case 'D':	// Enable debug mode (no external file writing)
				io.debug = stdout;
				break;

			case 'N':	// Silence all flag categories
				for(i = EVENT; i <= UNDEFINED; i++)
					io.flags[i] = NOSHOW;
				break;

			default:	// Should we get something we aren't expecting
				fprintf(stderr, "Error! Unrecognized option '%c'\n", opt);
				fprintf(stderr, "Run '%s -h' for usage\n\n", *(argv+0));
				exit(1);
				break;
		}
	}
}
