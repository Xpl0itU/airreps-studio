/* NY phase2 shard A shim: cwork/mj/csrc copies of src/app sources
 * include "../../include/sh_helpers.h", which resolves to
 * src/include/ only from the original location. This shim at
 * cwork/include/ forwards to the real header, byte-identical
 * content, so the csrc compile sees the same header text. */
#include "../../src/include/sh_helpers.h"
