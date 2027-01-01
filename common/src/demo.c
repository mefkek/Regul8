#include <regul8/demo.h>

#include <stdio.h>

int greet(User_t *usr, uint32_t count, char *dst, uint32_t dst_size) {
    int len = snprintf(dst, dst_size, "Hello %s", usr->name);
    if (len <= 0 || len > dst_size) { return -1; }

    for (uint32_t i = 0; i < count; ++i) {
        int l = snprintf(dst + len, dst_size - len, "\tnyan\n");
        if (l <= 0) { return -1; }
        len += l;
        if (len > dst_size) { return -1; }
    }

    return len;
}