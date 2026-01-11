#ifndef __LOGC_LOG_H__
#define __LOGC_LOG_H__

#include <stdio.h>
#include <stdint.h>

#include "buffer.h"

#define SDU_LOG_FILE_PATH                 "/data/log/ChannelManager/"
#define SDU_LOG_FILE_DEFAULT_NAME         "access"

#define LOGC_LOG_FILE_LINE_MAX_BYTES        (200)
#define LOGC_LOG_FILE_MIN_LIMIT             (1000)

struct sdu_log_cfg {
    uint32_t limit_count;           /* first limit output times. */
    uint32_t count;                 /* current output times. */
    uint64_t limit_bytes;
    uint64_t last_stat_size;        /* last size. */
    uint8_t rollback;               /* rollback files. */
    uint8_t roll_count;
    struct buffer_s file_name;
};

#define DBG(fmt, ...)                                                           \
    do {                                                                        \
        sdu_access_log("(%s:%d): "fmt,                                        \
            __FUNCTION__, __LINE__, ##__VA_ARGS__);                             \
    } while (0)

#define DBG_warn(fmt, ...)                                                      \
    do {                                                                        \
        sdu_access_log("[WARN](%s:%d): "fmt,                                  \
            __FUNCTION__, __LINE__, ##__VA_ARGS__);                             \
    } while (0)

#define DBG_error(fmt, ...)                                                     \
    do {                                                                        \
        sdu_access_log("[ERROR](%s:%d): "fmt,                                 \
            __FUNCTION__, __LINE__, ##__VA_ARGS__);                             \
    } while (0)

void sdu_access_log(const char *fmt, ...);

void sdu_log_release();
int sdu_log_init();

#endif /* __LOGC_LOG_H__ */

