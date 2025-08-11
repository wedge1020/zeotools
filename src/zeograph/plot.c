#include "zeograph.h"
#include "gdfontmb.h"
#include "gdfontl.h"
#include "gdfontt.h"

void plot_legend(Session *current)
{
	unsigned char tmpstr[3];
	unsigned short int max, min, pad, x, y;
	short int i;

	// Session legend
	//
	for(i = AWAKE; i <= DEEP; i++)
	{
		min = (int)(current -> high * 0.68) - (((5 - (i + 1)) % 5) *
			  (((int)(current -> high * 0.68) - current -> um) / 4));
		min = min + graph.h_offset;
		max = (int)(current -> high * 0.68) - (((5 - i) % 5) * 
			  (((int)(current -> high * 0.68) - current -> um) / 4));
		max = max + graph.h_offset;
		pad = ((gdFontGetTiny() -> w) * strlen((char *)getsleepstate(i)));

		x   = graph.w_offset + (current -> lm - (gdFontGetTiny() -> h)) - 4;
		gdImageFilledRectangle(graph.img, (x - 4), min,
							  (x + 4), max, graph.colortheme[i]);
		gdImageStringUp(graph.img, gdFontGetTiny(), (x - 4),
		  (min - ((min - max - pad) / 2) - 1), getsleepstate(i), graph.color[WHITE]);
	}

	// Display chart title
	//
	if ((io.current != NULL) && (io.current -> title != NULL))
	{
	x = (current -> wide + current -> wpad) / 2;
	x = x - (strlen((char *)io.current -> title) * ((gdFontGetLarge() -> w) / 2));
	x = x + graph.w_offset;

	y = ((current -> um / 2) - ((gdFontGetLarge() -> h) / 2));
	y = y + graph.h_offset;

	gdImageString(graph.img, gdFontGetLarge(), x, y,
					current->title, graph.color[BLACK]);
	}
	// Displaf SQI axis if it is enabled
	//
	if ((current -> attr & SQI) > 0)
	{
		x = graph.w_offset + ((current -> rm) + 8);
		y = graph.h_offset + ((current -> um) + ((gdFontGetTiny() -> h) / 2) / 2);
		for(i = 32; i >= 0; i -= 8)
		{
			if(i == 0)
				snprintf((char *)tmpstr, 3, "%hhu", i);
			else
				snprintf((char *)tmpstr, 3, "%hhu", (i-1));

			gdImageString(graph.img, gdFontGetTiny(), x, y,
							tmpstr, graph.color[BLUE]);
			y = y + 24;
		}
	}
}

