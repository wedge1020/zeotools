#include <time.h>
#include "zeotools.h"

Node *read_packet (Session *current, Node *tmp)
{
    uc         databyte  = 0;
    uc         checksum  = 0;
    ssi        s         = 0;
    int        i         = 0;
    char       shift     = 0;
    struct tm *mytime    = NULL;

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Grab the next available byte from the file
    //
    databyte             = fgetc (current -> in);
    
    ////////////////////////////////////////////////////////////////////////////////////
    //
    // According to the RDL API, Zeo messages start with an 'A', So that is
    // what we will check for in order to start more detailed extraction.
    //
    if (databyte == 0x41) // start of message
    {
        ////////////////////////////////////////////////////////////////////////////////
        //
        // Following byte is protocol version
        //
        tmp -> packet.protocol = fgetc (current -> in);

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Should the protocol version not match expected values, it may be
        // bad data, and we shouldn't proceed- skip to next iteration.
        //
        if (tmp -> packet.protocol != '4')
        {
            free (tmp);
            tmp = NULL;
            return (tmp);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Checksum byte is next
        //
        tmp -> packet.checksum = fgetc (current -> in);

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Obtain the two length bytes (in little endian format). Combine
        // both bytes (not the logical left shift) into a single short int.
        //
        tmp -> packet.length = (fgetc (current -> in) + \
                               (fgetc (current -> in) << 8)) - 1;

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Presumably for accuracy of data, these next two bytes are the
        // inverse of the length. Do the some operation, leading up to an
        // eventual comparison to make sure we're still dealing with 
        // valid data.
        //
        s = fgetc (current -> in) + (fgetc (current -> in) << 8);

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Keep going if we pass the latest data verification test
        //
        if ((tmp -> packet.length + 1) == ~s)
        {
            ////////////////////////////////////////////////////////////////////////////
            //
            // Time data. Believe it or not, the Zeo represents time in
            // 3 different ways. Here, the least order byte of the time,
            // then 2 bytes corresponding to a sub-second resolution
            // that may prove useful.
            //
            tmp -> packet.time    = fgetc (current -> in);
            tmp -> packet.subtime = fgetc (current -> in) + \
                                          (fgetc (current -> in) << 8);

            ////////////////////////////////////////////////////////////////////////////
            //
            // Sequence number
            //
            tmp -> packet.seqnum  = fgetc (current -> in);

            ////////////////////////////////////////////////////////////////////////////
            //
            // Next byte is the data type.
            //
            checksum = tmp -> packet.datatype = fgetc (current -> in);

            ////////////////////////////////////////////////////////////////////////////
            //
            // Allocate an appropriate sized array to store the bytes
            // of the recently determined data type. And then proceed
            // to read them in.
            //
            tmp -> packet.data = (unsigned char *) \
                malloc (sizeof (char) * tmp -> packet.length);

            for(i = 0; i < tmp -> packet.length; i++)
            {
                tmp -> packet.data[i] = fgetc (current -> in);
                checksum = checksum + tmp -> packet.data[i];
            }

            ////////////////////////////////////////////////////////////////////////////
            //
            // I'm actually using the Zeo-provided checksum and I am
            // comparing it against my in-program calculated checksum
            // as an extra level of assurance we really are dealing
            // with valid data.
            //
            if (tmp -> packet.checksum == checksum)
            {
                ////////////////////////////////////////////////////////////////////////
                //
                // Determine which data type
                //
                switch(tmp -> packet.datatype)
                {
                    case 0x00:    // An event has occurred
                        snprintf ((char *) tmp -> dtype, 6, "%s", "Event");
                        tmp -> attr = (unsigned char *) getevent (tmp -> packet, (char *) tmp -> attr);
                        break;

                    case 0x02:    // Need to figure out what a Zeo slice is
                        snprintf ((char *) tmp -> dtype, 9, "%s", "SliceEnd");
                        break;

                    case 0x03:    // Another piece of version data
                        snprintf ((char *) tmp -> dtype, 8, "%s", "Version");
                        break;

                    case 0x80:    // Waveform data, probably the biggest
                        snprintf ((char *) tmp -> dtype, 9, "%s", "WaveForm");
                        break;

                    case 0x83:    // Need to figure out exactly what these are
                        snprintf ((char *) tmp -> dtype, 14, "%s", "FrequencyBins");
                        break;

                    case 0x84:    // Signal Quality Index (0-31)
                        snprintf ((char *) tmp -> dtype, 4, "%s", "SQI");
                        snprintf ((char *) tmp -> attr,  3, "%hhu", tmp -> packet.data[0]);
                        break;

                    case 0x8A:    // 4 bytes of Little Endian UNIX timestamp
                        snprintf ((char *) tmp -> dtype, 13, "%s", "ZeoTimeStamp");

                        shift = tmp -> packet.timestamp = 0;
                        for (i = 0; i < tmp -> packet.length; i++)
                        {
                            tmp -> packet.timestamp += (tmp -> packet.data[i] << shift);
                            shift = shift + 8;
                        }

                        mytime = localtime (&(tmp -> packet.timestamp));
                        snprintf ((char *) io.current -> timestamp, 11,
                                  "%.2d:%.2d:%.2d\n",
                                  (mytime -> tm_hour + 4) % 24, 
                                   mytime -> tm_min,
                                   mytime -> tm_sec);
                        break;

                    case 0x97:    // This might be an inverse quality metric
                        snprintf ((char *) tmp -> dtype, 10, "%s", "Impedance");
                        break;

                    case 0x9C:    // Correct format, bad signal
                        snprintf ((char *) tmp -> dtype, 10, "%s", "BadSignal");
                        break;

                    case 0x9D:    // The all-important sleep stage
                        snprintf ((char *) tmp -> dtype, 11, "%s", "SleepStage");
                        tmp -> attr = readsleepstate (tmp -> packet, tmp -> attr);
                        break;

                    default:
                        snprintf ((char *) tmp -> dtype, 5, "0x%.2hhX",
                                  tmp -> packet.datatype);
                        break;
                }
                strncpy ((char *)       tmp        -> timestamp,
                         (const char *) io.current -> timestamp,
                         9);
            }
        }
    }
    return (tmp);
}
