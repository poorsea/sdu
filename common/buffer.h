#ifndef INCLUDE_BUFFER_H
#define INCLUDE_BUFFER_H

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <assert.h>

#include "util.h"
#include "array.h"

#ifdef __cplusplus
extern "C"
{
#endif // __cplusplus

struct buffer_s {
    char *ptr;      /* never NULL */
    int used;       /* always > 0 */
    int size;
};

struct buffer_array_s {
    struct buffer_s *objects;
    int used;
    int size;
};

#define BUFFER_MIN_SIZE                     32
#define BUFFER_MAX_REUSE_SIZE               (4 * 1024)
#define BUFFER_MAX_INT32_STRING             "-2147483648"
#define BUFFER_MAX_INT64_STRING             "-9223372036854775808"
#define BUFFER_MAX_UINT32_HEX_STRING        "FFFFFFFF"

#define BUF_STR(b)                          ((b)->ptr)
#define BUF_LEN(b)                          (((b)->used == 0) ? 0 : (b)->used - 1)
#define BUF_STR_LEN(b)                      BUF_STR(b), BUF_LEN(b)

#define CONST_LEN(x)                        ((int)(sizeof(x) - 1))
#define CONST_STR_LEN(x)                    (x), CONST_LEN(x)

#define BUFFER_APPEND_STRING_CONST(x, y)    buffer_append_string_len(x, y, sizeof(y) - 1)
#define BUFFER_APPEND_SLASH(x)                                                  \
            if ((x)->used > 1 && (x)->ptr[(x)->used - 2] != '/') {              \
                BUFFER_APPEND_STRING_CONST((x), "/");                           \
            }

int buffer_init_size(struct buffer_s *buf, int size);
int buffer_init(struct buffer_s *buf);
void buffer_reset(struct buffer_s *buf);
void buffer_trunc(struct buffer_s *buf, int len);
int buffer_init_size_x(struct buffer_s *buf, int size, const char * file, int line);
int buffer_init_x(struct buffer_s *buf, const char * file, int line);
void buffer_reset_x(struct buffer_s *buf, const char * file, int line);
void buffer_free(struct buffer_s *buf);
int buffer_prepare_append(struct buffer_s *buf, int size);
int buffer_append_string_len(struct buffer_s *buf, const char *str, int len);
int buffer_append_string(struct buffer_s *buf, const char *str);
int buffer_append_buffer(struct buffer_s *buf, const struct buffer_s *src);
int buffer_append_char(struct buffer_s *buf, char c);
int buffer_append_int(struct buffer_s *buf, int32_t val);
int buffer_append_long_long(struct buffer_s *buf, int64_t val);
int buffer_append_hex(struct buffer_s *buf, uint32_t val, int capital);
int buffer_append_nprintf(struct buffer_s *buf, int n, const char *format, ...);
int buffer_copy_string_len(struct buffer_s *buf, const char *str, int len);
int buffer_copy_string(struct buffer_s *buf, const char *str);
int buffer_copy_buffer(struct buffer_s *buf, const struct buffer_s *src);
int buffer_empty(const struct buffer_s *buf);
int buffer_compare_string(const struct buffer_s *buf, const char *str);
int buffer_compare_string_len(const struct buffer_s *buf, const char *str, int len);
int buffer_compare_buffer(const struct buffer_s *buf_a, const struct buffer_s *buf_b);
int buffer_caseless_compare_string(const struct buffer_s *buf, const char *str);
int buffer_caseless_compare_string_len(const struct buffer_s *buf, const char *str, int len);
int buffer_caseless_compare_buffer(const struct buffer_s *buf_a, const struct buffer_s *buf_b);
int buffer_is_equal_string(const struct buffer_s *buf, const char *str);
int buffer_is_equal_string_len(const struct buffer_s *buf, const char *str, int len);
int buffer_is_equal_buffer(const struct buffer_s *buf_a, const struct buffer_s *buf_b);
void buffer_to_upper(struct buffer_s *buf);
void buffer_to_lower(struct buffer_s *buf);
char *buffer_search_string_len(struct buffer_s *b, const char *needle, int len);

#ifdef __cplusplus
}
#endif // __cplusplus.

#endif // INCLUDE_BUFFER_H.

