# Pdplot 

This is the source to Pdplot, an X11 graphing tool for ASCII data
streams.  The resulting plots can be output in postscript, png, dxf,
svg, hpgl, and piglet formats for inclusion in lyx, msword and
libreoffice documents. 

Pdplot will autoscale a file of x and y values, one per line.  If the x
values are not monotonically increasing, a new pen color is
automatically generated.  Various ascii commands may be included in the
file to control plotting.  Examples are "title <title of the plot>" to
title the plot, "xscale 1 <name_of_x_axis>" to label the x axis of the
plot, "nextygraph" for generating a second plot on the same page, and so
forth. 

Pdplot duplicates the command set of the Agilent/HP graphing package
Autoplot written by Bob Jewett.  It is written in C and Xlib and is
released under GPL v2.  The author is Rick Walker
(walker@omnisterra.com).  The Pdplot git repository is at
http://www.omnisterra.com/git. 

To build Pdplot, do:

    make depend
    make
    sudo make install

The binary (pdplot) and launching script (pd) will be put in
/usr/local/bin/ and the font files with go to /usr/local/lib/pdplot

Pdplot runs a daemon and uses a fifo pipe file for input.  The location
for the fifo is specified in the pd script and defaults to
/var/spool/sockets/pdplot/.  Pd will attempt to create this directory
the first time it runs, but if there is a permission problem, you may
have to make this directory by hand as superuser. 

See the pd.1 man page for details (man pd). 

Here's a simple plot to try:

    ----------- cut here -------------
    title XYZ stock price
    xscale 1 year
    yscale 1 price
    1999 50
    2000 52
    2001 55
    2004 60
    ----------- cut here -------------

Save as stock.pd and run "pd stock.pd" or "pd < stock.pd"

![XYZ stock plot](images/demo.png)

Here's a little awk script to plot a sinewave:

    ----------- cut here -------------
    awk '
       BEGIN {
         print "title sine wave"
         print "xscale 1 value"
         print "yscale 1 time"
         for (i=0; i<=3; i+=.02) {
            print i, sin(2*3.14159*i)
         }
       }
    '
    ----------- cut here -------------

Save as sine.awk, do "chmod -x sine.awk", and then run "sine.awk | pd". 

If you make the obvious modification to sine.awk to create cosine.awk,
then you can add the cosine plot to the *existing* graph by doing
"cosine.awk | pd -n".   The -n option adds the new data to the existing
data, rescales the axes and updates the graph.

![sine/cosine plot](images/sine.png)

Batch (no X11) use: "pdplot -b < script" never opens a window.  End the
script with an "svg name" (or "post name") command to write name.svg and
exit at end of input.  -W and -H set the virtual window size in pixels
(default 1000x600).  This is handy for generating figures from scripts or
over ssh.  The pd script does this for you:
"pd -b -W 1000 -H 400 -s fig1 data.txt" writes fig1.svg without using the
daemon or X11. This mode is useful for allowing copilot to generate plots
autonomously.
	
--
Rick Walker
