#include "zeograph.h"

void init (void)
{
    Session *current  = NULL;
    int      index    = 0;
	int      x        = 0;

    // Check for verbosity being enabled, and take appropriate action;
    // we'll either be displaying verbose messages to STDOUT or /dev/null
    //
    if (io.verbose == NULL)
    {
        io.verbose = fopen ("/dev/null", "w");
        if (io.verbose == NULL)
        {
            fprintf (stderr, "Error opening /dev/null for writing\n");
            exit (1);
        }
    }

    // Check for debug mode being enabled. In debug mode, some additional
    // outputs take place- like individual variable values during certain
    // calculations (like timestamp bytes), and our output file is FORCED
    // to be STDOUT-- no external file writing can natively occur while
    // debugging. This is by design.
    //
    if(io.debug != NULL)
        io.debug = io.out = stdout;
    else
    {
        io.debug = fopen("/dev/null", "w");
        if (io.debug == NULL)
        {
            fprintf(stderr, "Error opening /dev/null for writing\n");
            exit(1);
        }
    }

    // Some banner messages announcing the various modes
    //
    fprintf (io.verbose, "[verbose] Verbosity Enabled.\n");
    fprintf (io.debug,   "  [debug] Debugging Enabled.\n");

    // Handle input files
    //
    if (graph.core != NULL)
        current = graph.core;
    else
    {
        if (graph.naps != NULL)
        {
            current = graph.naps;
            x = 1;
        }
        else
        {
            x = 2;
        }
    }

    for (index = x; index < 2; index++)
    {
        while (current != NULL)
        {
            current -> wpad      = 0;
            current -> hpad      = 0;
            current -> lm        = 0;
            current -> rm        = 0;
            current -> um        = 0;
            current -> bm        = 0;
            current -> count     = 0;
            current -> step      = 0;
            current -> stride    = 0;
            current -> count     = 0;
            current -> startmin  = 0;
            current -> endmin    = 0;

            current -> totals[0] = 0;
            current -> totals[1] = 0;
            current -> totals[2] = 0;
            current -> totals[3] = 0;
            current -> totals[4] = 0;

            // Determine if an input file has been specified, and try to open either
            // it or use STDIN
            //
            if (io.current -> infile == NULL)
            {
                fprintf(io.verbose, "[verbose] Using STDIN for input ... ");
                current -> in = stdin;
            }
            else
            {
                fprintf(io.verbose, "[verbose] Opening %s as input ... ",
                                    io.current -> infile);
                current -> in = fopen(io.current -> infile, "rb");
            }

            if (current -> in == NULL)
            {
                fprintf(io.verbose, "FAILED\n");
                fprintf(stderr, "  [error] Unable to open '%s' for reading!\n",
                                io.current -> infile);
                exit(1);
            }
            else
                fprintf(io.verbose, "OK\n");

            if ((current -> attr & PIE) > 0)
                current -> wpad += current -> high;

            if ((current -> attr & SUMMARY) > 0)
                current -> wpad += current -> high;

            current = current -> next;
        }
        if (graph.naps != NULL)
            current = graph.naps;
    }

    // Determine if an output file has been specified, and try to open either
    // it or go with the default output data stream/file pointer of STDOUT.
    //
    if (io.outfile == NULL)
    {
        fprintf(io.verbose, "[verbose] Using STDOUT for output ... ");
        io.out = stdout;
    }
    else
    {
        fprintf(io.verbose, "[verbose] Opening %s for output ... ", io.outfile);
        io.out = fopen(io.outfile, "w");
    }

    if (io.out == NULL)
    {
        fprintf(io.verbose, "FAILED\n");
        fprintf(stderr, "  [error] Unable to open '%s' for writing!\n", io.outfile);
        exit(1);
    }
    else
        fprintf(io.verbose, "OK\n");
}
