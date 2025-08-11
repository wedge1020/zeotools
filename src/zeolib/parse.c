#include "zeograph.h"

Session * parseinput (Session *current)
{
    Node *tmp                            = NULL;
    char  keeploop                       = 0;
    char  soc                            = 0;
    char  hightime[6];
    char  lowtime[6];

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Grab all the input, place in a linked list for
    // later processing
    //
    current -> data                      = (Node *) malloc (sizeof (Node));
    tmp                                  = current -> data;
    tmp     -> timestamp                 = (uc *) malloc (soc * D_LEN);
    tmp     -> dtype                     = (uc *) malloc (soc * D_LEN);
    tmp     -> attr                      = (uc *) malloc (soc * D_LEN);

    while ((tmp                         != NULL) &&
           (keeploop                    == 0)    &&
           (!feof (current -> in)))
    {
        tmp                              = read_packet (io.current, tmp);
        if (tmp                         == NULL)
            continue;

        if (strncasecmp ((const char *) tmp -> dtype, "Event", 14) == 0)
        {
            if ((graph.attr & HEADBAND) >  0)
            {
                if (strncasecmp ((const char *) tmp -> attr, "HeadbandUndocked", 21) == 0)
                {
                    current -> startmin  = getminutes ((char *) tmp -> timestamp);
                    fprintf (io.debug, "  [debug] event sets startmin: %u\n",
                                       current -> startmin);
                }
                else if (strncasecmp ((const char *) tmp -> attr, "HeadbandDocked", 21) == 0)
                {
                    current -> endmin    = getminutes ((char *) session_time ((char *) tmp -> timestamp));
                    fprintf (io.debug, "  [debug] event sets endmin: %u\n",
                                        current -> endmin);

                    ////////////////////////////////////////////////////////////////////
                    //
                    // Terminate loop now
                    //
                    if ((graph.attr & SESSION) >  0)
                        keeploop                = 1;
                }
            }
        }
        else if (strncasecmp ((const char *) tmp -> dtype, "SleepStage", 14) == 0)
        {
            if (strncasecmp ((const char *) session_time ((char *) tmp -> timestamp), hightime, 6) == 0)
                current -> count = current -> count + 1;
        }
        else if (strncasecmp ((const char *) tmp -> dtype, "SQI", 14) == 0)
        {
            if (!(((graph.attr & SQI) > 0) || ((current -> attr & SQI) > 0)))
                continue;
        }
        else
            continue;

        strncpy (hightime, (const char *) tmp -> timestamp, sizeof (hightime));
        hightime[5] = '\0';

        fprintf (io.debug, "  [debug] %s, %s, %s\n",
                            tmp -> timestamp, tmp -> dtype, tmp -> attr);

        ////////////////////////////////////////////////////////////////////////////////
        //
        // Append new entries onto the end of the list
        //
        if (keeploop == 0)
        {
            tmp -> next                  = (Node *) malloc (sizeof (Node));
            tmp                          = tmp -> next;
            tmp -> timestamp             = (uc *) malloc (soc * 10);
            tmp -> dtype                 = (uc *) malloc (soc * 14);
            tmp -> attr                  = (uc *) malloc (soc * 21);
        }
        tmp -> next                      = NULL;
    }

    strncpy (lowtime,
             (const char *) session_time ((char *) current -> data -> timestamp),
             sizeof (lowtime));

    fprintf (io.debug,"  [debug] Low Time: %s, High Time: %s, Count: %d\n",
                         lowtime, hightime, ((current -> count) - 1));

    if ((graph.attr & MARKERS)          > 0)
    {
        current -> startmin              = getminutes (lowtime);
        if (current -> endmin < current -> startmin)
        {
            current -> endmin            = current -> endmin + (60 * 24);
            fprintf (io.debug, "  [debug] (CROSS MIDNIGHT) setting endmin: %u\n",
                               current -> endmin);
        }

        current -> endmin               += getminutes (hightime);
        fprintf (io.debug, "  [debug] data sets startmin: %u, endmin: %u\n",
                           current -> startmin, current -> endmin);
    }

    fprintf (io.debug,     "  [debug] startmin is %u, endmin is %u\n",
                           current -> startmin, current -> endmin);

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Close up current input file pointer
    //
    if (current -> in                   != stdin)
    {
        fclose (current -> in);
    }

    return (current);
}
