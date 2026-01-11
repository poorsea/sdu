#ifndef __COMMON_H__
#define __COMMON_H__

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* End of #ifdef __cplusplus */
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include "vision_log.h"

#define __DEBUG__

#ifdef __DEBUG__
#ifndef __ANDROID_LOGCAT__
//#define DBG(fmt, args...)    printf("[%s-%s()-%d] "fmt, __FILE__, __FUNCTION__, __LINE__, ##args)
//#define DBG(fmt, args...)    VISION_CONTROL_LOG(MODULE_MSG_ROUTE, VISION_LOG_LEVEL_INFO,fmt,##args);
#define DBG(fmt, args...)      LogServiceControlLog(MODULE_MSG_ROUTE, VISION_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, fmt, ##args)

//#define DBG_warn(fmt, args...)  printf("[%s-%s()-%d] "fmt, __FILE__, __FUNCTION__, __LINE__, ##args)
//#define DBG_warn(fmt, args...)  VISION_CONTROL_LOG(MODULE_MSG_ROUTE, VISION_LOG_LEVEL_WARN,fmt,##args);
#define DBG_warn(fmt, args...)  LogServiceControlLog(MODULE_MSG_ROUTE, VISION_LOG_LEVEL_WARN, __FILE__, __FUNCTION__, __LINE__, fmt, ##args)

//#define DBG_error(fmt, args...)  printf("[%s-%s()-%d] "fmt, __FILE__, __FUNCTION__, __LINE__, ##args)
//#define DBG_error(fmt, args...)  VISION_CONTROL_LOG(MODULE_MSG_ROUTE, VISION_LOG_LEVEL_ERROR,fmt,##args);
#define DBG_error(fmt, args...)  LogServiceControlLog(MODULE_MSG_ROUTE, VISION_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, fmt, ##args)

#define DBG_PRINT_TIMES(ret, count, fmt, ...) \
do { \
        static int times = 0; \
        static int last_ret = 0; \
        static int first_time_log = 0; \
        if(first_time_log !=0) \
        { \
            if((count == -1)&&(ret == last_ret)) \
            { \
                break; \
            } \
            if ((last_ret == ret) && (times < count)) { \
                last_ret = ret; \
                times++; \
                break; \
            } \
            last_ret = ret; \
            times = 0; \
        } \
        else \
        { \
            first_time_log = 1; \
            last_ret = ret; \
        } \
        DBG(fmt, ##__VA_ARGS__); \
    } while (0)


#else
#include <android_log.h>
#define DBG(fmt, args...) __android_log_print(ANDROID_LOG_INFO, "transmit", "[%s-%s()-%d] "fmt, __FILE__, __FUNCTION__, __LINE__, ##args)
#endif

#else
#define DBG(fmt, args...)
#endif

#define SAFEFREE(p) { if (NULL != (p)) free(p); (p) = NULL; }

#ifndef MIN
#define MIN(a,b)    ((a)<(b)?(a):(b))
#endif // MIN.
#define ARRAY_NUM(array) (sizeof(array) / sizeof((array)[0]))
#define ALIGN_SIZE (4)
#define DATA_ALIGN(len, size) (((len) + (size -1))&~((size) -1))

static inline void hexdump( const unsigned char *buf, unsigned short len )
{
    char str[80], octet[10];
    int ofs, i, l;

    for (ofs = 0; ofs < len; ofs += 16) {
        sprintf( str, "%03d: ", ofs );

        for (i = 0; i < 16; i++) {
            if ((i + ofs) < len)
                sprintf( octet, "%02x ", buf[ofs + i] );
            else
                strcpy( octet, "   " );

            strcat( str, octet );
        }
        strcat( str, "  " );
        l = strlen( str );

        for (i = 0; (i < 16) && ((i + ofs) < len); i++)
            str[l++] = isprint( buf[ofs + i] ) ? buf[ofs + i] : '.';

        str[l] = '\0';
        printf( "%s\n", str );
    }
}

static inline char* shellcmd(const char* cmd, char*buf, int size)
{
    char tmp[256];
    FILE* fp = NULL;
    int offset = 0;
    int len;
    fp = popen(cmd, "r");
    if (NULL == fp) {
        return NULL;
    }
    while (fgets(tmp, sizeof(tmp), fp) != NULL) {
        len = strlen(tmp);
        if (offset + len < size) {
            strcpy(buf + offset, tmp);
            offset += len;
        } else {
            buf[offset] = 0;
            break;
        }
    }
    if (fp != NULL) {
        pclose(fp);
    }
    return buf;
}

static inline int system2(const char *command)
{
	char buf[1500];
	shellcmd(command, buf, sizeof(buf));
	return 0;
}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif /* End of #ifndef __COMMON_H__ */
