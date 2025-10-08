#include "logger.h"
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <sys/stat.h>

static FILE* log_file = NULL;
static FILE* err_file = NULL;
static FILE* unified_file = NULL;

void init_logger() {
    mkdir("Err", 0755);
    log_file = fopen("cdpiLog.log", "a");
    err_file = fopen("Err/cdpiErr.log", "a");
    unified_file = fopen("cdpiUL.log", "a");
}

void log_info(const char* format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(stdout, format, args);
    vfprintf(log_file, format, args);
    vfprintf(unified_file, format, args);
    va_end(args);
}

void log_error(const char* format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    vfprintf(err_file, format, args);
    vfprintf(unified_file, format, args);
    va_end(args);
}
