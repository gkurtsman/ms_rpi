// License: Apache 2.0. See LICENSE file in root directory.
// Copyright(c) 2015-2017 Intel Corporation. All Rights Reserved.
// Copyright(c) 2018 Microset LTD. All Rights Reserved.
// Author: Gennadiy Kurtsman gkurtsman@microset.ru

#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/watchdog.h>
#include <errno.h>

#include <sys/time.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEBUG_MSR
#include "debug.h"
#include "ms-record-play.h"

int main(int argc, char * argv[])
{
	dbg ("%s",__func__);
	int watchdog_fd = open("/dev/watchdog", O_WRONLY);

	if (watchdog_fd == -1) {
		printf ("%s: Cannot open wdt file\n",__FILE__);
		return EXIT_FAILURE;
	}

	if (write(watchdog_fd, "\0", 1) < 0) {
		printf ("%s: cannot ping WDT\n", __FILE__);
		return EXIT_FAILURE;
	}
	dbg ("%s","ping");
	return EXIT_SUCCESS;
}
