#include <getopt.h>
#include "zeograph.h"

void process_args(int argc, char **argv)
{
	// Declare some locally useful variables
	//
	int option_index = 0; //, this_option_optind;
	char opt;
	Session *current = NULL, *item = NULL;

	// Might as well use some arguments. I intend to use them as means
	// of enabling/disabling various combinations of output.
	//
	static struct option long_options[] = {
		{ "help",            0, 0, 'h' },
		{ "version",         0, 0, 'V' },
		{ "in",              1, 0, 'i' },
		{ "interval",        1, 0, 'I' },
		{ "format",          1, 0, 'f' },
		{ "out",             1, 0, 'o' },
		{ "show-sqi",        1, 0, 'Q' },
		{ "title",           1, 0, 'T' },
		{ "type",            1, 0, 't' },
		{ "graph-style",     1, 0, 'G' },
		{ "piechart",        1, 0, 'p' },
		{ "summary",         1, 0, 's' },
		{ "overview",        1, 0, 'O' },
		{ "show-undefined",  1, 0, 'U' },
		{ "show-markers",    1, 0, 'M' },
		{ "contain-session", 0, 0, 'S' },
		{ "verbose",         0, 0, 'v' },
		{ "debug",           0, 0, 'D' },
		{ "quiet",           0, 0, 'q' },
		{ 0,                 0, 0, 0   }
	};

	// Use getopt to process the arguments and determine
	// runtime behavior
	//
	while((opt = getopt_long(argc, argv, ":hVSU:O:p:s:M:i:I:f:o:T:t:vDqQ:G:", \
		         long_options, &option_index)) != -1)
	{
		//this_option_optind = optind ? optind : 1;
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
				io.current->infile=(char *)malloc(sizeof(char)*(strlen(optarg)+1));
				snprintf(io.current->infile, strlen(optarg)+1, "%s", optarg);
				break;

			case 'f':	// Specify output file format
				if ((strncasecmp (optarg, "jpg",  3) == 0) || \
				    (strncasecmp (optarg, "jpeg", 4) == 0))
				{
					io.outfunction = &gdImageJpeg;
					strncpy (graph.imgtype, "JPG", 4);
				}
				else if (strncasecmp (optarg, "png", 3) == 0)
				{
					io.outfunction = &gdImagePngEx;
					strncpy (graph.imgtype, "PNG", 4);
				}
				else	
				{
					io.outfunction = NULL;
					strncpy (graph.imgtype, "NIL", 4);
				}
				break;

			case 'I':	// Specify graph time axis interval
				io.current -> interval = atoi(optarg);
				break;

			case 'S':	// Lock in data between clearly signalled start and end
				graph.attr     |=  SESSION;
				break;

			case 'U':	// Do not display and UNDEFINED/UNREADABLE Sleep Stage data
				if(strncasecmp(optarg, "on", 2) == 0)
					graph.attr |=  OMIT;
				else
					graph.attr &= ~OMIT;
				break;

			case 'O':	// Enable session stats overview
				if(strncasecmp(optarg, "on", 2) == 0)
					graph.attr |=  OVERVIEW;
				else
					graph.attr &= ~OVERVIEW;

				break;

			case 'p':	// Enable pie chart
				if(strncasecmp(optarg, "on", 2) == 0)
					io.current -> attr |=  PIE;
				else if(strncasecmp(optarg, "all", 2) == 0)
					graph.attr         |=  PIE;
				else
				{
					io.current -> attr &= ~PIE;
					graph.attr         &= ~PIE;
				}

				break;

			case 's':	// Enable graph summary totals (on|all|off|all-off)
				if(strncasecmp(optarg, "on", 2) == 0)
					io.current -> attr |=  SUMMARY;
				else if(strncasecmp(optarg, "all", 2) == 0)
					graph.attr         |=  SUMMARY;
				else
				{
					io.current -> attr |= ~SUMMARY;
					graph.attr         &= ~SUMMARY;
				}

				break;

			case 'M':	// Show Markers (all|headband|sleeponset|nightstart|none)
				if (strncasecmp(optarg, "all", 3) == 0)
					graph.attr |=  MARKERS|HEADBAND|SLEEPONSET|NIGHTSTART;
				else if (strncasecmp(optarg, "headband", 8) == 0)
					graph.attr |=  HEADBAND;
				else if (strncasecmp(optarg, "sleep", 5) == 0)
					graph.attr |=  SLEEPONSET;
				else if (strncasecmp(optarg, "night", 5) == 0)
					graph.attr |=  NIGHTSTART;
				else
					graph.attr &=  ~MARKERS|~HEADBAND|~SLEEPONSET|~NIGHTSTART;
				break;

			case 'G':	// Specify graph style (fancy vs. standard/zeo)
				if(strncasecmp(optarg, "fancy", 5) == 0)
				{
					if (io.current -> type != CORE)
						io.current -> attr |= FANCY;
				}
				break;

			case 't':	// Specify graph type (nap vs. core)
				item              = (Session *) malloc (sizeof(Session));
				item -> timestamp = (unsigned char *) malloc (sizeof(char) * 10);

				if (item != NULL)
				{
					item -> next = NULL;

					if(strncasecmp(optarg, "core", 4) == 0)
					{
						item -> type     = CORE;
						item -> attr     = ~FANCY;
						item -> wide     = 900;
						item -> high     = 192;
						item -> interval = 30;
					}
					else	
					{
						item -> type     = NAP;
						item -> wide     = 384;
						item -> high     = 192;
						item -> interval = 5;
					}

					if (item -> type == CORE)
					{
						if (graph.core == NULL)
							graph.core = item;
						else
							current = graph.core;

						graph.numcores = graph.numcores + 1;
					}
					else
					{
						if (graph.naps == NULL)
							graph.naps = item;
						else
							current = graph.naps;

						graph.num_naps = graph.num_naps + 1;
					}

					if ((current != NULL))
					{
						while (current -> next != NULL)
						{
							current = current -> next;
						}
						current -> next = item;
					}

					if (io.current == NULL)
						io.current = item;
				}
				else
				{
					fprintf(stderr, "[error] Memory Allocation Failure\n");
					exit(1);
				}

				break;

			case 'o':	// Specify output file
				io.outfile = (char *) malloc(sizeof(char)*(strlen(optarg)+1));
				snprintf(io.outfile, strlen(optarg)+1, "%s", optarg);
				break;

			case 'T':
				io.current -> title = (unsigned char *)malloc(sizeof(char)*(strlen(optarg)+1));
				snprintf((char *)io.current->title, strlen(optarg)+1, "%s", optarg);
				io.current -> attr |= TITLE;
				break;

			case 'Q':	// Specify sqi toggle 
				if (strncasecmp(optarg, "on", 2) == 0)
					io.current -> attr |= SQI;
				else
					io.current -> attr &= ~SQI;
				break;

			case 'v':	// Enable verbose operation
				io.verbose = stdout;
				break;

			case 'q':	// Disable verbose operation
				io.verbose = NULL;
				break;

			case 'D':	// Enable debug mode (no external file writing)
				io.debug = stdout;
				break;

			default:	// Should we get something we aren't expecting
				fprintf(stderr, "Error! Unrecognized option '%c'\n", opt);
				fprintf(stderr, "Run '%s -h' for usage\n\n", *(argv+0));
				exit(1);
				break;
		}
	}
}
