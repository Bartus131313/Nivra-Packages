#include "stream.h"
#include <os/utf8.h>
int main(int argc, char **argv) {
    if (argc > 2) { print("usage: rev [FILE|-]\n"); return 2; }
    struct reader r = {0};
    int n = input_open(&r, argc == 2 ? argv[1] : NULL);
    if (n < 0) return cli_error("rev", argv[1], n);
    char *line = malloc(OS_FILE_MAX), *out = malloc(OS_FILE_MAX);
    if (!line || !out) {
        free(line); free(out); input_close(&r);
        return cli_error("rev", NULL, -OS_ENOMEM);
    }
    unsigned length; bool newline;
    while ((n = input_line(&r, line, OS_FILE_MAX, &length, &newline)) > 0) {
        unsigned end = length;
        for (unsigned at = 0; at < length;) {
            uint32_t scalar;
            unsigned bytes = utf8_decode(line+at, length-at, &scalar);
            end -= bytes;
            memcpy(out+end, line+at, bytes);
            at += bytes;
        }
        n = output_line(out, length, newline);
        if (n < 0) break;
    }
    free(line); free(out); input_close(&r);
    return n < 0 ? cli_error("rev", NULL, n) : 0;
}
