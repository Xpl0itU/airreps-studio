/*
 * fn_0834615c -- S865 stock function at 0x0834615c, 58 bytes.
 *
 * Task LX (2026-12-28) corrected restatement. The gen_band
 * render, the Task IJ2 readability rewrite and the Task IR4
 * Rust port all transcribed the chain's 2048-byte frame model
 * literally: the copy source was read from _frame + 1024 and
 * the descriptor was built at _frame + 880. On a real stack
 * those offsets are the function's own frame, not the
 * caller's argument area. The stock disassembly (see the
 * fv sim header) shows the actual ABI:
 *   - the source pointer is the stack-passed fifth argument,
 *     loaded from [entry_sp] (`ldr r4, [sp, #0x90]` after
 *     push {r4-r7,lr} / sub sp, #0x7c);
 *   - the words are staged in a local buffer;
 *   - a 7-word descriptor is built in the outgoing stack
 *     area: word 0 = the address of descriptor word 2
 *     (sp_at_call + 8), word 6 = the staged-data pointer,
 *     word 7 = the byte count, word 8 = 0 -- equivalently a
 *     struct whose base the consumer (0x083460a8) loads
 *     from [sp_at_call] and in which it reads the data
 *     pointer at +0x10, the byte count at +0x14 and the
 *     zero field at +0x18, writing +8/+0xc itself.
 * This restatement uses the real AAPCS shape: the source
 * arrives as a fifth parameter and the descriptor base
 * leaves as the consumer's fifth (stack-passed) parameter,
 * pointing at a local descriptor with the same field
 * layout. Descriptor words 0..3, uninitialised stack in
 * stock and only ever written (never read) by the
 * consumer, are zeroed here.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083460a8(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834615c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                     uint32_t src_word)
{
    if (a3 > 0x14u) return a0;
    uint32_t staged[0x14];
    const uint32_t *src = (const uint32_t *)(uintptr_t)src_word;
    for (uint32_t i = 0; i < a3; i++)
        *(volatile uint32_t *)(staged + i)
            = *(const volatile uint32_t *)(src + i);
    uint32_t desc[7];
    for (int i = 0; i < 7; i++) desc[i] = 0u;
    desc[4] = (uint32_t)(uintptr_t)staged;
    desc[5] = a3 << 2;
    desc[6] = 0u;
    return ext_083460a8(a0, a1, 0x11u, a2, (uint32_t)(uintptr_t)desc);
}
