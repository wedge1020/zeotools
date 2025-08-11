#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/select.h>
#include "zeoread.h"

int quit;
IO  io;

int main (int argc, char **argv)
{
    Zeo   msg;
    uc    databyte                        = 0x00;
    uc    checksum                        = 0x00;
    ssi   s                               = 0;
    int   index                           = 0;
    char  shift                           = 0;
    char *dtype                           = NULL;
    char *attr                            = NULL;
    ui    status                          = 0;
    uc    soc                             = sizeof (char);

    dtype                                 = (char *) calloc (D_LEN, soc);
    attr                                  = (char *) calloc (D_LEN, soc);

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Pre-initialization
    //
    preinit ();

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Set up signal handing
    //
    signal (SIGINT, wrapup);

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Process any command-line arguments
    //
    process_args (argc, argv);

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Perform other initializing endeavors
    //
    init ();

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Display status of all attr options
    //
    for (index = EVENT; index <= UNKNOWN; index++)
    {
        fprintf (io.verbose,        "[verbose] %-16s .......... ",
                                    getval (index));

        if (io.flags[index]              == NOSHOW)
            fprintf (io.verbose,   "DISABLED\n");
        else if (io.flags[index]         == FULLSHOW)
            fprintf (io.verbose,   "ENABLED\n");
        else if (io.flags[index]         == PARTSHOW)
            fprintf (io.verbose,   "ENABLED (partial display)\n");
        else
            fprintf (io.verbose,   "ENABLED (custom display)\n");
    }

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // In graph mode, start off displaying file nome
    //
    if (io.flags[GRAPH]                  == ENABLED)
        fprintf (io.out,           "99:99 %s TITLE\n",
                                   io.infile);

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Main data reading loop. Keep reading until we hit the
    // actual end of file
    //
    while ((quit                         == DISABLED) &&
          (!feof (io.in)))
    {
        ////////////////////////////////////////////////////////////////////////////////
        //
        // Grab the next available byte from the file
        //
        databyte                          = fgetc (io.in);
        
        ////////////////////////////////////////////////////////////////////////////////
        //
        // According to the RDL API,  Zeo messages start with
        // an 'A', so that is what we will check for in order
        // to start a more detailed extraction.
        //
        if (databyte                     == 0x41) // start of message
        {
            ////////////////////////////////////////////////////////////////////////////
            //
            // Following byte is protocol version
            //
            msg.protocol                  = fgetc (io.in);

            ////////////////////////////////////////////////////////////////////////////
            //
            // Should the protocol version not match expected
            // values,  it may be bad data,  and we shouldn't
            // proceed- skip to the next iteration.
            //
            if (msg.protocol             != '4')
            {
                fprintf (io.debug, "  [debug] Different Protocol ");
                fprintf (io.debug, "Version (0x%.2hhX) encountered.\n",
                                   msg.protocol);
                continue;
            }

            ////////////////////////////////////////////////////////////////////////////
            //
            // Checksum byte is next
            //
            msg.checksum                  = fgetc (io.in);

            ////////////////////////////////////////////////////////////////////////////
            //
            // Obtain the two length bytes (in little endian
            // format).  Combine both bytes (not the logical
            // left shift) into a single short int.
            //
            msg.length                    = fgetc (io.in);
            msg.length                   += (fgetc (io.in) << 8) - 1;

            ////////////////////////////////////////////////////////////////////////////
            //
            // Presumably for accuracy of data,  these next two
            // bytes are the inverse of the length. Do the some
            // operation,  leading up to an eventual comparison
            // to make sure we still have valid data.
            //
            s                             = fgetc (io.in);
            s                            += (fgetc (io.in) << 8);

            ////////////////////////////////////////////////////////////////////////////
            //
            // Keep going if we pass the latest data verification
            // test
            //
            if ((msg.length + 1)         == ~s)
            {
                ////////////////////////////////////////////////////////////////////////
                //
                // Time data. Believe it or not, the Zeo represents
                // time in 3 different ways.  Here, the least order
                // byte of the time,  then two bytes  corresponding
                // to a sub-second resolution that may be useful.
                //
                msg.time                  = fgetc (io.in);
                msg.subtime               = fgetc (io.in);
                msg.subtime              += (fgetc (io.in) << 8);

                ////////////////////////////////////////////////////////////////////////
                //
                // Sequence number
                //
                msg.seqnum                = fgetc (io.in);

                ////////////////////////////////////////////////////////////////////////
                //
                // Next byte is the data type.
                //
                msg.datatype              = fgetc (io.in);
                checksum                  = msg.datatype;

                ////////////////////////////////////////////////////////////////////////
                //
                // Allocate an appropriate sized array to store
                // the  bytes of the  recently determined  data
                // type. And then proceed to read them in.
                //
                msg.data                  = (uc *) malloc (soc * msg.length);
                for(index = 0; index < msg.length; index++)
                {
                    msg.data[index]       = fgetc (io.in);
                    checksum              = checksum + msg.data[index];
                    status                = getflag (msg.datatype);
                    if (io.flags[status] != NOSHOW)
                    {
                        fprintf (io.debug, "  [debug] msg.data[%hhu]: ",
                                           index);
                        fprintf (io.debug, "%.2hhX\n",
                                           msg.data[index]);
                    }
                }

                ////////////////////////////////////////////////////////////////////////
                //
                // I'm actually using the Zeo-provided checksum
                // and I am comparing it against  my in-program
                // calculated  checksum as  an  extra  level of
                // assurance we  really are dealing  with valid
                // data.
                //
                if (msg.checksum         == checksum)
                {
                    ////////////////////////////////////////////////////////////////////
                    //
                    // Here, msg.flag will be used to determine
                    // how we will  display certain  pieces  of
                    // data:
                    //     0 means no display is needed
                    //     1 break out a more hex editorish
                    //       display (multiple lines)
                    //     2 will display the data in-line
                    //       on the same line
                    // 
                    msg.flag              = NOSHOW;

                    ////////////////////////////////////////////////////////////////////
                    //
                    // Determine which data type
                    //
                    dtype                            = getval (getflag (msg.datatype));
                    msg.flag                         = getflag (msg.datatype);
                    switch (msg.datatype)
                    {
                        case 0x00:          // An event has occurred

                            ////////////////////////////////////////////////////////////
                            //
                            // Obtain the attribute description
                            //
                            attr                     = getevent (msg, attr);
                            
                            if (io.current -> sessionstart == DISABLED)
                            {
                                if (strncasecmp (attr, "HeadbandUndocked", 16) == 0)
                                    io.current -> sessionstart  = ENABLED;
                                else if (strncasecmp (attr, "NightStart", 10)  == 0)
                                    io.current -> sessionstart  = ENABLED;
                                else if (strncasecmp (attr, "SleepOnset", 10)  == 0)
                                    io.current -> sessionstart  = ENABLED;

                                if (io.current -> sessionstart == ENABLED)
                                {
                                    io.current -> timeindex     = msg.timestamp;
                                    if (io.flags[SESSION]  == ENABLED)
                                    {
                                        fprintf (io.verbose, "[verbose] Session Started ");
                                        fprintf (io.verbose, "by virtue of %s\n", attr);
                                    }
                                }
                            }

                            ////////////////////////////////////////////////////////////
                            //
                            // Check for the unlikely invalid
                            // attribute case
                            //
                            if (strncmp (attr, "INVALID", D_LEN) == 0)
                                msg.flag                    = UNKNOWN;
                            break;

                        case 0x84:    // Signal Quality Index (0-31)
                            if (io.flags[GRAPH]            == DISABLED)
                            {
                                snprintf (attr, D_LEN, "%2.1f%% (%.2hhu/31)",
                                         (((float)msg.data[0]/31)*100),
                                         msg.data[0]);
                            }
                            else
                                snprintf (attr, D_LEN, "%hhu", msg.data[0]);
                            break;

                        case 0x8A:    // 4 bytes of Little Endian UNIX timestamp
                            ////////////////////////////////////////////////////////////
                            //
                            // Pack the time data into the msg.data[] array
                            //
                            shift                           = 0;
                            msg.timestamp                   = 0;
                            for (index = 0; index < msg.length; index++)
                            {
                                msg.timestamp              += (msg.data[index] << shift);
                                shift                       = shift + 8;
                            }
                            break;

                        case 0x9D:    // The all-important sleep stage

                            ////////////////////////////////////////////////////////////
                            //
                            // Obtain the attribute description
                            //
                            attr                          = (char *) readsleepstate (msg, (uc *) attr);
                            break;
                    }

                    ////////////////////////////////////////////////////////////////////
                    //
                    // Process and write the results
                    //
                    post_process (msg, dtype, attr);
                }
                free (msg.data);
                msg.data                                  = NULL;
            }
            else
            {
                fprintf (io.debug, "  [debug] Undefined byte ");
                fprintf (io.debug, "0x%.2hhX encountered.\n",
                                   databyte);
            }
        }
    }

    if (quit                                             == ENABLED)
    {
        fprintf (io.verbose, "[verbose] Encountered termination ");
        fprintf (io.verbose, "condition ... shutting down.\n");
    }

    if (io.flags[SUMMARY]                                == ENABLED)
    {
        fprintf (io.out, "----------[ Session Summary ]----------\n");
        fprintf (io.out, "Undefined: %5.1f mins (%u h, %2u m, %2u s)\n",
                         (float)(io.totals[0]) / 2, ((io.totals[0]/2)/60),
                         ((io.totals[0] / 2) % 60), ((io.totals[0]%2)*30));
        fprintf (io.out, "    Awake: %5.1f mins (%u h, %2u m, %2u s)\n",
                         (float)(io.totals[1]) / 2, ((io.totals[1]/2)/60),
                         ((io.totals[1] / 2) % 60), ((io.totals[1]%2)*30));
        fprintf (io.out, "      REM: %5.1f mins (%u h, %2u m, %2u s)\n",
                         (float)(io.totals[2]) / 2, ((io.totals[2]/2)/60),
                         ((io.totals[2] / 2) % 60), ((io.totals[2]%2)*30));
        fprintf (io.out, "    Light: %5.1f mins (%u h, %2u m, %2u s)\n",
                         (float)(io.totals[3]) / 2, ((io.totals[3]/2)/60),
                         ((io.totals[3] / 2) % 60), ((io.totals[3]%2)*30));
        fprintf (io.out, "     Deep: %5.1f mins (%u h, %2u m, %2u s)\n",
                         (float)(io.totals[4]) / 2, ((io.totals[4]/2)/60),
                         ((io.totals[4] / 2) % 60), ((io.totals[4]%2)*30));
        fprintf (io.out, "---------------------------------------\n");
        io.totals[5]                                      = io.totals[2];
        io.totals[5]                                     += io.totals[3];
        io.totals[5]                                     += io.totals[4];
        fprintf (io.out, "    Total: %5.1f mins (%u h, %2u m, %2u s)\n",
                         (float)(io.totals[5]) / 2, ((io.totals[5]/2)/60),
                         ((io.totals[5] / 2) % 60), ((io.totals[5]%2)*30));
    }

    if (io.in                                            != stdin)
        fclose (io.in);

    if (io.out                                           != stdout)
        fclose (io.out);

    return(0);
}
