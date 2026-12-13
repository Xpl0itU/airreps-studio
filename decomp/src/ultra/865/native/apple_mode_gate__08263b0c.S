/*
 * apple_mode_gate__08263b0c — flash 0x08263B0C in the S865 CM4 image.
 * NATIVE ULTRA FORM (Task R) — this is the function as it exists in
 * our own source system; the verification oracle
 * (decomp/tools/verify_ultra_oracle.py) is the specification it
 * implements (docs/ultra-delta-catalogue.md §3.1).
 *
 * In our system the Apple-mode gate is a policy constant, not a
 * runtime NVKEY check: the popup path must not be lockable by a
 * missing or wiped NVKEY 0xFC04 (a Mover-2 NVDM rebuild omits the
 * key, and stock buds often never had it set to 0x7A). So the
 * getter is simply:
 *
 *     int apple_mode_gate(void) { return 1; }
 *
 * What it replaces: the stock body (src/ultra/865/stock/func_08263b0c.S,
 * byte-verified) reads NVKEY 0xFC04 into the cache byte at
 * 0x142082F0, logs, and — in the S865 build — returns 0 on every
 * path, so the gate never passed at all. In the current segment
 * layout the stock body still occupies the bytes after this stub
 * as unreachable residue; the whole-segment build (plan M3) drops
 * it and reclaims the space. The cache byte is referenced only
 * inside the stock body, so nothing else observes the change.
 * Registers: out: r0 = 1. Clobbers: r0 only.
 * Naming: [confidence: evidence] — upstream ULTRA builder records
 * and the catalogue.
 *
 * Byte proof: this assembles to exactly the patch layer's
 * replacement bytes (01 20 70 47) — verified by
 * decomp/tools/verify_ultra_native.py against the shipped
 * ULTRA image and the oracle's patch table. See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.apple_mode_gate__08263b0c, "ax", %progbits
    .global apple_mode_gate__08263b0c
    .type apple_mode_gate__08263b0c, %function
apple_mode_gate__08263b0c:
    movs r0, #1                 @ Apple mode is always on in our build
    bx lr
    .size apple_mode_gate__08263b0c, .-apple_mode_gate__08263b0c
