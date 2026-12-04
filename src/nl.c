#include "stream.h"
int main(int argc, char **argv) {
    if (argc > 2) { print("usage: nl [FILE|-]\n"); return 2; }
    struct reader r = {0};
    int n = input_open(&r, argc == 2 ? argv[1] : NULL);
    if (n < 0) return cli_error("nl", argv[1], n);
    char *line = malloc(OS_FILE_MAX);
    if (!line) { input_close(&r); return cli_error("nl", NULL, -OS_ENOMEM); }
    unsigned count = 0, length;
    bool newline;
    while ((n = input_line(&r, line, OS_FILE_MAX, &length, &newline)) > 0) {
        if (count == UINT32_MAX) { n = -OS_ENOSPC; break; }
        ++count;
        char digits[11]; unsigned used = 0, value = count;
        do { digits[used++] = (char)('0' + value % 10); value /= 10; } while (value);
        for (unsigned i = 0; i < used/2; ++i) {
            char c = digits[i]; digits[i] = digits[used-1-i]; digits[used-1-i] = c;
        }
        digits[used++] = '\t';
        n = write_all(1, digits, used);
        if (n >= 0) n = output_line(line, length, newline);
        if (n < 0) break;
    }
    free(line); input_close(&r);
    return n < 0 ? cli_error("nl", NULL, n) : 0;
}
