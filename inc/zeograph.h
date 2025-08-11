#ifndef  _ZEOGRAPH_H
#define  _ZEOGRAPH_H

#include <gd.h>
#include "zeotools.h"

////////////////////////////////////////////////////////////////////////////////////////
//
// color values
//
#define  BLACK         0
#define  GRAY          1
#define  VIOLET        2
#define  INDIGO        3
#define  BLUE          4
#define  GREEN         5
#define  YELLOW        6
#define  ORANGE        7
#define  RED           8
#define  WHITE         9
#define  DARKGREEN     10

#define  PROGNAME      "zeograph"
#define  RELEASE       "20250810-12"
#define  AUTHOR        "Matthew Haas"
#define  EMAIL         "haas@g7n.org"
#define  URL           "https://github.com/wedge1020/zeotools"

////////////////////////////////////////////////////////////////////////////////////////
//
// Graph data
//
struct graph_t
{
    uc                 numcores;
    uc                 num_naps;
    uc                 core_per_row;
    uc                 naps_per_row;

    char               imgtype[4];
    char               colortheme[5];
    ui                 color[11];

    usi                wide;
    usi                high;
    usi                attr;
    usi                w_offset;
    usi                h_offset;
    usi                totals[5];

    gdImagePtr         img;
    void               (*fontfn)(void);

    Session           *core;
    Session           *naps;
};
typedef struct graph_t Graph;

////////////////////////////////////////////////////////////////////////////////////////
//
// Global Variable Declarations (kept to a necessary minimum)
//
extern Graph           graph;

////////////////////////////////////////////////////////////////////////////////////////
//
// Function Prototypes
//
void     display_usage (void         );
void     process_args  (int,  char **);
void     init          (void         );
void     plot_chart    (Session *    );
void     plot_legend   (Session *    );
void     plot_sqi      (Session *    );
void     plot_summary  (Session *    );
Session *calibrate     (Session *    );

#endif
