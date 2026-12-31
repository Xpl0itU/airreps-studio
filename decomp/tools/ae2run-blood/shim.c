#include <stdint.h>
#include <stdlib.h>
#include <string.h>
/* Return the address of a Blood byte buffer as a raw pointer, so the
   buffer can be handed to libunicorn as hook user_data. */
uint8_t *ptr_id(uint8_t *p) { return p; }
/* The run context lives in C memory: Blood's allocator may relocate
   Vec buffers across allocations, so a raw pointer into a Vec is not
   stable for the duration of an emulation run. calloc zeroes. */
uint8_t *ctx_alloc(uint64_t n) { return (uint8_t *)calloc(1, n); }
void ctx_free(uint8_t *p) { free(p); }
void buf_copy(uint8_t *dst, const uint8_t *src, uint64_t n) { memcpy(dst, src, n); }
