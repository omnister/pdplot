/* 
 * label.c: nice graph labeling
 *     adapted from from:
 *     "Graphic Gems in C"
 *     Paul Heckbert 2 Dec 88
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "points.h"

#define MAX(a,b) (((a)>(b))?(a):(b))

static double nicenum();

// The dry run rounds the range outward, so recomputing the spacing from the
// widened range can pick a different step.  Choose the nice step near d that
// lands exactly on both ends, and is closest to the requested tick count.
static double matchspacing(double min, double max, double d, int nticks) {
    static const double f[] = { 1.0, 0.5, 0.2, 2.0, 5.0 };
    double best = d, c, q;
    int i, n, bestdiff = -1, diff;

    for (i = 0; i < 5; i++) {
	c = d * f[i];
	n = (int)rint((max - min) / c);
	q = min / c;
	if (fabs(q - rint(q)) > 1e-6 || fabs(max / c - rint(max / c)) > 1e-6) {
	    continue;
	}
	diff = abs(n - nticks);
	if (bestdiff < 0 || diff < bestdiff) {
	    bestdiff = diff;
	    best = c;
	}
    }
    return best;
}

void maxxdiv(double nticks)  {
    nxticks=(int) nticks;
}

void maxydiv(double nticks)  {
    nyticks=(int) nticks;
}

void loose_label(PLOTDAT *pd, double *min, double *max, int nticks, int axis, int dolabel,
int logmode, int dryrun) {
    char str[6], temp[20];
    double d;	/* tick mark spacing */
    double graphmin, graphmax;
    double range, x;
    int k, ntick;
    double tick_value, label_value;

    if (logmode != 1) {	// just do linear scaling

	range = nicenum(*max-*min, 0); 	/* we expect min!=max */
	// d = nicenum(range/(double)(nticks+4),1);
	d = nicenum(range/(double)(nticks),1);
	if (dryrun) {
	    graphmin = floor(*min/d)*d;
	    graphmax = ceil(*max/d)*d;
	} else {
	    graphmin = *min;
	    graphmax = *max;
	    d = matchspacing(graphmin, graphmax, d, nticks);
	}

	// int nfrac;
	// nfrac = MAX(3-floor(log10(range/d)),0);	/* # frac digits to show */
	// sprintf(str,"%%.%dg", nfrac); 	/* simplest axis labels */
	sprintf(str,"%%g"); 	

	// printf("range = %g d = %g, nfrac=%d\n", range, d, nfrac);

	if (!dryrun) {
	    ntick = (int)rint((graphmax - graphmin) / d);
	    for (k = 0; k <= ntick; ++k) {
		tick_value = graphmin + k * d;

		/* Draw interior graticules only, as the original first loop did. */
		if (k > 0 && k < ntick) {
		    gridline(pd, (tick_value - graphmin) / (graphmax - graphmin), axis);
                }

		if (dolabel) {
		    label_value = (d / 100.0) * rint(tick_value / (d / 100.0));
		    sprintf(temp, str, label_value);
		    gridlabel(pd, temp, (tick_value - graphmin) / (graphmax - graphmin), axis);
		}
            }
	}
	*min  = graphmin;
	*max  = graphmax;

    } else {	// log mode, so do scaling by decades

	if (dryrun) {
	    graphmin = floor(*min);
	    graphmax =  ceil(*max);
	} else {
	    graphmin = *min;
	    graphmax = *max;
	}

	if (!dryrun) {
	    for (x=graphmin+1; x<graphmax-0.5; x++) {
		gridline(pd, (x-graphmin)/(graphmax-graphmin), axis);
	    }
	    for (x=graphmin; x<graphmax+0.5; x++) {
		sprintf(temp, "%g", pow(10.0,x));
		if (dolabel) {
		    gridlabel(pd, temp, (x-graphmin)/(graphmax-graphmin), axis);
		}
	    }
	}

	*min = graphmin;
	*max = graphmax;
    }
}

/*
 * nicenum: find a "nice" number approximately equal to x.
 * Round the number if round=1, take ceiling if round=0
 */

static double nicenum(x,round)
double x;
int round;
{
    int exp;	/* exponent of x */
    double f;	/* fractional part of x */
    double nf;	/* nice, rounded fraction */


    exp = floor(log10(x));
    f = x/pow(10.0, (double) exp);	/* between 1 and 10 */

    if (round) {
        if (f<1.5) nf = 1.0;
	else if (f<3.0) nf = 2.0;
	else if (f<7.0) nf = 5.0;
	else nf = 10.0;
    } else {
        if (f<1.0) nf = 1.0;
	else if (f<2.0) nf = 2.0;
	else if (f<5.0) nf = 5.0;
	else nf = 10.0;
    }

    return nf*pow(10.0, (double) exp);
}

#define NTICK 9	/* desired number of tick marks */

void testmain(int argc, char ** argv) {
    double min, max;
    PLOTDAT foo;
    if (argc!=3) {
    	fprintf(stderr,"usage: label <min> <max>\n");
	exit(1);
    }
    min = atof(argv[1]);
    max = atof(argv[2]);
    loose_label(&foo, &min,&max,NTICK,1,1,0,0);
}
