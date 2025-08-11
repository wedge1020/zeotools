#include <unistd.h>
#include <sys/types.h>
#include <sys/time.h>
#include <sys/select.h>
#include "zeoread.h"

int       quit;
IO        io;

int main (int argc, char **argv)
{
    Zeo   msg;
    uc    checksum           = 0;
    uc    databyte           = 0;
    si    s                  = 0;
    int   fd                 = 0;
    int   index              = 0;
    int   max_fd             = 1;
    char *attr               = NULL;
    char *dtype              = NULL;
    char  shift              = 0;

    fd_set input;
//    struct timeval timeout;

    dtype                    = (char *) malloc (sizeof (char) * 15);
    attr                     = (char *) malloc (sizeof (char) * 22);

    // Initialize some variables
    //
    quit                     = 0;

    io.infile                = NULL;
    io.outfile               = NULL;
    io.in                    = NULL;
    io.verbose               = NULL;
    io.debug                 = NULL;
    io.out                   = stdout;

    // Set io.flags[] array to default values
    //
    io.flags[GRAPH]          = DISABLED;
    io.flags[SERIAL]         = DISABLED;
    io.flags[SESSION]        = DISABLED;
    io.sessionstart          = ENABLED;

    // Set up signal handing
    //
    signal (SIGINT, wrapup);

    // Process any command-line arguments
    //
    process_args (argc, argv);

    // Perform other initializing endeavors
    //
    init ();

    if (io.flags[SERIAL]    == ENABLED)
    {
        FD_ZERO (&input);
        FD_SET (fd, &input);
    }

    for (index = EVENT; index <= UNDEFINED; index++)
    {
        if (io.flags[index] == NOSHOW)
        {
            fprintf (io.verbose, "[verbose] Disabling display of ");
            fprintf (io.verbose, "%s data.\n", getval (index));
        }
    }

    for (index = GRAPH; index <= SESSION; index++)
    {
        fprintf (io.verbose, "[verbose] %s functionality is ", getval (index));
        if (io.flags[index] == NOSHOW)
            fprintf (io.verbose, "disabled.\n");
        else
            fprintf (io.verbose, "enabled.\n");
    }

    // In graph mode, start off displaying file nome
    //
    if (io.flags[GRAPH]     == ENABLED)
        fprintf (io.out, "99:99 %s TITLE\n", io.infile);

    // Main data reading loop. Keep reading until we hit the actual end of file
    //
    while ((!feof (io.in)) &&
           quit             == DISABLED)
    {
        // Grab the next available byte from the file
        //
        databyte             = fgetc (io.in);
        
        // According to the RDL API, Zeo messages start with an 'A', So that is
        // what we will check for in order to start more detailed extraction.
        //
        if (databyte        == 0x41) // start of message
        {
            // Following byte is protocol version
            //
            msg.protocol     = fgetc (io.in);

            // Should the protocol version not match expected values, it may be
            // bad data, and we shouldn't proceed- skip to next iteration.
            //
            if (msg.protocol != '4')
            {
                fprintf (io.debug, "  [debug] Different Protocol Version (0x%.2hhX) encountered.\n", msg.protocol);
                continue;
            }

            // Checksum byte is next
            //
            msg.checksum = fgetc (io.in);

            // Obtain the two length bytes (in little endian format). Combine
            // both bytes (not the logical left shift) into a single short int.
            //
            msg.length = (fgetc (io.in) + (fgetc (io.in) << 8)) - 1;

            // Presumably for accuracy of data, these next two bytes are the
            // inverse of the length. Do the some operation, leading up to an
            // eventual comparison to make sure we're still dealing with 
            // valid data.
            //
            s = fgetc (io.in) + (fgetc (io.in) << 8);

            // Keep going if we pass the latest data verification test
            //
            if ((msg.length + 1) == ~s)
            {
                // Time data. Believe it or not, the Zeo represents time in
                // 3 different ways. Here, the least order byte of the time,
                // then 2 bytes corresponding to a sub-second resolution
                // that may prove useful.
                //
                msg.time = fgetc (io.in);
                //msg.subtime = fgetc(in);
                //msg.subtime = msg.subtime + (fgetc(in) << 8);
                msg.subtime = fgetc (io.in) + (fgetc (io.in) << 8);

                // Sequence number
                //
                msg.seqnum = fgetc (io.in);

                // Next byte is the data type.
                //
                checksum = msg.datatype = fgetc (io.in);

                // Allocate an appropriate sized array to store the bytes
                // of the recently determined data type. And then proceed
                // to read them in.
                //
                msg.data = (unsigned char *) malloc (sizeof(char) * msg.length);
                for(index = 0; index < msg.length; index++)
                {
                    msg.data[index] = fgetc(io.in);
                    checksum = checksum + msg.data[index];
                    if (io.flags[getflag(msg.datatype)] != NOSHOW)
                        fprintf(io.debug, "  [debug] msg.data[%hhu]: %.2hhX\n", \
                                          index, msg.data[index]);
                }

                // I'm actually using the Zeo-provided checksum and I am
                // comparing it against my in-program calculated checksum
                // as an extra level of assurance we really are dealing
                // with valid data.
                //
                if (msg.checksum == checksum)
                {
                    // Here, msg.flag will be used to determine how we will
                    // display certain pieces of data.
                    // 0 means no display is needed
                    // 1 break out a more hex editorish display (multiple lines)
                    // 2 will display the data in-line on the same line
                    // 
                    msg.flag = NOSHOW;

                    // Determine which data type
                    //
                    switch(msg.datatype)
                    {
                        case 0x00:    // An event has occurred
                              snprintf(dtype,  14, "%-14s",     "Event");

                            // Obtain the attribute description
                            //
                            attr = getevent(msg, attr);
                            
                            if(io.flags[SESSION] == ENABLED)
                            {
                                if(io.sessionstart == DISABLED)
                                {
                                    if(strncasecmp(attr,"HeadbandUndocked", 16) == 0)
                                        io.sessionstart = ENABLED;
                                    else if(strncasecmp(attr, "NightStart", 10) == 0)
                                        io.sessionstart = ENABLED;
                                    else if(strncasecmp(attr, "SleepOnset", 10) == 0)
                                        io.sessionstart = ENABLED;

                                    if(io.sessionstart == ENABLED)
                                        fprintf(io.verbose, "[verbose] Session Started by virtue of %s\n", attr);
                                }
/*                                else // This needs to go in post_process()
                                {
                                    if(strncasecmp(attr,"HeadbandDocked", 14) == 0)
                                    {
//                                        io.sessionstart = DISABLED;
                                        fprintf(io.verbose, "[verbose] Session Ended by virtue of %s\n", attr);
                                    }
                                }*/

                            }
                            // Check for the unlikely invalid attribute case
                            //
                            if (strncmp(attr, "INVALID", 21) == 0)
                                msg.flag = UNDEFINED;
                            else
                                msg.flag = EVENT;

                            break;

                        case 0x02:    // Need to figure out what a Zeo slice is
                            snprintf(dtype,  14, "%-14s",     "SliceEnd");
                            msg.flag = SLICE;
                            break;

                        case 0x03:    // Another piece of version data
                            snprintf(dtype,  14, "%-14s",     "Version");
                            msg.flag = VERSION;
                            break;

                        case 0x80:    // Waveform data, probably the biggest
                            snprintf(dtype,  14, "%-14s",     "WaveForm");
                            msg.flag = WAVEFORM;
                            break;

                        case 0x83:    // Need to figure out exactly what these are
                            snprintf(dtype,  14, "%-14s",     "FrequencyBins");
                            msg.flag = FREQBINS;
                            break;

                        case 0x84:    // Signal Quality Index (0-31)
                            snprintf(dtype,  14, "%-14s",     "SQI");
                            if (io.flags[GRAPH] == DISABLED)
                            {
                                snprintf(attr,   21, "%2.1f%% (%.2hhu/31)", \
                                    (((float)msg.data[0]/31)*100), msg.data[0]);
                            }
                            else
                                snprintf(attr,   21, "%hhu", msg.data[0]);

                            msg.flag = SQI;
                            break;

                        case 0x8A:    // 4 bytes of Little Endian UNIX timestamp
                            snprintf(dtype,  14, "%-14s",     "ZeoTimeStamp");
                            msg.flag = TIMESTAMP;

                            // Pack the time data into the msg.data[] array
                            //
                            shift = msg.timestamp = 0;
                            for (index = 0; index < msg.length; index++)
                            {
                                msg.timestamp = msg.timestamp+(msg.data[index] << shift);
                                shift = shift + 8;
                            }
                            break;

                        case 0x97:    // This might be an inverse quality metric
                            snprintf(dtype,  14, "%-14s",     "Impedance");
                            msg.flag = IMPEDANCE;
                            break;

                        case 0x9C:    // Correct format, bad signal
                            snprintf(dtype,  14, "%-14s",     "BadSignal");
                            msg.flag = BADSIGNAL;
                            break;

                        case 0x9D:    // The all-important sleep stage
                            snprintf(dtype,  14, "%-14s",     "SleepStage");

                            // Obtain the attribute description
                            //
                            attr = getsleepstate(msg, attr);
                            msg.flag = SLEEPSTAGE;
                            break;

                        default:
                            snprintf(dtype,  14, "0x%.2hhX",  msg.datatype);
                            msg.flag = UNDEFINED;
                            break;
                    }
                    // Process and write the results
                    //
                    post_process(msg, dtype, attr);
                }
                free(msg.data);
            }
            else
            {
                fprintf(io.debug, "  [debug] Undefined byte 0x%.2hhX encountered.\n", databyte);
            }
        }
        if (io.flags[SERIAL] == ENABLED)
            usleep((useconds_t)1);
//            while (select(max_fd, &input, NULL, NULL, NULL) < 1)
//                ;;
    }

    if (quit == ENABLED)
    {
        fprintf(io.verbose, "[verbose] Encountered termination condition ... ");
        fprintf(io.verbose, "shutting down.\n");
    }

    if (io.in != stdin)
        fclose(io.in);
    else if (io.flags[SERIAL] == ENABLED)
        tcsetattr(fileno(io.in), TCSANOW, &(io.original));

    if (io.out != stdout)
        fclose(io.out);

    return(0);
}
