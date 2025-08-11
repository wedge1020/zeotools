#include <getopt.h>
#include "zeoread.h"

void process_args(int argc, char **argv)
{
    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Declare some locally useful variables
    //
    int   index                                = 0;
    int   option_index                         = 0;
    char  opt                                  = 0;
    char  soc                                  = sizeof (char);

    ////////////////////////////////////////////////////////////////////////////////////
    //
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
        { "seek",            1, 0, 'k' },
        { "list",            0, 0, 'l' },
        { "quiet",           0, 0, 'q' },
        { "summary",         0, 0, 'S' },
        { "graph",           0, 0, 'g' },
        { "auto-session",    2, 0, 'a' },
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

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Use getopt to process the arguments and determine
    // runtime behavior
    //
    opt             = getopt_long (argc,
                                   argv,
                                   ":NSa::ghldDvVqi:o:b:k:E:F:I:L:u:Q:s:t:e:w:",
                                   long_options,
                                   &option_index);
    while (opt                                != -1)
    {
        //this_option_optind = optind ? optind : 1;
        option_index                           = 0;

        switch (opt)
        {
            case '?':
            case 'h':    // Display usage information and exit
                display_usage ();
                exit (0);
                break;

            case 'V':    // Display version information and exit
                display_version ();
                exit (0);
                break;

            case 'i':    // Specify input file
                io.infile  = (char *) malloc (soc * (strlen (optarg) + 1));
                snprintf (io.infile, strlen (optarg) + 1, "%s", optarg);
                break;

            case 'o':    // Specify output file
                io.outfile = (char *) malloc (soc*(strlen (optarg)+1));
                snprintf (io.outfile, strlen (optarg)+1, "%s", optarg);
                break;

            case 'l':    // Display list of sleep sessions within data stream
                io.flags[LIST]                 = ENABLED;
                io.current -> sessionstart     = DISABLED;
                break;

            case 'S':    // Display sleep session tally at completion
                io.flags[SUMMARY]              = ENABLED;
                break;

            case 'a':    // Enable smart reporting of sleep session data
                if (optarg                    == NULL)
                    io.flags[SESSION]          = ENABLED;
                else
                    io.flags[SESSION]          = atoi(optarg);

                io.current -> sessionstart     = DISABLED;
                break;

            case 'g':    // Enable graph output
                io.flags[GRAPH]                = ENABLED;
                break;

            case 'v':    // Enable verbose operation
                io.verbose                     = stdout;
                break;

            case 'E':    // Specify badsignal toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[EVENT]            = CUSTSHOW;
                else
                    io.flags[EVENT]            = NOSHOW;
                break;

            case 'b':    // Specify badsignal toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[BADSIGNAL]        = PARTSHOW;
                else
                    io.flags[BADSIGNAL]        = NOSHOW;
                break;

            case 'F':    // Specify frequencybins toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[FREQBINS]         = FULLSHOW;
                else
                    io.flags[FREQBINS]         = NOSHOW;
                break;

            case 'I':    // Specify impedance toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[IMPEDANCE]        = PARTSHOW;
                else
                    io.flags[IMPEDANCE]        = NOSHOW;
                break;

            case 'w':    // Specify waveform toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[WAVEFORM]         = FULLSHOW;
                else
                    io.flags[WAVEFORM]         = NOSHOW;
                break;

            case 't':    // Specify timestamp toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[TIMESTAMP]        = PARTSHOW;
                else
                    io.flags[TIMESTAMP]        = NOSHOW;
                break;

            case 'e':    // Specify version toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[VERSION]          = PARTSHOW;
                else
                    io.flags[VERSION]          = NOSHOW;
                break;

            case 'Q':    // Specify sqi toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[SQI]              = CUSTSHOW;
                else
                    io.flags[SQI]              = NOSHOW;
                break;

            case 'L':    // Specify slice toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[SLICE]            = PARTSHOW;
                else
                    io.flags[SLICE]            = NOSHOW;
                break;

            case 's':    // Specify sleepstage toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[SLEEPSTAGE]       = CUSTSHOW;
                else
                    io.flags[SLEEPSTAGE]       = NOSHOW;
                break;

            case 'u':    // Specify undefined toggle
                if (strcasecmp (optarg, "on") == 0)
                    io.flags[UNDEFINED]        = FULLSHOW;
                else
                    io.flags[UNDEFINED]        = NOSHOW;
                break;

            case 'q':    // Disable verbose operation
                io.verbose                     = NULL;
                break;

            case 'd':    // Daemonize
                break;

            case 'D':    // Enable debug mode (no external file writing)
                io.debug                       = stdout;
                break;

            case 'N':    // Silence all flag categories
                for (index = EVENT; index <= UNKNOWN; index++)
                    io.flags[index]            = NOSHOW;
                break;

            default:    // Should we get something we aren't expecting
                fprintf (stderr, "Error! Unrecognized option '%c'\n", opt);
                fprintf (stderr, "Run '%s -h' for usage\n\n", *(argv+0));
                exit (1);
                break;
        }
        opt             = getopt_long (argc,
                                       argv,
                                       ":NSa::ghldDvVqi:o:b:k:E:F:I:L:u:Q:s:t:e:w:",
                                       long_options,
                                       &option_index);
    }
}
