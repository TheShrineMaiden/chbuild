#ifndef CHLOG_H_
#define CHLOG_H_

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

typedef enum 
{
    CH_NONE = 0,
    CH_LOG_DEBUG,
    CH_LOG_CODE,
    CH_LOG_INFO, 
    CH_LOG_WARNING,
    CH_LOG_ERROR,
    CH_LOG_FATAL,
    __count__
} LOG_LEVEL;

#define ESC "\x1b["
#define RESET ESC"0m"

static const char* log_header[__count__] = { "", "[DEBUG]", "[CODE]", "[INFO]", "[WARNING]", "[ERROR]", "[FATAL]" };
static const char* log_color[__count__] = { "", ESC"38;5;105m", ESC"38;5;112m", ESC"38;5;33m", ESC"38;5;226m", ESC"38;5;196m", ESC"38;5;135m" };

static void ch_log(LOG_LEVEL level, const char* fmt, ...) 
{
#ifdef CHLOG_COLORED_HEADER
    fprintf(stdout, "%s%s "RESET, log_color[level], log_header[level]);
#else
    fprintf(stdout, "%s "RESET, log_header[level]);
#endif //CHLOG_COLORED_HEADER

#ifdef CHLOG_ALIGN_MSG
    if (level != CH_NONE)
        for (size_t i = 0; i < strlen(log_header[CH_LOG_WARNING]) - strlen(log_header[level]); i++) fprintf(stdout, " ");
#endif //CHLOG_ALIGN_MSG

    FILE* stream = (level > 3) ? stderr : stdout;

    va_list list;
    va_start(list, fmt);
    vfprintf(stream, fmt, list);
    va_end(list);
}

static void ch_log_newline(LOG_LEVEL level, const char* fmt, ...) 
{
#ifdef CHLOG_COLORED_HEADER
    fprintf(stdout, "\n%s%s "RESET, log_color[level], log_header[level]);
#else
    fprintf(stdout, "\n%s "RESET, log_header[level]);
#endif //CHLOG_COLORED_HEADER

#ifdef CHLOG_ALIGN_MSG
    if (level != CH_NONE)
        for (size_t i = 0; i < strlen(log_header[CH_LOG_WARNING]) - strlen(log_header[level]); i++) fprintf(stdout, " ");
#endif //CHLOG_ALIGN_MSG

    FILE* stream = (level > 3) ? stderr : stdout;

    va_list list;
    va_start(list, fmt);
    vfprintf(stream, fmt, list);
    va_end(list);
}

#define ch_log_break() ch_log(CH_NONE, "\n")

#endif //CHLOG_H_