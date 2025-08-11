#include "zeograph.h"

Session * calibrate(Session *current)
{
//    if (current -> type == NAP)
//        current -> wide = (graph.wide / graph.num_naps);

    fprintf(io.verbose, "[verbose]     Chart resolution  : %hux%hu+%hu+%hu\n",
                        current -> wide + current -> wpad,
                        current -> high + current -> hpad,
                        graph.w_offset, graph.h_offset);

    // Calculate chart margins
    //
    current -> um = (int)(current -> high * 0.16);
    current -> lm = (int)(current -> high * 0.16);
    current -> rm =      (current -> wide - current -> lm); //  * 1.5;
    current -> bm =      (current -> high - current -> um);

    //current -> step  = (current -> rm - current -> lm) / (current -> count * 2);
    current -> step  = (current -> rm - current -> lm) / (current -> count);

    if (((current -> step % 2) != 0) && (current -> step > 1))
            current -> step = current -> step - 1;

    if (current -> step > 3)
        current -> stride = current -> step - 2;
    else
        current -> stride = 0;

    if (current -> type == CORE)
    {
        current -> step   = 1;
        current -> stride = 0;
    }

    //current -> lm = (current -> wide - (current -> count * current -> step)) / 2;
    current -> rm = current -> lm + (current -> count * current -> step);
    //current -> rm = current -> wide;
    //current -> lm = (current -> rm - (current -> count * current -> step));

    fprintf(io.verbose, "[verbose]     Margins (UBLR) are: %hu, %hu, %hu, %hu\n",
                        current -> um, current -> bm, current -> lm, current -> rm);
    fprintf(io.verbose, "[verbose]     # of Sleep events : %hu\n", current -> count);
    fprintf(io.verbose, "[verbose]     Chart Incrementing: %hu (%s), %hu (%s)\n",
                        current -> step, "step", current -> stride, "stride");

    if ((current -> attr & PIE) > 0)
        fprintf(io.verbose, "[verbose]     Attribute enabled : PIE CHART\n");

    if ((current -> attr & FANCY) > 0)
        fprintf(io.verbose, "[verbose]     Attribute enabled : FANCY GRAPH\n");

    return(current);
}
