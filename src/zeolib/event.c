#include "zeoread.h"

uc *getsleepstate (uc value)
{
	uc *attr      = NULL;
	switch (value)
	{
		case AWAKE:
			attr  = (uc *) malloc (sizeof (uc) * strlen ("Awake") + 1);
			snprintf ((char *) attr, strlen ("Awake") + 1, "%s",  "Awake");
			break;

		case REM:
			attr  = (uc *) malloc (sizeof (uc) * strlen ("REM") + 1);
			snprintf ((char *) attr, strlen ("REM") + 1, "%s",  "REM");
			break;

		case LIGHT:
			attr  = (uc *) malloc (sizeof (uc) * strlen ("Light") + 1);
			snprintf ((char *) attr, strlen ("Light") + 1, "%s",  "Light");
			break;

		case DEEP:
			attr  = (uc *) malloc (sizeof (uc) * strlen ("Deep") + 1);
			snprintf ((char *) attr, strlen ("Deep") + 1, "%s",  "Deep");
			break;

		default:
			attr  = (uc *) malloc (sizeof (uc) * strlen ("Undefined") + 1);
			snprintf ((char *) attr, strlen ("Undefined") + 1, "%s",  "Undefined");
			break;
	}
	return (attr);
}

char *getval (uc val)
{
	char *item  = (char *) malloc (sizeof (char) * D_LEN);

	switch (val)
	{
		case EVENT:
			snprintf (item, D_LEN, "Event");
			break;
			
		case SLICE:
			snprintf (item, D_LEN, "SliceEnd");
			break;

		case VERSION:
			snprintf (item, D_LEN, "Version");
			break;

		case WAVEFORM:
			snprintf (item, D_LEN, "WaveForm");
			break;

		case FREQBINS:
			snprintf (item, D_LEN, "FrequencyBins");
			break;
			
		case SQI:
			snprintf (item, D_LEN, "SQI");
			break;

		case TIMESTAMP:
			snprintf (item, D_LEN, "ZeoTimeStamp");
			break;

		case IMPEDANCE:
			snprintf (item, D_LEN, "Impedance");
			break;
			
		case BADSIGNAL:
			snprintf (item, D_LEN, "BadSignal");
			break;

		case SLEEPSTAGE:
			snprintf (item, D_LEN, "SleepStage");
			break;

		case TITLE:
			snprintf (item, D_LEN, "Title");
			break;

		case MARKERS:
			snprintf (item, D_LEN, "Markers");
			break;

		case HEADBAND:
			snprintf (item, D_LEN, "Headband");
			break;

		case SLEEPONSET:
			snprintf (item, D_LEN, "SleepOnset");
			break;

		case NIGHTSTART:
			snprintf (item, D_LEN, "NightStart");
			break;

		case SESSION:
			snprintf (item, D_LEN, "AutoSession");
			break;

		case OMIT:
			snprintf (item, D_LEN, "Omit");
			break;

		case PIE:
			snprintf (item, D_LEN, "PieChart");
			break;

		case OVERVIEW:
			snprintf (item, D_LEN, "Overview");
			break;

		case SUMMARY:
			snprintf (item, D_LEN, "Summary");
			break;

		case FANCY:
			snprintf (item, D_LEN, "FancyDisplay");
			break;

		case NAPTILE:
			snprintf (item, D_LEN, "TileNapData");
			break;

		case GRAPH:
			snprintf (item, D_LEN, "Graph");
			break;

		case LIST:
			snprintf (item, D_LEN, "ListSession");
			break;

		default:
			snprintf (item, D_LEN, "Undefined (0x%.2hhX)", val);
			break;
	}

	return (item);
}

usi getminutes (char *timestamp)
{
	usi index                 = 0;
	usi conv                  = 600;
	usi minutetally           = 0;

	for (index=0; index<5; index++)
	{
		switch (index)
		{
			case 0:
				conv          = 600;
				break;

			case 1:
				conv          = 60;
				break;

			case 3:
				conv          = 10;
				break;

			case 4:
				conv          = 1;
				break;
		}

		if (timestamp[index] != ':')
			minutetally      += (timestamp[index] - 48) * conv;
	}
	return (minutetally);
}

uc getseconds (char *timestamp)
{
	uc index                  = 0;
	uc conv                   = 10;
	uc secondtally            = 0;

	for(index=6; index<=7; index++)
	{
		secondtally          += ((timestamp[index] - 48) * conv);
		conv                  = conv / 10;
	}
	return (secondtally);
}

char *getevent (Zeo msg, char *attr)
{
	switch (msg.data[0])
	{
		case 0x05:
			snprintf (attr, D_LEN, "%s",  "NightStart");
			break;

		case 0x07:
			snprintf (attr, D_LEN, "%s",  "SleepOnset");
			break;

		case 0x0e:
			snprintf (attr, D_LEN, "%s",  "HeadbandDocked");
			break;

		case 0x0f:
			snprintf (attr, D_LEN, "%s",  "HeadbandUndocked");
			break;

		case 0x10:
			snprintf (attr, D_LEN, "%s",  "AlarmOff");
			break;

		case 0x11:
			snprintf (attr, D_LEN, "%s",  "AlarmSnooze");
			break;

		case 0x14:
			snprintf (attr, D_LEN, "%s",  "AlarmPlay");
			break;

		case 0x15:
			snprintf (attr, D_LEN, "%s",  "NightEnd");
			break;

		case 0x24:
			snprintf (attr, D_LEN, "%s",  "NewHeadband");
			break;

		default:
			snprintf (attr, D_LEN, "%s",  "INVALID");
			break;
	}

	return (attr);
}

uc *readsleepstate (Zeo msg, uc *attr)
{
	switch (msg.data[0])
	{
		case UNDEFINED:
			snprintf ((char *) attr, 10, "%s",  "Undefined");
			break;

		case AWAKE:
			snprintf ((char *) attr, 6, "%s",  "Awake");
			break;

		case REM:
			snprintf ((char *) attr, 4, "%s",  "REM");
			break;

		case LIGHT:
			snprintf ((char *) attr, 6, "%s",  "Light");
			break;

		case DEEP:
			snprintf ((char *) attr, 5, "%s",  "Deep");
			break;

		default:
			msg.flag  = PARTSHOW;
			break;
	}
	io.totals[msg.data[0]] = io.totals[msg.data[0]] + 1;

	return(attr);
}

//////////////////////////////////////////////////////////////////////
//
// bin2pos()  - converts binary flag value to fio flags array index
//
uc bin2pos (ui flag)
{
	uc retval       = 0;
	ui match        = 1;

	while (match   <  flag)
	{
			retval  = retval +  1;
			match   = match  << 1;
	}
	return (retval);
}

//////////////////////////////////////////////////////////////////////
//
// pos2bin()  - converts array index to binary flag
//
ui pos2bin (uc pos)
{
	int  index      = 0;
	ui   value      = 1;

	while (index   != pos)
	{
		index       = index  +  1;
		value       = value  *  2;
	}

	return (value);
}

