#include <time.h>
#include "zeoread.h"

void post_process (Zeo msg, char *dtype, char *attr)
{
    int        index                              = 0;
    int        loop                               = 0;
    struct tm *mytime                             = NULL;

    mytime                                        = localtime (&(msg.timestamp));

    if ((io.flags[msg.flag]                      != NOSHOW  )  &&
        (io.current -> sessionstart              == ENABLED )  &&
        (io.flags[LIST]                          == DISABLED))
    {
        ////////////////////////////////////////////////////////////////////////////////
        //
        // Display the obtained data in a nicely formatted way
        // if normal operating mode
        //
        if (io.flags[GRAPH]                      == DISABLED)
        {
            fprintf (io.debug, "[%u.%5.5hu] ",      (int) msg.timestamp,
                                                    msg.subtime);
            fprintf (io.out,   "%.2d/%.2d/%4d ",    mytime  -> tm_mon + 1,
                                                    mytime  -> tm_mday,
                                                    mytime  -> tm_year+1900);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Standard time display prior to each entry
        //
        fprintf (io.out,       "%.2d:%.2d:%.2d",    (mytime -> tm_hour+4)%24,
                                                    mytime  -> tm_min,
                                                    mytime  -> tm_sec);

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Again, allow for debugging and standard information
        // display when not in graphing mode
        //
        if (io.flags[GRAPH]                      == DISABLED)
        {
            fprintf (io.debug, " chksum: 0x%.2hhX", msg.checksum);
            fprintf (io.debug, " len: %3hu",        msg.length + 1);
            fprintf (io.debug, " seq: %3hu",        msg.seqnum);
            fprintf (io.out,   " type:");
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Display the longform data type (regardless of graph
        // mode status)
        //
        fprintf (io.out,       " %-*s",             D_LEN,
                                                    dtype);

        if (io.flags[msg.flag]                   == CUSTSHOW)
        {
            if (io.flags[GRAPH]                  == DISABLED)
                fprintf (io.out, " attr:");
            fprintf (io.out,   " %s",               attr);
        }
        else if (io.flags[msg.flag]              == FULLSHOW)
        {
            fprintf (io.out,   "\ndata:\t");
            index                                 = 0;
        }
        else
        {
            fprintf (io.out,   " data: ");
            index                                 = msg.length - 1;
        }

        if (io.flags[msg.flag]                   != CUSTSHOW)
        {
            loop                                  = 0;
            
            while (loop                          <  msg.length)                    
            {
                fprintf (io.out, "%.2hhX ",         msg.data[index]);
                if ((index % 25)                 == 24)
                    fprintf (io.out, "\n\t");

                if (io.flags[msg.flag]           == FULLSHOW)
                    index                         = index + 1;
                else
                    index                         = index - 1;

                loop                              = loop  + 1;
            }
        }
        fprintf (io.out,       "\n");
    }

    if (strncasecmp (attr, "HeadbandDocked", 14) == 0)
    {
        if (io.flags[LIST]                       != DISABLED)
        {
            fprintf (io.out, "[LIST] Sleep Session ");
            fprintf (io.out, "%hhu at Time Index ", io.flags[LIST]);
            fprintf (io.out, "%d - %d\n",           io.current -> timeindex,
                                                    (int) msg.timestamp); 
            io.flags[LIST]                        = io.flags[LIST] + 1;
        }

        if (io.flags[SESSION]                    == ENABLED)
        {
            fprintf (io.verbose, "[verbose] Session Ended by virtue of %s\n", attr);
            quit                                  = ENABLED;
        }

        io.current -> sessionstart                = DISABLED;
        snprintf (attr, D_LEN,  "%s",               "SessionOver");
    }
}
