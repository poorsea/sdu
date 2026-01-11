#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <stdarg.h>
#include <sys/stat.h>

#include <unistd.h>
#include <sys/time.h>

#include "sdu_log.h"

FILE *LogAccess = NULL;

struct sdu_log_cfg LogConf;

static void sdu_log_file_update(FILE *fp);

void
sdu_access(const char *log)
{
    char buf[8192];
    int n;
    FILE *fp = NULL;
    struct timeval now;
    struct tm tm;

    fp = LogAccess ? LogAccess : stdout;
    gettimeofday(&now, NULL);
    n  = strftime(buf, sizeof(buf), "%Y/%m/%d %H:%M:%S", localtime_r(&now.tv_sec, &tm));
#ifndef __APPLE__
    n += snprintf(buf + n, sizeof(buf) - n, ".%06ld|", now.tv_usec);
#else
    n += snprintf(buf + n, sizeof(buf) - n, ".%06d|", now.tv_usec);
#endif
    n += snprintf(buf + n, sizeof(buf) - n, "%s", log);

    fprintf(fp, "%s\n", buf);

    fflush(fp);

    if (LogConf.rollback > 1) {
        sdu_log_file_update(fp);
    }
}

void
sdu_access_log(const char *fmt, ...)
{
    va_list ap;
    char buf[1024];

    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    sdu_access(buf);
}

static void
sdu_log_access_file_reopen()
{
    FILE *f;
    struct buffer_s old_name, new_name;
    int ret;
    char i;
    char buf[32];

    buffer_init(&old_name);
    buffer_init(&new_name);

    LogConf.limit_count = LogConf.limit_bytes / LOGC_LOG_FILE_LINE_MAX_BYTES;
    LogConf.count = 0;
    LogConf.last_stat_size = 0;

    for (i = LogConf.roll_count; i >= 0; i--) {
        memset(buf, 0, sizeof(buf));
        snprintf(buf, sizeof(buf), "%03d.log", i);
        buffer_copy_string_len(&old_name, LogConf.file_name.ptr,
            LogConf.file_name.used - (sizeof("xyz.log")));
        buffer_append_string_len(&old_name, CONST_STR_LEN(buf));
        if (access(old_name.ptr, F_OK) == 0) {
            if (i == (LogConf.rollback - 1)) {
                ret = remove(old_name.ptr);
                printf("old_name %s exist, remove failed", old_name.ptr);
                if (ret != 0)
                    goto exit;

                continue;
            }
        } else {
            LogConf.roll_count--;
            continue;
        }

        memset(buf, 0, sizeof(buf));
        snprintf(buf, sizeof(buf), "%03d.log", i + 1);
        buffer_copy_string_len(&new_name, LogConf.file_name.ptr,
            LogConf.file_name.used - (sizeof("xyz.log")));
        buffer_append_string_len(&new_name, CONST_STR_LEN(buf));
        if (access(new_name.ptr, F_OK) == 0) {
            ret = remove(new_name.ptr);
            printf("new_name %s exist, remove fail\n", new_name.ptr);
            if (ret != 0)
                goto exit;
        }

        ret = rename(old_name.ptr, new_name.ptr);
        if (ret != 0) {
            printf("%s rename %s fail\n", old_name.ptr, new_name.ptr);
            goto exit;
        }
    }

    if (LogConf.roll_count < LogConf.rollback) {
        LogConf.roll_count++;
    }

    f = fopen(LogConf.file_name.ptr, "a");
    if (f != NULL) {
        if (LogAccess)
            fclose(LogAccess);

        LogAccess = f;
    } else {
        if (LogAccess)
            fclose(LogAccess);

        /* try new name. */
        f = fopen(new_name.ptr, "a");
        if (f != NULL) {
            LogAccess = f;
            printf("create debug log file failed\n");
        } else {
            LogAccess = NULL;
        }
    }

exit:

    buffer_free(&old_name);
    buffer_free(&new_name);
}

void
sdu_log_create_file(const char *default_name)
{
    struct timeval now;
    struct tm tm;
    char time[64];

    buffer_copy_string(&LogConf.file_name, SDU_LOG_FILE_PATH);
    mkdir(LogConf.file_name.ptr, 0755);


    // set default name.
    buffer_append_string(&LogConf.file_name, default_name);
    gettimeofday(&now, NULL);
    strftime(time, sizeof(time), "_%m%d-000.log", localtime_r(&now.tv_sec, &tm));
    buffer_append_string(&LogConf.file_name, time);

    if (access(LogConf.file_name.ptr, F_OK) == 0 && LogConf.rollback > 1) {
        LogConf.roll_count = LogConf.rollback;
        sdu_log_access_file_reopen();
    } else {
        LogAccess = fopen(LogConf.file_name.ptr, "a");
    }
}

static void
sdu_log_file_update(FILE *fp)
{
    struct stat st;
    uint32_t tmp;

    LogConf.count++;

    if (LogConf.count >= LogConf.limit_count) {
        LogConf.count = 0;
        if (-1 == stat(LogConf.file_name.ptr, &st)) {
            return;
        }

        if (st.st_size < LogConf.last_stat_size) {
            LogConf.last_stat_size = st.st_size;
            return;
        }

        if (st.st_size >= LogConf.limit_bytes) {
            sdu_log_access_file_reopen();
        } else {
            tmp = (uint32_t)(((double)(LogConf.limit_bytes - st.st_size)
                                / (st.st_size - LogConf.last_stat_size)) * LogConf.limit_count);
            if (tmp > LogConf.limit_bytes / LOGC_LOG_FILE_LINE_MAX_BYTES) {
                LogConf.limit_count = LogConf.limit_bytes / LOGC_LOG_FILE_LINE_MAX_BYTES;
            } else {
                /* 1k */
                if (tmp < LOGC_LOG_FILE_MIN_LIMIT) {
                    sdu_log_access_file_reopen();
                } else {
                    LogConf.limit_count = tmp;
                }
            }

            LogConf.last_stat_size = st.st_size;
        }
    }
}

void
sdu_log_file_cfg_init()
{
    LogConf.limit_bytes = 10 * 1024 * 1024;                    /* 10M. */
    LogConf.limit_count = LogConf.limit_bytes / LOGC_LOG_FILE_LINE_MAX_BYTES;
    LogConf.last_stat_size = 0;
    LogConf.count = 0;
    LogConf.rollback = 10;                                 /* max rollback. */
    LogConf.roll_count = 0;
    buffer_init(&LogConf.file_name);
}

void
sdu_log_release()
{
    if (LogAccess)
        fclose(LogAccess);

    buffer_free(&LogConf.file_name);
}

int
sdu_log_init()
{
    sdu_log_file_cfg_init();
    sdu_log_create_file(SDU_LOG_FILE_DEFAULT_NAME);

    return 0;
}
