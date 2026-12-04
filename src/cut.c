#include "stream.h"
int main(int argc, char **argv) {
    unsigned char delimiter = '\t';
    int field = 0, i = 1;
    const char *path = NULL;
    for (; i < argc; ++i) {
        if (!strcmp(argv[i], "-d") && i+1 < argc && strlen(argv[i+1]) == 1) {
            delimiter = (unsigned char)argv[++i][0];
        } else if (!strcmp(argv[i], "-f") && i+1 < argc) {
            if (!parse_integer(argv[++i], &field) || field <= 0) goto usage;
        } else if (!path && (argv[i][0] != '-' || !strcmp(argv[i], "-"))) {
            path = argv[i];
        } else goto usage;
    }
    if (!field || delimiter == '\n') goto usage;
    struct reader r = {0};
    int n = input_open(&r, path);
    if (n < 0) return cli_error("cut", path, n);
    char *line = malloc(OS_FILE_MAX);
    if (!line) { input_close(&r); return cli_error("cut", NULL, -OS_ENOMEM); }
    unsigned length; bool newline;
    while ((n = input_line(&r, line, OS_FILE_MAX, &length, &newline)) > 0) {
        unsigned start = 0, end = 0, current = 1;
        bool found = false;
        for (unsigned pos = 0; pos <= length; ++pos) {
            if (pos == length || (unsigned char)line[pos] == delimiter) {
                if (current == (unsigned)field) { end = pos; found = true; break; }
                ++current; start = pos+1;
            }
        }
        n = output_line(found ? line+start : line, found ? end-start : 0, newline);
        if (n < 0) break;
    }
    free(line); input_close(&r);
    return n < 0 ? cli_error("cut", NULL, n) : 0;
usage:
    print("usage: cut [-d CHAR] -f FIELD [FILE|-]\n"); return 2;
}