void plot_chart(Session *current)
{
	Node *tmp;

	short int min = 0, max = 0, pad = 0;
	unsigned short int lastmin = 0;
	unsigned short int x, y;
	unsigned short int tx, txs, txl, ty;
	short int i, j = 0;

	gdImageLine(graph.img, current -> lm, (int)(current -> high*0.73), current -> rm,
				(int)(current -> high*0.73), graph.color[RED]);  

	// Useful variables for timestamp reporting
	//
	ty = y = graph.h_offset + (current -> high - 25);
	tx = txs = x = graph.w_offset + current -> lm;
	txl = graph.w_offset + (current -> wide - (current -> lm - 1));

	tmp = current -> data;
	while(tmp != NULL)
	{
		fprintf(io.debug, "  [debug] %s tally (%s)\n", tmp->dtype, tmp->timestamp);
		if (strncasecmp((const char *)tmp -> dtype, "SleepStage", 14) == 0)
		{
			lastmin = getminutes((char *)tmp -> timestamp);
			if(lastmin < current -> startmin)
				lastmin = lastmin + (60 * 24);

			if((lastmin % (current -> interval)) == 0)
			{
				if(j == 0)
				{
					tx = 4 + x - ((gdFontGetMediumBold()-> h) / 2);
					ty = y + (strlen((const char *)session_time((char *)tmp->timestamp)) *
						 (gdFontGetMediumBold() -> w) / 2);

					if (((tx - txs) >= ((gdFontGetMediumBold() -> w) * 2)) &&
						((txl - tx) >= ((gdFontGetMediumBold() -> w) * 2)))
					{
						gdImageStringUp(graph.img, gdFontGetMediumBold(), tx, ty,
						  (unsigned char *)session_time((char *)tmp->timestamp),
						  graph.color[BLACK]);

						fprintf(io.debug, "  [debug] Reporting timestamp: %s\n",
										tmp->timestamp);
						j++;
					}
				}
				else
					j = 0;
			}

			fprintf(io.debug, "  [debug] Sleep tally (%s)\n", tmp -> attr);
			if(strncasecmp((const char *)tmp -> attr,      "Awake", 5) == 0)
				i = AWAKE;
			else if(strncasecmp((const char *)tmp -> attr,   "REM", 3) == 0)
				i = REM;
			else if(strncasecmp((const char *)tmp -> attr, "Light", 5) == 0)
				i = LIGHT;
			else if(strncasecmp((const char *)tmp -> attr,  "Deep", 4) == 0)
				i = DEEP;
			else
				i = UNDEFINED;

			if (getminutes((char *)tmp -> timestamp) <= current -> endmin)
			{
				min = graph.h_offset + (int)(current -> high * 0.68);
				max = graph.h_offset + (int)(current -> high * 0.68) -
						   (((5 - i) % 5) * ((min - current -> um) / 4));
				pad = 0;

				if (((current -> attr & FANCY) > 0) && (i != UNDEFINED))
				{
					pad = (current -> stride) / 4;
					gdImageFilledArc(graph.img, x + ((current -> stride) / 2),
						min, current -> stride + 1, current -> stride + 1,
						0, 360, graph.colortheme[i], gdArc);
					gdImageFilledArc(graph.img, x + ((current -> stride) / 2),
						max + pad, current -> stride,
						current -> stride, 0, 360, graph.colortheme[i], gdArc);
				}

				if ((i != UNDEFINED) || ((graph.attr & OMIT) > 0))
				{
					gdImageFilledRectangle(graph.img, x, (min - pad),
						x + (current -> stride), (max+pad), graph.colortheme[i]);
				}
			}
			current -> totals[i] = current -> totals[i] + 1;
			graph.totals[i]      = graph.totals[i]      + 1;

			x = x + current -> step;
		}
		else if (strncasecmp((const char *)tmp -> dtype, "Event", 14) == 0)
		{
			if((graph.attr & MARKERS) > 0)
			{
				if((strncasecmp((const char *)tmp -> attr, "Headband", 8) == 0) &&
				   ((graph.attr & HEADBAND) > 0))
				{
					gdImageLine(graph.img, (x-1),
								(int)(current -> high * 0.80) + graph.h_offset,
								(x-1),
								current -> um + graph.h_offset, graph.color[BLUE]);  
					gdImageFilledArc(graph.img, (x-1),
								graph.h_offset + ((current -> um) - 2), 8,
								8, 0, 360, graph.color[BLUE], gdArc);
					gdImageFilledArc(graph.img, (x-1),
								(int)(current -> high * 0.78) + graph.h_offset,
								gdFontGetMediumBold() -> h,
								gdFontGetMediumBold() -> h,
								0, 360, graph.color[BLUE], gdArc);
					gdImageFilledArc(graph.img, (x-1),
								(int)(current -> high * 0.96) + graph.h_offset,
								gdFontGetMediumBold() -> h,
								gdFontGetMediumBold() -> h,
								0, 360, graph.color[BLUE], gdArc);
					gdImageFilledRectangle(graph.img,
								x - ((gdFontGetMediumBold() -> h) / 2) - 1,
								(int)(current -> high * 0.78) + graph.h_offset,
								x + ((gdFontGetMediumBold() -> h) / 2) - 1,
								(int)(current -> high * 0.96) + graph.h_offset,
								graph.color[BLUE]);
					gdImageStringUp(graph.img, gdFontGetMediumBold(),
								x - ((gdFontGetMediumBold() -> h) / 2) - 1,
								y + (strlen((const char *)session_time((char *)tmp -> timestamp)) * \
									(gdFontGetMediumBold() -> w) / 2),
								(unsigned char *)session_time((char *)tmp->timestamp),
								graph.color[WHITE]);
				}
				else if((strncasecmp((const char *)tmp -> attr, "SleepOnset", 21) == 0) &&
						((graph.attr & SLEEPONSET) > 0))
				{
					gdImageLine(graph.img, (x-1),
								(int)(current -> high * 0.68) + graph.h_offset,
								(x-1),
								current -> um + graph.h_offset,
								graph.color[BLACK]);  
					gdImageFilledArc(graph.img, (x-1),
								graph.h_offset + ((current -> um) - 2),
								8, 8, 0, 360, graph.color[BLACK], gdArc);
				}
				else if((strncasecmp((const char *)tmp->attr, "NightStart", 21) == 0) &&
						((graph.attr & NIGHTSTART) > 0))
				{
					gdImageLine(graph.img, (x-1),
								(int)(current -> high * 0.68) + graph.h_offset,
								(x-1),
								current -> um + graph.h_offset,
								graph.color[BLACK]);  
					gdImageFilledArc(graph.img, (x-1),
								graph.h_offset + ((current -> um) - 2),
								8, 8, 0, 360, graph.color[BLACK], gdArc);
				}
			}
		}
		tmp = tmp -> next;
	}
}

