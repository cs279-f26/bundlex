#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "extract.h"

static int do_list(const char *archive)
{
    struct member m;
    size_t size, off;
    uint8_t *data = bundle_read(archive, &size);
    int rc, n = 0;

    if (data == NULL || bundle_open(data, size, &off) < 0) {
        fprintf(stderr, "bundlex: %s is not a bundle\n", archive);
        free(data);
        return 1;
    }
    while ((rc = bundle_next(data, size, &off, &m)) == 1) {
        printf("OK %s %zu\n", m.name, m.size);
        n++;
    }
    free(data);
    if (rc < 0) {
        fputs("bundlex: the bundle is damaged\n", stderr);
        return 1;
    }
    if (n == 0)
        puts("OK empty");
    return 0;
}

static int do_extract(const char *archive, const char *dest)
{
    struct member m;
    size_t size, off;
    uint8_t *data = bundle_read(archive, &size);
    int rc, n = 0, bad = 0;

    if (data == NULL || bundle_open(data, size, &off) < 0) {
        fprintf(stderr, "bundlex: %s is not a bundle\n", archive);
        free(data);
        return 1;
    }
    if (mkdir(dest, 0775) != 0 && errno != EEXIST) {
        fprintf(stderr, "bundlex: cannot create %s\n", dest);
        free(data);
        return 1;
    }
    while ((rc = bundle_next(data, size, &off, &m)) == 1) {
        if (extract_member(dest, &m) == 0)
            n++;
        else
            bad++;
    }
    free(data);
    if (rc < 0) {
        fputs("bundlex: the bundle is damaged\n", stderr);
        return 1;
    }
    printf("OK extracted %d members into %s\n", n, dest);
    return bad == 0 ? 0 : 1;
}

int main(int argc, char **argv)
{
    if (argc >= 3 && strcmp(argv[1], "list") == 0 && argc == 3)
        return do_list(argv[2]);
    if (argc == 4 && strcmp(argv[1], "extract") == 0)
        return do_extract(argv[2], argv[3]);
    if (argc >= 4 && strcmp(argv[1], "pack") == 0) {
        if (bundle_pack(argv[2], argv + 3, argc - 3) != 0) {
            fputs("bundlex: cannot write the bundle\n", stderr);
            return 1;
        }
        printf("OK packed %d members into %s\n", argc - 3, argv[2]);
        return 0;
    }
    fputs("usage: bundlex pack <archive> <file>...\n"
          "       bundlex list <archive>\n"
          "       bundlex extract <archive> <destination>\n", stderr);
    return 2;
}
