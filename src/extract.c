#include "extract.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

int safe_member_name(const char *name)
{
    size_t len = strlen(name);

    if (len == 0 || len >= MAX_NAME)
        return 0;
    if (name[0] == '/')             /* not an absolute path */
        return 0;
    if (strncmp(name, "../", 3) == 0 || strcmp(name, "..") == 0)
        return 0;                   /* does not climb out of the destination */
    if (strchr(name, '\\') != NULL)  /* no Windows separators */
        return 0;
    return 1;
}

/* Creates every directory on the way to path (which names a file). */
static int make_parents(char *path)
{
    for (char *p = strchr(path + 1, '/'); p != NULL; p = strchr(p + 1, '/')) {
        *p = '\0';
        if (mkdir(path, 0775) != 0 && errno != EEXIST) {
            *p = '/';
            return -1;
        }
        *p = '/';
    }
    return 0;
}

int extract_member(const char *dest, const struct member *m)
{
    char path[1024];
    FILE *f;
    int n;

    if (!safe_member_name(m->name)) {
        fprintf(stderr, "refusing member name: %s\n", m->name);
        return -1;
    }
    n = snprintf(path, sizeof path, "%s/%s", dest, m->name);
    if (n < 0 || (size_t)n >= sizeof path)
        return -1;
    if (make_parents(path) != 0 || (f = fopen(path, "wb")) == NULL) {
        fprintf(stderr, "cannot write %s\n", path);
        return -1;
    }
    if (m->size > 0)
        fwrite(m->data, 1, m->size, f);
    fclose(f);
    return 0;
}
