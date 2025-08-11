#ifndef _ZEOREAD_H
#define _ZEOREAD_H

#include "zeotools.h"

#define  PROGNAME        "zeoread"
#define  RELEASE         "20250810-11"
#define  AUTHOR          "Matthew Haas"
#define  EMAIL           "haas@g7n.org"
#define  URL             "https://github.com/wedge1020/zeotools"

//////////////////////////////////////////////////////////////////////
//
// Function Prototypes
//
void     display_usage (void);
void     process_args  (int,  char **);
void     init          (void);
void     preinit       (void);
void     post_process  (Zeo,  char *, char *);
void     wrapup        (int);

#endif
