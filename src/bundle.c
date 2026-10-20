#include "bundle.h"

#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static unsigned u16le(const uint8_t *p)
{
    return (unsigned)p[0] | (unsigned)p[1] << 8;
}

static unsigned long u32le(const uint8_t *p)
{
    return (unsigned long)p[0] | (unsigned long)p[1] << 8
         | (unsigned long)p[2] << 16 | (unsigned long)p[3] << 24;
}

uint8_t *bundle_read(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    uint8_t *buf;
    long len;

    if (f == NULL)
        return NULL;
    if (fseek(f, 0, SEEK_END) != 0 || (len = ftell(f)) < 0 || len > MAX_MEMBER
        || fseek(f, 0, SEEK_SET) != 0 || (buf = malloc(len > 0 ? (size_t)len : 1)) == NULL) {
        fclose(f);
        return NULL;
    }
    *size = fread(buf, 1, (size_t)len, f);
    fclose(f);
    return buf;
}

int bundle_open(const uint8_t *data, size_t size, size_t *off)
{
    if (size < 8 || memcmp(data, "BNDL", 4) != 0 || u16le(data + 4) != 1)
        return -1;
    *off = 8;
    return (int)u16le(data + 6);
}

int bundle_next(const uint8_t *data, size_t size, size_t *off, struct member *m)
{
    size_t namelen, datalen;

    if (*off == size)
        return 0;
    if (size - *off < 6)
        return -1;
    namelen = u16le(data + *off);
    datalen = u32le(data + *off + 2);
    *off += 6;
    if (namelen == 0 || namelen >= MAX_NAME || namelen > size - *off)
        return -1;
    memcpy(m->name, data + *off, namelen);
    m->name[namelen] = '\0';
    *off += namelen;
    if (datalen > size - *off)
        return -1;
    m->data = data + *off;
    m->size = datalen;
    *off += datalen;
    return 1;
}

int bundle_pack(const char *path, char **files, int nfiles)
{
    FILE *out = fopen(path, "wb");
    uint8_t hdr[8] = {'B', 'N', 'D', 'L', 1, 0, 0, 0};

    if (out == NULL)
        return -1;
    hdr[6] = (uint8_t)(nfiles & 0xff);
    hdr[7] = (uint8_t)((nfiles >> 8) & 0xff);
    fwrite(hdr, 1, sizeof hdr, out);
    for (int i = 0; i < nfiles; i++) {
        size_t size, namelen = strlen(files[i]);
        uint8_t *data = bundle_read(files[i], &size), rec[6];

        if (data == NULL || namelen == 0 || namelen >= MAX_NAME) {
            free(data);
            fclose(out);
            return -1;
        }
        rec[0] = (uint8_t)(namelen & 0xff);
        rec[1] = (uint8_t)((namelen >> 8) & 0xff);
        for (int b = 0; b < 4; b++)
            rec[2 + b] = (uint8_t)((size >> (8 * b)) & 0xff);
        fwrite(rec, 1, sizeof rec, out);
        fwrite(files[i], 1, namelen, out);
        fwrite(data, 1, size, out);
        free(data);
    }
    fclose(out);
    return 0;
}
