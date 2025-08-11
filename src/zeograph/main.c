#include "zeograph.h"

Graph        graph;
int          quit;
IO           io;

int main (int argc, char **argv)
{
    Session *current    = NULL;
    Session *pos        = NULL;
    uc       napno      = 0;

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Set default output format (PNG)
    //
    io.outfunction      = &gdImagePngEx;
    graph.core          = NULL;
    graph.naps          = NULL;
    graph.wide          = 0;
    graph.w_offset      = 0;
    graph.high          = 0;
    graph.h_offset      = 0;
    graph.numcores      = 0;
    graph.num_naps      = 0;
    graph.core_per_row  = 1;
    graph.naps_per_row  = 3;

    graph.totals[0]     = 0;
    graph.totals[1]     = 0;
    graph.totals[2]     = 0;
    graph.totals[3]     = 0;
    graph.totals[4]     = 0;

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Don't forget to malloc the current session member!
    //
    io.current          = (Session *) malloc (sizeof (Session));

    graph.attr          = MARKERS | HEADBAND | NIGHTSTART | SLEEPONSET;
    graph.attr         |= PIE | OMIT | SUMMARY;

    process_args (argc, argv);
//    process_cfg();

    init ();

    if (graph.core     != NULL)
        pos             = graph.core;
    else
        pos             = graph.naps;

    while (pos         != NULL)
    {
        current         = pos;
        io.current      = current;
        while (current != NULL)
        {
            current     = parseinput (current);
            io.current  = current;

            if (current -> count + (int)(current -> count * 0.32) < current -> wide)
                current -> wide =  current -> count + (int)(current -> count * 0.32);

            if (current -> wide < ((current -> high) * 2))
                current -> wide =  (current -> high) * 2;

            if (graph.wide      < (current -> wide  + current -> wpad))
                graph.wide      = (current -> wide  + current -> wpad);

            if (current -> type == CORE)    
                graph.high     += current -> high;
            else if ((current -> type == NAP) && (napno % graph.num_naps) == 0)
                graph.high     += current -> high;

            io.current = current = current -> next;
        }

        if (graph.core != NULL)
            pos         = graph.naps;
        else
            pos         = NULL;
    }

    fprintf(io.debug, "Concluded data acquisition.\n");
    
    if (graph.core != NULL)
    {
        if (((graph.core -> attr & PIE) > 0) && (graph.numcores > 1))
            graph.wide += graph.core -> high;
        else
            graph.attr &= ~PIE;

        if (((graph.core -> attr & SUMMARY) > 0) && (graph.numcores > 1))
            graph.wide += graph.core -> high;
        else
            graph.attr &= ~SUMMARY;
    }
    else if (graph.naps != NULL)
    {
        if (((graph.naps -> attr & PIE) > 0) && (graph.num_naps > 1))
            graph.wide += graph.naps -> high;
        else
            graph.attr &= ~PIE;

        if (((graph.naps -> attr & SUMMARY) > 0) && (graph.num_naps > 1))
            graph.wide += graph.naps -> high;
        else
            graph.attr &= ~SUMMARY;
    }
    else
    {
        fprintf(stderr, "  [error] No chart structures found in graph!\n");
        exit(1);
    }

    if ((graph.attr & PIE) > 0)
    {
        if (graph.core != NULL)
            graph.wide += graph.core -> high;
        else if (graph.naps != NULL)
            graph.wide += graph.naps -> high;
    }

    if ((graph.attr & SUMMARY) > 0)
    {
        if (graph.core != NULL)
            graph.wide += graph.core -> high;
        else if (graph.naps != NULL)
            graph.wide += graph.naps -> high;
    }

    fprintf(io.verbose, "[verbose] === Graph Section Begin ===\n");
    graph.img = gdImageCreate(graph.wide, graph.high);
    fprintf(io.verbose, "[verbose]   Creating %3s image: %hu x %hu resolution\n",
                        graph.imgtype, graph.wide, graph.high);

    if ((graph.attr & PIE) > 0)
        fprintf(io.verbose, "[verbose]   Attribute enabled : Summary Pie Chart\n");

    if ((graph.attr & SUMMARY) > 0)
        fprintf(io.verbose, "[verbose]   Attribute enabled : Summary Display\n");

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // My GD color definitions
    //
    graph.color[BLACK]             = gdImageColorAllocate(graph.img,   0,   0,   0);  
    graph.color[BLUE]              = gdImageColorAllocate(graph.img,   0,   0, 255);  
    graph.color[GREEN]             = gdImageColorAllocate(graph.img,   0, 255,   0);  
    graph.color[DARKGREEN]         = gdImageColorAllocate(graph.img,  51, 107,   0);  
    graph.color[RED]               = gdImageColorAllocate(graph.img, 255,   0,   0);  
    graph.color[GRAY]              = gdImageColorAllocate(graph.img, 204, 204, 204);  
    graph.color[WHITE]             = gdImageColorAllocate(graph.img, 255, 255, 255);  

    graph.colortheme[UNDEFINED]  = graph.color[BLACK];
    graph.colortheme[AWAKE]      = graph.color[RED];
    graph.colortheme[REM]        = graph.color[GREEN];
    graph.colortheme[LIGHT]      = graph.color[GRAY];
    graph.colortheme[DEEP]       = graph.color[DARKGREEN];

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Fill in canvas with white background
    //
    gdImageFilledRectangle(graph.img, 0, 0, graph.wide,
                           graph.high, graph.color[WHITE]);

    if (graph.core != NULL)
        pos = graph.core;
    else
        pos = graph.naps;

    while (pos != NULL)
    {
        current = pos;
        while (current != NULL)
        {
            fprintf(io.verbose, "[verbose]   --- Chart Section Begin ---\n");
            fprintf(io.verbose, "[verbose]     Sleep Session Type: ");

            ////////////////////////////////////////////////////////////////////////////
            //
            // Draw a thin black border around the outside
            //
            gdImageLine(graph.img, 0, 0, graph.wide - 1, 0, graph.color[BLACK]);
            gdImageLine(graph.img, graph.wide - 1, 0, graph.wide-1,
                                   current -> high - 1, graph.color[BLACK]);
            gdImageLine(graph.img, graph.wide - 1, current -> high-1, 0,
                                   current -> high - 1, graph.color[BLACK]);
            gdImageLine(graph.img, 0, current -> high - 1, 0, 0, graph.color[BLACK]);

            if (current -> type == CORE)
                fprintf(io.verbose, "CORE\n");
            else
                fprintf(io.verbose, "NAP\n");

            fprintf(io.verbose, "[verbose]     Reporting Interval: %hhu minutes\n",
                                current -> interval);

            current = calibrate (current);

            plot_chart (current);
            plot_legend (current);

            if ((current -> attr & SQI) > 0)
            {
                fprintf(io.verbose, "[verbose]     Attribute enabled : SQI\n");
                plot_sqi (current);
            }

            if ((current -> attr & SUMMARY) > 0)
            {
                fprintf(io.verbose, "[verbose]     Attribute enabled : SUMMARY\n");
                plot_summary (current);
            }

            fprintf(io.verbose, "[verbose]   --- Chart Section End ---\n");

            graph.w_offset = graph.w_offset + (current -> wide + current -> wpad);

            current        = current -> next;
        }
        if (graph.core != NULL)
            pos = graph.naps;
        else
            pos = NULL;
    }

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Output the data
    //
    io.out = fopen(io.outfile, "wb");
    io.outfunction(graph.img, io.out, -1);

    ////////////////////////////////////////////////////////////////////////////////////
    //
    // Close things up
    //
    fclose(io.out);
    gdImageDestroy(graph.img);

    fprintf(io.verbose, "[verbose] === Graph Section End ===\n");

    return(0);
}
