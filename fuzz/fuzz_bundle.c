/* libFuzzer harness for the reader: the input is a whole bundle file. */
#include <stdint.h>

#include "bundle.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct member m;
    size_t off;

    if (bundle_open(data, size, &off) < 0)
        return 0;
    while (bundle_next(data, size, &off, &m) == 1)
        ;
    return 0;
}
