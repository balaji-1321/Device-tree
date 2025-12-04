/* Minimal stub - does nothing. Real libfdt must be used for device-tree parsing. */
#include "libfdt.h"
int fdt_open_into(const void *fdt, void *buf, int bufsize) {
    (void)fdt; (void)buf; (void)bufsize;
    return -1; /* not implemented */
}
