#ifndef  _ZEOTOOLS_H
#define  _ZEOTOOLS_H

////////////////////////////////////////////////////////////////////////////////////////
//
// include files
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <gd.h>

////////////////////////////////////////////////////////////////////////////////////////
//
// short cut type definitions
//
typedef unsigned char      uc;
typedef unsigned short int usi;
typedef unsigned       int ui;
typedef signed   char      sc;
typedef signed   short int ssi;

////////////////////////////////////////////////////////////////////////////////////////
//
// attr values
//
#define EVENT              0
#define SLICE              1
#define VERSION            2
#define WAVEFORM           3
#define FREQBINS           4
#define SQI                5
#define TIMESTAMP          6
#define IMPEDANCE          7
#define BADSIGNAL          8
#define SLEEPSTAGE         9
#define TITLE              10
#define MARKERS            11
#define HEADBAND           12
#define SLEEPONSET         13
#define NIGHTSTART         14
#define SESSION            15
#define OMIT               16
#define PIE                17
#define OVERVIEW           18
#define SUMMARY            19
#define FANCY              20  
#define NAPTILE            21
#define GRAPH              22
#define LIST               23
#define UNKNOWN            24

////////////////////////////////////////////////////////////////////////////////////////
//
// sleepstage values
//
#define UNDEFINED          0
#define AWAKE              1
#define REM                2
#define LIGHT              3
#define DEEP               4

////////////////////////////////////////////////////////////////////////////////////////
//
// generic booleans
//
#define ENABLED            1
#define DISABLED           0

////////////////////////////////////////////////////////////////////////////////////////
//
// display options
//
#define NOSHOW             0
#define FULLSHOW           1
#define PARTSHOW           2
#define CUSTSHOW           3

////////////////////////////////////////////////////////////////////////////////////////
//
// session type values
//
#define NAP                1
#define CORE               2

////////////////////////////////////////////////////////////////////////////////////////
//
// EVENT and ATTRIBUTE (data) lengths
//
#define D_LEN              17

////////////////////////////////////////////////////////////////////////////////////////
//
// struct zeomsg contains all the data elements we can pull from
// the raw data, They appropriate sizes as per the API description
// found on the Zeo Raw Data Libraray documentation page.
//
struct zeomsg
{
    uc                     protocol;    // protocol version
    uc                     checksum;    // checksum value
    usi                    length;      // length of data element
    uc                     time;        // lower order byte of time
    usi                    subtime;     // subsecond value
    uc                     seqnum;      // sequence number
    uc                     datatype;    // what type of message is it
    uc                    *data;        // actual Zeo datatype data
    time_t                 timestamp;   // to store seconds since epoch
    ui                     flag;        // display format -- 0, 1, 2
};
typedef struct zeomsg      Zeo;

////////////////////////////////////////////////////////////////////////////////////////
//
// Linked List node for data collection
//
struct node
{
    uc                    *timestamp;
    uc                    *dtype;
    uc                    *attr;
    Zeo                    packet;
    struct node           *next;
};
typedef struct node        Node;

////////////////////////////////////////////////////////////////////////////////////////
//
// Important chart component data
//
struct session_t
{
    int                    count;
    FILE                  *in;
    char                  *infile;
    char                   sessionstart;
    int                    timeindex;
    ssi                    step;
    ssi                    stride;
    ssi                    lm;
    ssi                    rm;
    ssi                    um;
    ssi                    bm;
    uc                     interval;
    uc                     threshold;
    uc                    *title;
    uc                    *timestamp;
    uc                     qtot[5];
    uc                     type;
    usi                    wide;
    usi                    wpad;
    usi                    high;
    usi                    hpad;
    usi                    startmin;
    usi                    endmin;
    usi                    totals[6];
    ui                     attr;
    struct session_t      *next;
    Node                  *data;
};
typedef struct session_t   Session;

////////////////////////////////////////////////////////////////////////////////////////
//
// struct io is a container for the various file streams
//
struct fio
{
    char                  *infile;
    char                  *outfile;
    char                   flags[32];
    usi                    totals[6];
    void                  (*outfunction)(gdImagePtr, FILE *, int);
    FILE                  *in;
    FILE                  *out;
    FILE                  *verbose;
    FILE                  *debug;
    Session               *current;
};
typedef struct fio         IO;

////////////////////////////////////////////////////////////////////////////////////////
//
// Zeotools global variables
//
extern int quit;
extern IO  io;

////////////////////////////////////////////////////////////////////////////////////////
//
// Function Prototypes
//
void     display_version (void);
uc      *getsleepstate   (uc);
uc      *readsleepstate  (Zeo, uc *);
usi      getminutes      (char *);
uc       getseconds      (char *);
uc       bin2pos         (ui);
ui       pos2bin         (uc);
char    *session_time    (char *);
char    *getval          (uc);
uc       getflag         (uc);
char    *getevent        (Zeo, char *);
Session *parseinput      (Session *);
Node    *read_packet     (Session *, Node *);
void     wrapup          (int);
uc       logtwo          (ui);

#endif
