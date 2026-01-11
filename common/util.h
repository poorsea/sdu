#ifndef __UTIL_H_INC__
#define __UTIL_H_INC__

#include <stdint.h>
#include <stdio.h>

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#define OS_WINDOWS
#elif defined(__CYGWIN__) || defined(__CYGWIN32__)
#define OS_CYGWIN
#elif defined(__ANDROID__)
#define OS_ANDROID
#elif defined(linux) || defined(__linux) || defined(__linux__)
#define OS_LINUX
#elif defined(macintosh) || defined(__APPLE__) || defined(__APPLE_CC__)
#define OS_MACOSX
#elif defined(__FreeBSD__)
#define OS_FREEBSD
#elif defined(__NetBSD__)
#define OS_NETBSD
#elif defined(__OpenBSD__)
#define OS_OPENBSD
#else
// TODO: Add other platforms.
#endif

#if 0
#ifdef OS_WINDOWS
#define EISCONN WSAEISCONN
#define EINPROGRESS WSAEINPROGRESS
#define EWOULDBLOCK WSAEWOULDBLOCK
#define EALREADY WSAEALREADY
#define ETIMEDOUT WSAETIMEDOUT
#define ECONNREFUSED WSAECONNREFUSED
#define ECONNRESET WSAECONNRESET
#define ERESTART WSATRY_AGAIN
#define ENOTCONN WSAENOTCONN
#endif /* OS_WINDOWS */
#endif

#ifndef __ATTRIBUTE_PRINTF_FORMAT
#ifdef OS_WINDOWS
#define __ATTRIBUTE_PRINTF_FORMAT(fmt, arg)
#else
#define __ATTRIBUTE_PRINTF_FORMAT(fmt, arg) __attribute__ ((__format__ (__printf__, fmt, arg)))
#endif /* OS_WINDOWS */
#endif /* __ATTRIBUTE_PRINTF_FORMAT */

#define safe_free(a)                        \
    do {                                    \
        if (a != NULL) {                    \
            free(a);                        \
            a = NULL;                       \
        }                                   \
    } while (0)

#ifndef MIN
#define MIN(a, b)                           ((a) > (b) ? (b) : (a))
#endif /* MIN */

#ifndef MAX
#define MAX(a, b)                           ((a) > (b) ? (a) : (b))
#endif /* MAX */

#ifndef UNUSED
#define UNUSED(x)                           ((void)(x))
#endif /* UNUSED */
#define NOP()                               UNUSED(0)

#define ARRAY_SIZE(x)                       (sizeof(x)/sizeof((x)[0]))
#define SIZE_ALIGN(x)                       (((x)+sizeof(void*)-1)&~(sizeof(void*)-1))

#if !defined(likely)
#ifdef __GNUC__
#if __GNUC__ < 3
#define __builtin_expect(x,y)               (x)
#define likely(x)                           (x)
#define unlikely(x)                         (x)
#elif __GNUC__ < 4
/* gcc 3.x does the best job at this */
#define likely(x)                           (__builtin_expect((x) != 0, 1))
#define unlikely(x)                         (__builtin_expect((x) != 0, 0))
#else
/* GCC 4.x is stupid, it performs the comparison then compares it to 1,
 * so we cheat in a dirty way to prevent it from doing this. This will
 * only work with ints and booleans though.
 */
#define likely(x)                           (x)
#define unlikely(x)                         (__builtin_expect((x), 0))
#endif
#endif /* __GNUC__ */
#else
#define likely(x)                           (x)
#define unlikely(x)                         (x)
#endif /* !defined(likely) */

#define SET_FLAG(V,F)                       ((V) = (V) | (F))
#define UNSET_FLAG(V,F)                     ((V) = (V) & ~(F))
#define CHECK_FLAG(V,F)                     ((V) & (F))
#define CLEAR_FLAG(F)                       ((F) = 0)

#define BV(x)                               (1 << (x))

#endif

