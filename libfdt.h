/* Minimal stub libfdt header - NOT a real libfdt.
 * Provided only so example code can compile if referencing this header.
 * Real device tree parsing at runtime requires a proper libfdt implementation.
 */
#ifndef _LIBFDT_STUB_H_
#define _LIBFDT_STUB_H_

#ifdef __cplusplus
extern "C" {
#endif

int fdt_open_into(const void *fdt, void *buf, int bufsize);

#ifdef __cplusplus
}
#endif

#endif