void plot_sqi(Session *current)
{
	Node *tmp;

	unsigned short int lastmin;

	float pct = 0.0;

	unsigned short int x, xl, y, yl, sqiavg = 0, sqicnt = 0, p;

	tmp = current -> data;
	if (tmp -> next != NULL)
		tmp = tmp -> next;

	x = xl = graph.w_offset + current -> lm;
	y = yl = graph.h_offset + (int)(current -> high * 0.68);
	while (tmp != NULL)
	{
		lastmin = getminutes((char *)tmp -> timestamp);
		while((tmp != NULL) && (lastmin == getminutes((char *)tmp -> timestamp)))
		{
			sqiavg = sqicnt = 0;
			while((tmp != NULL) && ((getseconds((char *)tmp -> timestamp) % 30) < 30))
			{
				if (strncasecmp((const char *)tmp -> dtype, "SleepStage", 10) == 0)
				{
					tmp = tmp -> next;
					break;
				}

				if (strncasecmp((const char *)tmp -> dtype, "SQI", 3) == 0)
				{
					sqiavg = sqiavg + atoi((const char *)tmp -> attr);
					sqicnt = sqicnt + 1;
				}
				tmp = tmp -> next;
			}

			if (((tmp != NULL) && strncasecmp((const char *)tmp -> dtype, "SQI", 3) == 0))
			{
				if (sqicnt > 0)
					sqiavg = sqiavg / sqicnt;

				if (sqiavg > 0)
					pct = (float)sqiavg / 31;
				else
					pct = 0;

				p = (int)(current -> high * 0.68);
				y = p - (int)((p - current -> um) * pct);
				gdImageLine(graph.img, xl + ((current -> stride) / 2), yl,
					x + ((current -> stride) / 2), y, graph.color[BLUE]);

				xl = x;
				yl = y;
				x = x + current -> step;
			}
		}
	}
}

