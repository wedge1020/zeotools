#ifndef _ZEOMON_H
#define _ZEOMON_H

#include <termios.h>

#include "zeotools.h"

#define EVENT       0
#define TIMESTAMP	1
#define VERSION		2
#define BADSIGNAL	3
#define SQI			4
#define SLICE		5
#define FREQBINS	6
#define WAVEFORM	7
#define IMPEDANCE	8
#define SLEEPSTAGE	9
#define UNDEFINED	10

#define GRAPH		11
#define SERIAL		12
#define SESSION		13

#define ENABLED		1
#define DISABLED	0

#define PROGNAME	"zeomon"
#define RELEASE		"20121211-01"
#define AUTHOR		"Matthew Haas"
#define EMAIL		"haas@g7n.org"
#define URL         "https://github.com/wedge1020/zeotools"

// Global Variable Declarations (kept to a necessary minimum)
//
extern  int         quit;
extern  IO          io;

// Function Prototypes
//
void  display_usage (void);
void  process_args  (int,  char **);
void  init          (void);
char *getevent      (Zeo,  char *);
char *getsleepstate (Zeo,  char *);
char *getval        (int);
uc    getflag       (unsigned char);
void  post_process  (Zeo,  char *, char *);
void  wrapup        (int);

#endif
