#ifndef __COMMON_API_H__
#define __COMMON_API_H__

#include <sys/types.h>

ssize_t api_file_write(int fd, const void *vptr, size_t n);
int api_create_dir(const char *dir);
int api_create_dir_loop(const char *dir);
char* shell_cmd(const char* cmd, char*buf, int size);

#endif // __COMMON_API_H__
