/*#include <sys/types.h>
#include <sys/stat.h>
*/
#include <fcntl.h>
#include "zeoread.h"

void preinit(void)
{
    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Initialize some variables
    //
    quit                        = 0;

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Sane initial I/O settings
    //
    io.current                  = (Session *) malloc (sizeof (Session) * 1);
    io.current -> infile        = NULL;
    io.current -> in            = NULL;
    io.current -> next          = NULL;
    io.current -> data          = NULL;
    io.verbose                  = NULL;
    io.debug                    = NULL;
    io.outfile                  = NULL;
    io.out                      = stdout;

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Set io.flags[] array to default values
    //
    io.flags[EVENT]             = CUSTSHOW;
    io.flags[SLICE]             = PARTSHOW;
    io.flags[VERSION]           = PARTSHOW;
    io.flags[WAVEFORM]          = FULLSHOW;
    io.flags[FREQBINS]          = FULLSHOW;
    io.flags[SQI]               = CUSTSHOW;
    io.flags[TIMESTAMP]         = PARTSHOW;
    io.flags[IMPEDANCE]         = PARTSHOW;
    io.flags[BADSIGNAL]         = PARTSHOW;
    io.flags[SLEEPSTAGE]        = CUSTSHOW;
    io.flags[GRAPH]             = DISABLED;
    io.flags[SESSION]           = DISABLED;
    io.flags[SUMMARY]           = DISABLED;
    io.flags[LIST]              = DISABLED;
    io.flags[UNKNOWN]           = NOSHOW;
    io.current -> sessionstart  = ENABLED;
}

void init(void)
{
    int fd                      = 0;

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Check for verbosity being enabled, and take appropriate
    // action;  we'll either be displaying verbose messages to
    // STDOUT or /dev/null
    //
    if (io.verbose             == NULL)
    {
        io.verbose              = fopen ("/dev/null", "w");
        if (io.verbose         == NULL)
        {
            fprintf (stderr, "Error opening /dev/null for writing\n");
            exit (1);
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Check for debug mode being enabled. In debug mode, some
    // additional outputs take place- like individual variable
    // values during certain calculations (such as timestamps)
    // and our output file is FORCED to be STDOUT- no external
    // file writing can natively occur while debugging.
    //
    // This is by design.
    //
    if (io.debug               != NULL)
    {
        io.debug                = stdout;
        io.out                  = stdout;
    }
    else
    {
        io.debug                = fopen ("/dev/null", "w");
        if (io.debug           == NULL)
        {
            fprintf (stderr,     "Error opening /dev/null for writing\n");
            exit (1);
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Some banner messages announcing the various modes
    //
    fprintf (io.verbose,         "[verbose] Verbosity ENABLED\n");
    fprintf (io.debug,           "  [debug] Debugging ENABLED\n");

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Determine if an input file has been specified,  and try
    // to open either it or use STDIN
    //
    if (io.infile              == NULL)
    {
        fprintf (io.verbose,     "[verbose] Using STDIN for input   ... ");
        io.in                   = stdin;
    }
    else
    {
        fprintf (io.verbose,
                 "[verbose] Opening %s as input ... ",
                 io.infile);
                 //io.current -> infile);

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Open and obtain file descriptor
        //
        //fd                      = open (io.current -> infile, O_RDWR | O_NONBLOCK);
        fd                      = open (io.infile, O_RDWR | O_NONBLOCK);

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Check for error condition
        //
        if (fd                 == -1)
        {
            fprintf (io.verbose, "FAILED\n");
            fprintf (stderr,     "  [error] Unable to open '%s' for input!\n",
                                 io.infile);
                                 //io.current -> infile);
            exit (1);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Obtain an actual FILE pointer
        //
        //io.current -> in        = fdopen (fd, "rb");
        io.in                   = fdopen (fd, "rb");
    }

    //if (io.current -> in       == NULL)
    if (io.in                  == NULL)
    {
        fprintf (io.verbose,     "FAILED\n");
        fprintf (stderr,         "  [error] Unable to open '%s' ",
                                 io.infile);
                                 //io.current -> infile);
        fprintf (stderr,         "for reading!\n");
        exit (1);
    }
    else
        fprintf (io.verbose,     "OK\n");

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Determine if an output file has been specified, and try
    // to open either  it or go with the  default output  data
    // stream/file pointer of STDOUT.
    //
    if (io.outfile             == NULL)
    {
        fprintf (io.verbose,     "[verbose] Using STDOUT for output ... ");
        io.out                  = stdout;
    }
    else
    {
        fprintf (io.verbose,     "[verbose] Opening %s for output ... ",
                                 io.outfile);
        io.out                  = fopen (io.outfile, "w");
    }

    if (io.out                 == NULL)
    {
        fprintf (io.verbose,     "FAILED\n");
        fprintf (stderr,         "  [error] Unable to open '%s' for writing!\n",
                                 io.outfile);
        exit (1);
    }
    else
        fprintf (io.verbose,     "OK\n");
}
