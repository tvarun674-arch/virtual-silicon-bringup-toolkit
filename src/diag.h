#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
int memory_test(uint32_t *mem, unsigned n, int fault);
#ifdef __cplusplus
}
#endif
