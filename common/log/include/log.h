/****************************************************************************************
* 版权所有 (C)2015, 深圳市道通科技股份有限公司
* 文件名称  : log.h
* 内容摘要  : 统一日志打印信息
* 作    者  : liao_zhili
* 创建日期  : 2015/08/04
****************************************************************************************/

#ifndef __LOG_H__
#define __LOG_H__


#include <stdio.h>
#include <string.h>
#include <errno.h>


// 颜色定义
#define NONE        "\033[m"
#define RED         "\033[0;32;31m"
#define LIGHT_RED   "\033[1;31m"
#define GREEN       "\033[0;32;32m"
#define LIGHT_GREEN "\033[1;32m"
#define BLUE        "\033[1;34m"
#define DARY_GRAY  "\033[1;30m"
#define CYAN        "\033[0;36m"
#define LIGHT_CYAN  "\033[1;36m"
#define PURPLE      "\033[0;35m"
#define BROWN       "\033[0;33m"
#define YELLOW      "\033[1;33m"
#define LIGHT_GRAY  "\033[0;37m"
#define WHITE       "\033[1;37m"

extern int log_level;

enum {
    LOG_NONE = 0,
    LOG_ERROR,
    LOG_WARNING,
    LOG_INFO,
    LOG_DEBUG,
    LOG_SHOW,
    LOG_TEST,
};

//移除文件路径
#define LOG_REMOVE_PATH(pFile) \
    do \
    { \
        char *pChar = pFile; \
        while(*pChar) \
        { \
            if(*(pChar++) == '/') \
            { \
                pFile = pChar; \
            } \
        } \
    }while(0)

#ifndef __ANDROID_LOGCAT__
#define LOG_PRINT(fmt, args...) printf(fmt, ##args)

//普通信息日志
#define LOG_INFO(fmt, args...) \
    do \
    { \
        if (log_level > LOG_WARNING) {\
            LOG_PRINT("info(%s|%d): " fmt, \
                __FILE__, __LINE__, ##args); \
        }\
    }while(0)

//警告信息日志
#define LOG_WARN(fmt, args...) \
    do \
    { \
        if (log_level > LOG_ERROR) {\
            LOG_PRINT("warn(%s|%d): " fmt, \
                      __FILE__, __LINE__, ##args); \
        }\
    } while(0)

//错误信息日志
#define LOG_ERROR(fmt, args...) \
    do \
    { \
        if (log_level > LOG_NONE) {\
            LOG_PRINT("error(%s|%d): " fmt, \
                      __FILE__, __LINE__, ##args); \
        }\
    }while(0)

//打印系统调用错误原因
#define LOG_PERROR(pStr) \
    do \
    { \
        if (log_level > LOG_NONE) {\
            LOG_PRINT("error(%s|%d) %s: %s \n", \
                      __FILE__, __LINE__, pStr, strerror(errno)); \
        }\
    }while(0)


#define LOG_DEBUG(fmt, args...) \
    do \
    { \
        if (log_level > LOG_INFO) {\
            LOG_PRINT("debug(%s|%d): " fmt, \
                __FILE__, __LINE__, ##args); \
        }\
    }while(0)

//断言信息日志
#define LOG_ASSERT(expr) \
    do \
    { \
        while(!(expr)) \
            LOG_PRINT("(%s|%d): %s assert error!\n", \
                      __FILE__, __LINE__, #expr); \
    }while(0)

#define LOG_SHOW(fmt, args...) \
    do \
    { \
        if (log_level > LOG_DEBUG) \
            LOG_PRINT(fmt, ##args); \
    }while(0)


#ifdef __TEST__
#define LOG_TEST(fmt, args...) \
    do \
    { \
        LOG_PRINT("(%s|%d): " fmt, \
                  __FILE__, __LINE__, ##args); \
    }while(0)
#else
#define LOG_TEST(fmt, args...)
#endif

#else
#include <android_log.h>

#define LOG_PRINT(fmt, args...) \
    do \
    { \
            __android_log_print(ANDROID_LOG_INFO, "transmit", "info(%s|%d): " fmt, \
                __FILE__, __LINE__, ##args); \
    }while(0)

//普通信息日志
#define LOG_INFO(fmt, args...) \
    do \
    { \
        if (log_level > LOG_WARNING) {\
            __android_log_print(ANDROID_LOG_INFO, "transmit", "info(%s|%d): " fmt, \
                __FILE__, __LINE__, ##args); \
        }\
    }while(0)

//警告信息日志
#define LOG_WARN(fmt, args...) \
    do \
    { \
        if (log_level > LOG_ERROR) {\
            __android_log_print(ANDROID_LOG_WARN, "transmit", "warn(%s|%d): " fmt, \
                      __FILE__, __LINE__, ##args); \
        }\
    } while(0)

//错误信息日志
#define LOG_ERROR(fmt, args...) \
    do \
    { \
        if (log_level > LOG_NONE) {\
            __android_log_print(ANDROID_LOG_ERROR, "transmit", "error(%s|%d): " fmt, \
                      __FILE__, __LINE__, ##args); \
        }\
    }while(0)

//打印系统调用错误原因
#define LOG_PERROR(pStr) \
    do \
    { \
        if (log_level > LOG_NONE) {\
            __android_log_print(ANDROID_LOG_ERROR, "transmit", "error(%s|%d) %s: %s \n", \
                      __FILE__, __LINE__, pStr, strerror(errno)); \
        }\
    }while(0)


#define LOG_DEBUG(fmt, args...) \
    do \
    { \
        if (log_level > LOG_INFO) {\
            __android_log_print(ANDROID_LOG_DEBUG, "transmit", "debug(%s|%d): " fmt, \
                __FILE__, __LINE__, ##args); \
        }\
    }while(0)

//断言信息日志
#define LOG_ASSERT(expr) \
    do \
    { \
        while(!(expr)) \
            __android_log_print(ANDROID_LOG_FATAL, "transmit","(%s|%d): %s assert error!\n", \
                      __FILE__, __LINE__, #expr); \
    }while(0)

#define LOG_SHOW(fmt, args...) \
    do \
    { \
        if (log_level > LOG_DEBUG) \
            __android_log_print(ANDROID_LOG_VERBOSE, "transmit", fmt, ##args); \
    }while(0)


#ifdef __TEST__
#define LOG_TEST(fmt, args...) \
    do \
    { \
        __android_log_print(ANDROID_LOG_INFO, "transmit", "(%s|%d): " fmt, \
                  __FILE__, __LINE__, ##args); \
    }while(0)
#else
#define LOG_TEST(fmt, args...)
#endif
#endif


#endif

