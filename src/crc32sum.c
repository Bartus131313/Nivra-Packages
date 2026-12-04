#include "os.h"
int main(int argc, char **argv) {
    if (argc > 2) { print("usage: crc32sum [FILE|-]\n"); return 2; }
    int fd = argc == 1 || !strcmp(argv[1], "-") ? 0 : open(argv[1], OS_READ);
    if (fd < 0) return cli_error("crc32sum", argv[1], fd);
    uint32_t crc = UINT32_MAX;
    unsigned char data[512]; int n;
    while ((n = read(fd, data, sizeof(data))) > 0) {
        for (int i = 0; i < n; ++i) {
            crc ^= data[i];
            for (unsigned bit = 0; bit < 8; ++bit)
                crc = (crc >> 1) ^ (0xedb88320u & (0u - (crc & 1u)));
        }
    }
    if (fd) close(fd);
    if (n < 0) return cli_error("crc32sum", NULL, n);
    crc ^= UINT32_MAX;
    const char hex[] = "0123456789abcdef";
    char out[9];
    for (unsigned i = 0; i < 8; ++i) out[i] = hex[(crc >> (28-4*i)) & 15];
    out[8] = '\n';
    return write_all(1, out, sizeof(out)) < 0;
}
