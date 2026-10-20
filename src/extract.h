#ifndef BUNDLEX_EXTRACT_H
#define BUNDLEX_EXTRACT_H

#include "bundle.h"

/* Whether a member name may be written under a destination directory. */
int safe_member_name(const char *name);
/* Writes one member under dest. Returns 0 on success. */
int extract_member(const char *dest, const struct member *m);

#endif
