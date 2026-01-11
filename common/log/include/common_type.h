#ifndef _COMMON_TYPE_H_
#define _COMMON_TYPE_H_

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* Begin of #ifdef __cplusplus */

typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int int16_t;
typedef unsigned short int uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;

#ifndef uint64_t
//typedef unsigned long int uint64_t;
#endif 

typedef unsigned long long ulong64_t;

typedef void*   MEMPOOL_HANDLE;

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* End of #ifdef __cplusplus */

#endif