#ifndef EP_FILES_H
#define EP_FILES_H
/* The system's calls for files. Within the program a path is in UTF-8 on Windows as on Linux, so on Windows the usual calls
   are replaced here by those of files_windows.c. Elsewhere this only includes the usual headers. */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#define same_path(first, second) (!strcmp(first, second))
#endif
