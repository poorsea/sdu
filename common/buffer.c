#include <string.h>

#include "buffer.h"

static int
buffer_adjust_size(int size)
{
    int res;

    if (size <= BUFFER_MIN_SIZE) {
        size = BUFFER_MIN_SIZE;
    } else if ((size & (size - 1)) != 0) {
        res = BUFFER_MIN_SIZE;
        while (res < size)
            res <<= 1;

        size = res;
    }

    return size;
}

int
buffer_init_size(struct buffer_s *buf, int size)
{
    size = buffer_adjust_size(size);
    buf->ptr = (char *)malloc(size);
    if (buf->ptr == NULL)
        return -1;

    buf->ptr[0] = '\0';
    buf->used = 1;
    buf->size = size;

    return 0;
}

int
buffer_init(struct buffer_s *buf)
{
    return buffer_init_size(buf, BUFFER_MIN_SIZE);
}

// set string len to "len". (NOT including the '\0' character).
void
buffer_trunc(struct buffer_s *buf, int len)
{
    if (buf->used > len) {
        buf->used = len + 1;
        buf->ptr[len] = '\0';
    }
}

void
buffer_reset(struct buffer_s *buf)
{
    // limit don't reuse buffer larger than ... bytes.
    if (buf->size > BUFFER_MAX_REUSE_SIZE) {
        char *ptr = (char *)malloc(BUFFER_MIN_SIZE);
        if (ptr != NULL) {
            free(buf->ptr);
            buf->ptr = ptr;
            buf->size = BUFFER_MIN_SIZE;
        }
    }

    if (buf->size) {
        buf->ptr[0] = '\0';
        buf->used = 1;
    }
}

void
buffer_free(struct buffer_s *buf)
{
    if (buf == NULL)
        return;

    if (buf->ptr != NULL) {
        free(buf->ptr);
    buf->ptr = NULL;
    }

    buf->used = 0;
    buf->size = 0;
}

static int
buffer_prepare_size(struct buffer_s *buf, int size)
{
    char *old_ptr;

    old_ptr = buf->ptr;

    size = buffer_adjust_size(size);
    buf->ptr = (char *)realloc(buf->ptr, size);
    if (buf->ptr) {
        buf->size = size;
        return 0;
    } else {
        buf->ptr = old_ptr;
        return -1;
    }
}

int
buffer_prepare_append(struct buffer_s *buf, int size)
{
    if (buf->ptr == NULL)
        return -1;

    if (buf->used + size > buf->size) {
        return buffer_prepare_size(buf, buf->used + size);
    }

    return 0;
}

int
buffer_append_string_len(struct buffer_s *buf, const char *str, int len)
{
    int ret;

    if (len <= 0 || str == NULL) {
        return -1;
    }

    ret = buffer_prepare_append(buf, len);
    if (ret != 0)
        return -1;

    memcpy(buf->ptr + BUF_LEN(buf), str, len);
    buf->used += len;
    buf->ptr[BUF_LEN(buf)] = '\0';

    return 0;
}

int
buffer_append_string(struct buffer_s *buf, const char *str)
{
    return buffer_append_string_len(buf, str, (int)strlen(str));
}

int
buffer_append_buffer(struct buffer_s *buf, const struct buffer_s *src)
{
    return buffer_append_string_len(buf, src->ptr, BUF_LEN(src));
}

int
buffer_append_char(struct buffer_s *buf, char c)
{
    int n, ret;

    if (buf->used + 1 > buf->size) {
        ret = buffer_prepare_append(buf, 1);
        if (ret != 0)
            return -1;
    }

    n = snprintf(buf->ptr + BUF_LEN(buf), 2, "%c", c);
    if (n <= 0 || n > 1)
        return -1;

    buf->used += n;

    return 0;
}

int
buffer_append_int(struct buffer_s *buf, int32_t val)
{
    int n, ret;

    if (buf->used + CONST_LEN(BUFFER_MAX_INT32_STRING) > buf->size) {
        ret = buffer_prepare_append(buf, CONST_LEN(BUFFER_MAX_INT32_STRING));
        if (ret != 0)
            return -1;
    }

    n = snprintf(buf->ptr + BUF_LEN(buf), CONST_LEN(BUFFER_MAX_INT32_STRING) + 1, "%d", val);
    if (n <= 0 || n > CONST_LEN(BUFFER_MAX_INT32_STRING))
        return -1;

    buf->used += n;

    return 0;
}

int
buffer_append_long_long(struct buffer_s *buf, int64_t val)
{
    int n, ret;

    if (buf->used + CONST_LEN(BUFFER_MAX_INT64_STRING) > buf->size) {
        ret = buffer_prepare_append(buf, CONST_LEN(BUFFER_MAX_INT64_STRING));
        if (ret != 0)
            return -1;
    }

    n = snprintf(buf->ptr + BUF_LEN(buf), CONST_LEN(BUFFER_MAX_INT64_STRING) + 1,
            "%lld", (long long)val);
    if (n <= 0 || n > CONST_LEN(BUFFER_MAX_INT64_STRING))
        return -1;

    buf->used += n;

    return -1;
}

int buffer_append_nprintf(struct buffer_s *buf, int n, const char *format,
                    ...) __ATTRIBUTE_PRINTF_FORMAT(3, 4);
