#ifndef BUNDLEX_BUNDLE_H
#define BUNDLEX_BUNDLE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define MAX_NAME 256
#define MAX_MEMBER (64L * 1024 * 1024)

struct member {
    char name[MAX_NAME];
    const uint8_t *data;
    size_t size;
};

/* Reads the whole file into memory. Returns NULL on failure. */
uint8_t *bundle_read(const char *path, size_t *size);
/* Checks the header. Returns the member count, or -1. */
int bundle_open(const uint8_t *data, size_t size, size_t *off);
/* Reads the next member. Returns 1, 0 at the end, -1 if the bundle is damaged. */
int bundle_next(const uint8_t *data, size_t size, size_t *off, struct member *m);
/* Writes a bundle holding the named files. Returns 0 on success. */
int bundle_pack(const char *path, char **files, int nfiles);

#endif
