#include "zeotools.h"

char *session_time (char *timestamp)
{
    char *newtime       = NULL;
    int   index         = 0;

    newtime             = (char *) malloc (sizeof(char) * 6);

	// timestamp is NULL! Causing segfault!!!

    for(index=0; index<5; index++)
        newtime[index]  = timestamp[index];

    newtime[5]          = '\0';

    return (newtime);
}