void plot_summary(Session *current)
{
	short int startval, hival, loval, space, x, y; // min
	float pct = 0.0, totpct = 0.0, deg = 0.0;
	int count, i;
	char msg[40];

	hival = -1;
	loval = 999;

	if ((graph.attr & OMIT) > 0)
	{
		fprintf(io.verbose, "[verbose]     Attribute DISABLED: Undefined Data\n");
		startval = AWAKE;
	}
	else
	{
		fprintf(io.verbose, "[verbose]     Attribute enabled : Undefined Data\n");
		startval = UNDEFINED;
	}

	pct = 0;
	for(i = startval; i <= DEEP; i++)
	{
		if ((current -> totals[i] > 0) && (i > hival))
			hival = i;

		if ((current -> totals[i] > 0) && (i < loval))
			loval = i;

		pct = pct + (float)(current -> totals[i] / 2);
	}

	count = (int)pct;

	fprintf(io.verbose, "[verbose]     ------------------------------");
	space = 0;

	if (((graph.attr & PIE) > 0) || ((current -> attr & PIE) > 0))
	{
		fprintf(io.verbose, "---------");
		space = 6;
	}
	fprintf(io.verbose, "\n");

	if (((graph.attr & PIE) > 0) || ((current -> attr & PIE) > 0))
	{
		fprintf(io.verbose, "[verbose]     -- %*s%s%*s --\n",
				space, " ", "Sleep Session Results", space, " ");
	}
	else
	{
		space = 2;
		fprintf(io.verbose, "[verbose]     -- %*s%s%*s --\n",
				space, " ", "Sleep Session Report", space, " ");
	}

	fprintf(io.verbose, "[verbose]     ------------------------------");
	if (((graph.attr & PIE) > 0) || ((current -> attr & PIE) > 0))
		fprintf(io.verbose, "---------");
	fprintf(io.verbose, "\n");

	//min = 0;
	for(i = startval; i <= DEEP; i++)
	{
		pct = ((float)(current -> totals[i] / 2) * 100) / count;

		fprintf(io.verbose, "[verbose]     - %9s: %3u mins, ",
				getsleepstate(i), (current -> totals[i] / 2));

		if(pct < 100)
			fprintf(io.verbose, "%4.0f%%", pct);
		else
			fprintf(io.verbose, "%4hhu%%", (unsigned char)pct);

		totpct = totpct + pct;

		if (((graph.attr & SUMMARY) > 0) || ((current -> attr & SUMMARY) > 0))
		{
			x = ((current -> totals[i] / 2) / 60);
			y =  (current -> totals[i] / 2) - (x * 60);

			snprintf(msg, 39, "%9s: %.2u:%.2u (%3.0f%%)",
					 getsleepstate(i), x, y, pct);

			x = (current -> wide + current -> wpad) - current -> high;
			y = gdFontGetLarge() -> h + (int)((gdFontGetLarge() -> h) * 0.25);

			gdImageString(graph.img, gdFontGetLarge(), x, (current -> um) + (y * i),
							(unsigned char *)msg, graph.colortheme[i]);
		}
		
		if (((graph.attr & PIE) > 0) || ((current -> attr & PIE) > 0))
		{
			pct = (pct * 360) / 100;	// get degrees
			fprintf(io.verbose, ", %3.0f/360", pct);

			if (pct > 0)
			{
				x = graph.w_offset + current -> high - (int)(current -> high * 0.32);
				y = graph.h_offset + (current -> high / 2) + ((current -> um) / 4);
				gdImageFilledArc(graph.img,
					graph.w_offset + (current -> wide + (current -> high / 2)), y,
					x, x, (int)deg, (int)(pct + deg), graph.colortheme[i], gdArc);
			}
			
			deg = deg + pct;
		}
		
		fprintf(io.verbose, " -\n");
	}

	if (((graph.attr & SUMMARY) > 0) || ((current -> attr & SUMMARY) > 0))
	{
		x = count / 60;
		y = count - (x * 60);

		snprintf(msg, 39, "%9s: %.2u:%.2u (%3.0f%%)",
				 "Total", x, y, totpct);

		x = graph.w_offset + ((current -> wide + current -> wpad) - current -> high);
		y = gdFontGetLarge() -> h + (int)((gdFontGetLarge() -> h) * 0.25);

		gdImageLine(graph.img, x + (current -> lm),
					graph.h_offset + (int)(current -> high * 0.73),
					graph.w_offset + (current->wide+current->wpad)-(current->lm/2),
					graph.h_offset + (int)(current -> high * 0.73),
					graph.color[RED]);  

		gdImageString(graph.img, gdFontGetLarge(), x,
					graph.h_offset + (current -> um) + (y * 6),
					(unsigned char *)msg, graph.colortheme[UNDEFINED]);
	}

	fprintf(io.verbose, "[verbose]     ------------------------------");
	if (((graph.attr & PIE) > 0) || ((current -> attr & PIE) > 0))
		fprintf(io.verbose, "---------");
	fprintf(io.verbose, "\n");
	fprintf(io.verbose, "[verbose]     - %9s: %3hu mins, %4.0f%%",
						"Total", count, totpct);

	if (((graph.attr & PIE) > 0) || ((current -> attr & PIE) > 0))
		fprintf(io.verbose, ", %3.0f/360", deg);
	fprintf(io.verbose, " -\n");
	fprintf(io.verbose, "[verbose]     ------------------------------");
	if (((graph.attr & PIE) > 0) || ((current -> attr & PIE) > 0))
		fprintf(io.verbose, "---------");
	fprintf(io.verbose, "\n");
}
