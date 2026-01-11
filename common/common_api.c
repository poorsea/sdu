#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "buffer.h"
#ifdef LINUX_TEST
#include "sdu_log.h"
#else
#include "log/common.h"
#endif // LINUX_TEST
#include "common_api.h"

ssize_t
api_file_write(int fd, const void *vptr, size_t n)
{
    size_t n_left;
    ssize_t n_written;
    const char *ptr;

    ptr = (char *)vptr;
    n_left = n;
    while (n_left > 0) {
        if ( (n_written = write(fd, ptr, n_left)) <= 0) {
            if (n_written < 0 && errno == EINTR)
                n_written = 0;   // and call write() again.
            else
                return -1;      // error.
        }

        n_left -= n_written;
        ptr += n_written;
    }

    return n;
}

int
api_create_dir(const char *dir)
{
    struct stat info;
    int ret;

    ret = access(dir, F_OK);
    if (ret != 0) {
        ret = mkdir(dir, 0755);
        if (ret != 0) {
            DBG("mkdir %s fail: %s", dir, strerror(errno));
            return -1;
        }
    } else {
        if (stat(dir, &info) == -1) {
            DBG("stat %s fail: %s", dir, strerror(errno));
            return -1;
        }

        if (!S_ISDIR(info.st_mode)) {
            DBG("%s is a file", dir);
            return -1;
        }
    }

    return 0;
}

int
api_create_dir_loop(const char *dir)
{
    struct buffer_s tmp;
    char *sp, *cur;
    int ret;

    if (buffer_init(&tmp) != 0) {
        DBG("OOM");
        return -1;
    }

    if (buffer_copy_string(&tmp, dir) != 0) {
        DBG("OOM");
        return -1;
    }

    cur = tmp.ptr;
    if (*cur == '/') {
        cur++;
    }

    while ((sp = strchr(cur, '/')) != NULL) {
        *sp = '\0';
        ret = api_create_dir(tmp.ptr);
        if (ret != 0) {
            buffer_free(&tmp);
            return -1;
        }

        *sp = '/';
        cur = sp + 1;
    }

    buffer_free(&tmp);

    return 0;
}

char*
shell_cmd(const char* cmd, char*buf, int size)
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
