/* Common bounded input for the independently distributed text tools. */
#ifndef PACKAGE_STREAM_H
#define PACKAGE_STREAM_H
#include "os.h"
struct reader { int fd; unsigned pos, end; unsigned char bytes[512]; };
static inline int input_open(struct reader *r, const char *path) {
    r->fd = !path || !strcmp(path, "-") ? 0 : open(path, OS_READ);
    return r->fd < 0 ? r->fd : 0;
}
static inline void input_close(struct reader *r) { if (r->fd > 0) close(r->fd); }
/* 1=byte, 0=EOF, negative=error. */
static inline int input_byte(struct reader *r, unsigned char *out) {
    if (r->pos == r->end) {
        int n = read(r->fd, r->bytes, sizeof(r->bytes));
        if (n <= 0) return n;
        r->end = (unsigned)n;
        r->pos = 0;
    }
    *out = r->bytes[r->pos++];
    return 1;
}
/* 1=line, 0=EOF, negative=error. Distinguishes unterminated final line. */
static inline int input_line(struct reader *r, char *line, unsigned capacity,
                             unsigned *length, bool *newline) {
    *length = 0; *newline = false;
    unsigned char c;
    int n;
    while ((n = input_byte(r, &c)) > 0) {
        if (c == '\n') { *newline = true; return 1; }
        if (*length == capacity) return -OS_ENOSPC;
        line[(*length)++] = (char)c;
    }
    return n < 0 ? n : *length != 0;
}
static inline int output_line(const char *line, unsigned length, bool newline) {
    int n = write_all(1, line, length);
    if (n < 0) return n;
    return newline ? write_all(1, "\n", 1) : 0;
}
#endif
