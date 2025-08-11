#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "zeoread.h"

void init(void)
{
	int fd;

	// Check for verbosity being enabled, and take appropriate action;
	// we'll either be displaying verbose messages to STDOUT or /dev/null
	//
	if(io.verbose == NULL)
	{
		io.verbose = fopen("/dev/null", "w");
		if (io.verbose == NULL)
		{
			fprintf(stderr, "Error opening /dev/null for writing\n");
			exit(1);
		}
	}

	// Check for debug mode being enabled. In debug mode, some additional
	// outputs take place- like individual variable values during certain
	// calculations (like timestamp bytes), and our output file is FORCED
	// to be STDOUT-- no external file writing can natively occur while
	// debugging. This is by design.
	//
	if(io.debug != NULL)
		io.debug = io.out = stdout;
	else
	{
		io.debug = fopen("/dev/null", "w");
		if (io.debug == NULL)
		{
			fprintf(stderr, "Error opening /dev/null for writing\n");
			exit(1);
		}
	}

	// Some banner messages announcing the various modes
	//
	fprintf(io.verbose, "[verbose] Verbosity Enabled.\n");
	fprintf(io.debug,   "  [debug] Debugging Enabled.\n");

	// Determine if an input file has been specified, and try to open either
	// it or use STDIN
	//
	if (io.infile == NULL)
	{
		fprintf(io.verbose, "[verbose] Using STDIN for input   ... ");
		io.in = stdin;
	}
	else
	{
		fprintf(io.verbose, "[verbose] Opening %s as ", io.infile);

		// Open and obtain file descriptor
		//
		fd = open(io.infile, O_RDWR | O_NONBLOCK);

		// Check for serial access mode
		//
		if (io.flags[SERIAL] == ENABLED)
		{
			fprintf(io.verbose, "raw serial ");

			// Set up proper serial port operations
			//
			tcgetattr(fd, &(io.original));
			tcgetattr(fd, &(io.options));
			cfsetospeed(&(io.options), B38400);
			io.options.c_cflag |= (CLOCAL | CREAD);
			io.options.c_cflag &= ~PARENB;
			io.options.c_cflag &= ~CSTOPB;
			io.options.c_cflag &= ~CSIZE;
			io.options.c_cflag |= CS8;
			io.options.c_lflag |= ~(ICANON | ECHO | ECHOE | ISIG);
			cfmakeraw(&(io.options));

			if (tcsetattr(fd, TCSANOW, &(io.options)) < 0)
				perror("tcsetattr ICANON");
		}
		fprintf(io.verbose, "input ... ");

		// Check for error condition
		//
		if (fd == -1)
		{
			fprintf(io.verbose, "FAILED\n");
			fprintf(stderr, "  [error] Unable to open '%s'!\n", io.infile);
			exit(1);
		}

		// Obtain an actual FILE pointer
		//
		io.in = fdopen(fd, "rb");
	}

	if (io.in == NULL)
	{
		fprintf(io.verbose, "FAILED\n");
		fprintf(stderr, "  [error] Unable to open '%s' for reading!\n", io.infile);
		exit(1);
	}
	else
		fprintf(io.verbose, "OK\n");

	// Determine if an output file has been specified, and try to open either
	// it or go with the default output data stream/file pointer of STDOUT.
	//
	if (io.outfile == NULL)
	{
		fprintf(io.verbose, "[verbose] Using STDOUT for output ... ");
		io.out = stdout;
	}
	else
	{
		fprintf(io.verbose, "[verbose] Opening %s for output ... ", io.outfile);
		io.out = fopen(io.outfile, "w");
	}

	if (io.out == NULL)
	{
		fprintf(io.verbose, "FAILED\n");
		fprintf(stderr, "  [error] Unable to open '%s' for writing!\n", io.outfile);
		exit(1);
	}
	else
		fprintf(io.verbose, "OK\n");

	// Disable buffering to input and output
	//
	if (io.flags[SERIAL] == ENABLED)
	{
		fprintf(io.verbose, "[verbose] Disabling buffering on File I/O.\n");
		setvbuf(io.in,  NULL, _IONBF, 0);
		setvbuf(io.out, NULL, _IONBF, 0);
	}
}
