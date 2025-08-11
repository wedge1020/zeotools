#include "zeoread.h"

char * getevent(Zeo msg, char *attr)
{
	switch(msg.data[0])
	{
		case 0x05:
			snprintf(attr, 21, "%-21s",  "NightStart");
			break;

		case 0x07:
			snprintf(attr, 21, "%-21s",  "SleepOnset");
			break;

		case 0x0e:
			snprintf(attr, 21, "%-21s",  "HeadbandDocked");
			break;

		case 0x0f:
			snprintf(attr, 21, "%-21s",  "HeadbandUndocked");
			break;

		case 0x10:
			snprintf(attr, 21, "%-21s",  "AlarmOff");
			break;

		case 0x11:
			snprintf(attr, 21, "%-21s",  "AlarmSnooze");
			break;

		case 0x14:
			snprintf(attr, 21, "%-21s",  "AlarmPlay");
			break;

		case 0x15:
			snprintf(attr, 21, "%-21s",  "NightEnd");
			break;

		case 0x24:
			snprintf(attr, 21, "%-21s",  "NewHeadband");
			break;

		default:
			snprintf(attr, 21,           "INVALID");
			break;
	}
	return(attr);
}

char * getsleepstate(Zeo msg, char *attr)
{
	switch(msg.data[0])
	{
		case 0x00:
			snprintf(attr, 21, "%-21s",  "Undefined");
			break;

		case 0x01:
			snprintf(attr, 21, "%-21s",  "Awake");
			break;

		case 0x02:
			snprintf(attr, 21, "%-21s",  "REM");
			break;

		case 0x03:
			snprintf(attr, 21, "%-21s",  "Light");
			break;

		case 0x04:
			snprintf(attr, 21, "%-21s",  "Deep");
			break;

		default:
			msg.flag = PARTSHOW;
			break;
	}
	return(attr);
}

char * getval(int val)
{
	char *item = (char *) malloc (sizeof(char) * 14);

	switch(val)
	{
		case EVENT:
			snprintf(item, 21, "Event");	
			break;

		case TIMESTAMP:
			snprintf(item, 21, "ZeoTimeStamp");	
			break;

		case VERSION:
			snprintf(item, 21, "Version");	
			break;
			
		case BADSIGNAL:
			snprintf(item, 21, "BadSignal");	
			break;
			
		case SQI:
			snprintf(item, 21, "SQI");	
			break;
			
		case SLICE:
			snprintf(item, 21, "Slice");	
			break;
			
		case FREQBINS:
			snprintf(item, 21, "FrequencyBins");	
			break;
			
		case WAVEFORM:
			snprintf(item, 21, "WaveForm");	
			break;
			
		case IMPEDANCE:
			snprintf(item, 21, "Impedance");	
			break;
			
		case SLEEPSTAGE:
			snprintf(item, 21, "SleepStage");	
			break;
			
		case GRAPH:
			snprintf(item, 21, "Graph");	
			break;
			
		case SERIAL:
			snprintf(item, 21, "Serial");	
			break;
			
		case SESSION:
			snprintf(item, 21, "AutoSession");	
			break;
			
		default:
			snprintf(item, 21, "Undefined");	
			break;
	}

	return(item);
}

unsigned char getflag(unsigned char data)
{
	unsigned char retval = UNDEFINED;

	switch(data)
	{
		case 0x00:
			retval = EVENT;
			break;
				
		case 0x02:
			retval = SLICE;
			break;
				
		case 0x03:
			retval = VERSION;
			break;
				
		case 0x80:
			retval = WAVEFORM;
			break;
				
		case 0x83:
			retval = FREQBINS;
			break;
				
		case 0x84:
			retval = SQI;
			break;
				
		case 0x8A:
			retval = TIMESTAMP;
			break;
				
		case 0x97:
			retval = IMPEDANCE;
			break;
				
		case 0x9C:
			retval = BADSIGNAL;
			break;
				
		case 0x9D:
			retval = SLEEPSTAGE;
			break;
				
		default:
			retval = UNDEFINED;
			break;
	}
	return(retval);
}
