#include <time.h>
#include "zeoread.h"

void post_process(Zeo msg, char *dtype, char *attr)
{
	int i, loop;
	struct tm *mytime;

	mytime = localtime(&(msg.timestamp));

	if ((io.flags[msg.flag] != NOSHOW) && (io.sessionstart == ENABLED))
	{
		// Display the obtained data in a nicely formatted way if normal 
		// operating mode
		//
		if (io.flags[GRAPH] == DISABLED)
		{
			fprintf(io.debug, "[%u.%5.5hu] ",   (int)msg.timestamp, msg.subtime);
			fprintf(io.out,   "%.2d/%.2d/%4d ", mytime -> tm_mon + 1,         \
											    mytime -> tm_mday,            \
												mytime -> tm_year + 1900);
		}

		// Standard time display prior to each entry
		//
		fprintf(io.out,   "%.2d:%.2d:%.2d",     (mytime -> tm_hour + 4) % 24, \
											    mytime -> tm_min,             \
		                                        mytime -> tm_sec);

		// Again, allow for debugging and standard information display
		// when not in graphing mode
		//
		if (io.flags[GRAPH] == DISABLED)
		{
			fprintf(io.debug, " checksum: 0x%.2hhX",  msg.checksum);
			fprintf(io.debug, " len: %3hu",     msg.length + 1);
			fprintf(io.debug, " seq: %3hu",     msg.seqnum);
			fprintf(io.out,   " type:");
		}

		// Display the long form data type (regardless of graph mode status)
		//
		fprintf(io.out,       " %s",            dtype);

		if (io.flags[msg.flag] == CUSTSHOW)
		{
			if (io.flags[GRAPH] == DISABLED)
				fprintf(io.out, " attr:");
			fprintf(io.out,   " %s",            attr);
		}
		else if (io.flags[msg.flag] == FULLSHOW)
		{
			fprintf(io.out, "\ndata:\t");
			i = 0;
		}
		else
		{
			fprintf(io.out, " data: ");
			i = msg.length - 1;
		}

		if (io.flags[msg.flag] != CUSTSHOW)
		{
			loop = 0;
			
			while(loop < msg.length)					
			{
				fprintf(io.out, "%.2hhX ", msg.data[i]);
				if ((i % 25) == 24)
					fprintf(io.out, "\n\t");

				if (io.flags[msg.flag] == FULLSHOW)
					i++;
				else
					i--;

				loop++;
			}
		}
		fprintf(io.out, "\n");

		if(strncasecmp(attr,"HeadbandDocked", 14) == 0)
		{
			io.sessionstart = DISABLED;
			fprintf(io.verbose, "[verbose] Session Ended by virtue of %s\n", attr);
		}

	}
}
