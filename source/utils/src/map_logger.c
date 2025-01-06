/*
 * Copyright (c) 2025 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: ISC
 */

#include "map_logger.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>

#if defined(FEATURE_SUPPORT_RDKLOG)
#include "rdk_debug.h"
#endif

#define DBG_LOG_PATH "/tmp/ccsp-extender.log"
#define DBG_LOG_LEVEL "/tmp/ccsp-extender.dbg"

void get_formatted_time(char *time)
{
    struct tm *tm_info;
    struct timeval tv_now;
    char tmp[64];

    gettimeofday(&tv_now, NULL);
    tm_info = localtime(&tv_now.tv_sec);
    strftime(tmp, 64, "%y%m%d-%T", tm_info);
    snprintf(time, 128, "%s.%06d", tmp, (int)tv_now.tv_usec);
}

#if defined(FEATURE_SUPPORT_RDKLOG)

#define ENABLE_DBG_LOG "/nvram/ccspExtDbg"

rdk_LogLevel getRdkLogLevel(log_level lvl)
{
    switch(lvl) {
        case LOG_LEVEL_DEBUG:
            return RDK_LOG_DEBUG;
        case LOG_LEVEL_INFO:
            return RDK_LOG_INFO;
        case LOG_LEVEL_WARN:
            return RDK_LOG_WARN;
        case LOG_LEVEL_ERROR:
            return RDK_LOG_ERROR;
        default:
            return RDK_LOG_DEBUG;
    }
}

void LOG(log_level lvl, const char* module, const char* fmt, ... )
{
    va_list args;
    char buf[1024];
    char timebuf[128];
    int offset = 0;
    FILE *dbg_log_fp = NULL;

    if(access(ENABLE_DBG_LOG, F_OK) == 0) {
        get_formatted_time(timebuf);
        offset = snprintf(buf, sizeof(buf), "%s:[%s] ", timebuf, module);
    } else {
        offset = snprintf(buf, sizeof(buf), "[%s] ", module);
    }

    va_start(args, fmt);
    vsnprintf(buf + offset, sizeof(buf) - offset, fmt, args);
    va_end(args);

    if(access(ENABLE_DBG_LOG, F_OK) == 0) {
        dbg_log_fp = fopen(DBG_LOG_PATH, "a");
        if(!dbg_log_fp) {
            return ;
        }
        fprintf(dbg_log_fp, "%s", buf);
        fclose(dbg_log_fp);
    } else {
        RDK_LOG(getRdkLogLevel(lvl), "LOG.RDK.CCSPEXTENDER", "%s", buf);
    }
}

#else

void LOG(log_level lvl, const char* module, const char* fmt, ... )
{
    va_list args;
    char buf[1024];
    char timebuf[128];
    int offset = 0;
    FILE *log_fp = NULL;
    FILE *dbglvl_fp = NULL;
    int logLevel = LOG_LEVEL_INFO;
    int ret;

    dbglvl_fp = fopen(DBG_LOG_LEVEL, "r");
    if(dbglvl_fp != NULL) {
        ret = fscanf(dbglvl_fp, "%d", &logLevel);
        fclose(dbglvl_fp);
    }

    if(lvl < logLevel)
        return ;

    get_formatted_time(timebuf);
    offset = snprintf(buf, sizeof(buf), "%s:[%s] ", timebuf, module);

    va_start(args, fmt);
    vsnprintf(buf + offset, sizeof(buf) - offset, fmt, args);
    va_end(args);

    log_fp = fopen(DBG_LOG_PATH, "a");
    if(!log_fp) {
        return ;
    }

    fprintf(log_fp, "%s", buf);
    fclose(log_fp);

}

#endif