int
buffer_append_nprintf(struct buffer_s *buf, int n, const char *format, ...)
{
    int ret;
    va_list args1;
    int n_done;

    if (buf->used + n > buf->size) {
        ret = buffer_prepare_append(buf, n);
        if (ret != 0)
            return -1;
    }

    va_start(args1, format);
    n_done = vsnprintf(buf->ptr + BUF_LEN(buf), n + 1, format, args1);
    va_end(args1);
    buf->used += n_done < 0 ? 0 : (n_done < n ? n_done : n);

    return 0;
}

int
buffer_copy_string_len(struct buffer_s *buf, const char *str, int len)
{
    buffer_trunc(buf, 0);
    return buffer_append_string_len(buf, str, len);
}

int
buffer_copy_string(struct buffer_s *buf, const char *str)
{
    return buffer_copy_string_len(buf, str, strlen(str));
}

int
buffer_copy_buffer(struct buffer_s *buf, const struct buffer_s *src)
{
    return buffer_copy_string_len(buf, src->ptr, BUF_LEN(src));
}

int
buffer_empty(const struct buffer_s *buf)
{
    return (BUF_LEN(buf) == 0);
}

int
buffer_compare_string(const struct buffer_s *buf, const char *str)
{
    return strcmp(buf->ptr, str);
}

int
buffer_compare_string_len(const struct buffer_s *buf, const char *str, int len)
{
    int ret;

    ret = memcmp(buf->ptr, str, MIN(BUF_LEN(buf), len));

    return (ret != 0) ? ret : (BUF_LEN(buf) - len);
}

int
buffer_compare_buffer(const struct buffer_s *buf_a, const struct buffer_s *buf_b)
{
    return buffer_compare_string_len(buf_a, BUF_STR_LEN(buf_b));
}

int
buffer_caseless_compare_string(const struct buffer_s *buf, const char *str)
{
    return strcasecmp(buf->ptr, str);
}

int
buffer_caseless_compare_string_len(const struct buffer_s *buf, const char *str, int len)
{
    int ret;

    ret = strncasecmp(buf->ptr, str, len);

    return (ret != 0) ? ret : ((int)BUF_LEN(buf) - (int)len);
}

int
buffer_caseless_compare_buffer(const struct buffer_s *buf_a, const struct buffer_s *buf_b)
{
    return buffer_caseless_compare_string_len(buf_a, BUF_STR_LEN(buf_b));
}

int
buffer_is_equal_string(const struct buffer_s *buf, const char *str)
{
    return strcmp(buf->ptr, str) == 0;
}

int
buffer_is_equal_string_len(const struct buffer_s *buf, const char *str, int len)
{
    return (BUF_LEN(buf) == len) && (memcmp(buf->ptr, str, len) == 0);
}

int
buffer_is_equal_buffer(const struct buffer_s *buf_a, const struct buffer_s *buf_b)
{
    return buffer_is_equal_string_len(buf_a, buf_b->ptr, BUF_LEN(buf_b));
}

int
buffer_append_hex(struct buffer_s *buf, uint32_t val, int capital)
{
    int i, ret;
    const char *hex;
    char hex_str[2][16] = {
        "0123456789ABCDEF",
        "0123456789abcdef"
    };

    if (buf->used + CONST_LEN(BUFFER_MAX_UINT32_HEX_STRING) > buf->size) {
        ret = buffer_prepare_append(buf, CONST_LEN(BUFFER_MAX_UINT32_HEX_STRING));
        if (ret != 0)
            return -1;
    }

    hex = capital ? hex_str[0] : hex_str[1];
    for (i = CONST_LEN(BUFFER_MAX_UINT32_HEX_STRING) - 1; i > 0; --i) {
        if ((0xF & (val >> (i * 4))) != 0) {
            break;
        }
    }
    for (;i>0;--i) {
        buf->ptr[BUF_LEN(buf)] = hex[0xF & (val >> (i * 4))];
        ++buf->used;
    }
    buf->ptr[BUF_LEN(buf)] = hex[0xF & val];
    ++buf->used;
    buf->ptr[BUF_LEN(buf)] = '\0';

    return 0;
}

void
buffer_to_upper(struct buffer_s *buf)
{
    int i;

    for (i=0; i<BUF_LEN(buf); ++i) {
        if (buf->ptr[i] >= 'a' && buf->ptr[i] <= 'z') {
            buf->ptr[i] -= 'a' - 'A';
        }
    }

    return;
}

void
buffer_to_lower(struct buffer_s *buf)
{
    int i;

    for (i=0; i<BUF_LEN(buf); ++i) {
        if (buf->ptr[i] >= 'A' && buf->ptr[i] <= 'Z') {
            buf->ptr[i] += 'a' - 'A';
        }
    }

    return;
}

char *
buffer_search_string_len(struct buffer_s *b, const char *needle, int len)
{
    int i;
    if (len == 0)
        return NULL;

    if (needle == NULL)
        return NULL;

    if (b->used < len)
        return NULL;

    for(i = 0; i < b->used - len; i++) {
        if (0 == memcmp(b->ptr + i, needle, len)) {
            return b->ptr + i;
        }
    }

    return NULL;
}

