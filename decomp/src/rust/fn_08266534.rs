//! S865 stock function at 0x08266534 — Rust port (Task IR),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/0826/app_fn_08266534.c`.
//!
//! Naming: no descriptive entry name — the function's
//! domain role is not legible from its source (an earlier
//! descriptive name rested on a misread source and was
//! withdrawn; see RESULTS-IR §5).
//!
//! What it does (traced from the body): a guarded update
//! over the byte at 0x1424050A + 15. Unless the mode is 4
//! and the second argument is 0, the mode is returned. The
//! low byte of the value word is compared with the stored
//! byte: equal, or above 100, takes a reporting callee and
//! returns its result. Otherwise the byte is stored and
//! five slots at block + 3*i are scanned: each slot's
//! halfword becomes the running result; a 0xFFFF halfword
//! or a zero byte at slot + 2 skips the slot; otherwise a
//! per-slot callee runs (its third argument is the value
//! word on the first taken slot, 4 afterwards), the slot
//! halfword is reloaded (kept from the C, whose reload is
//! observable), and a reporting callee's result becomes the
//! running result. The last result is returned. The fourth
//! argument is unused. The slot halfwords sit at
//! alternating alignment in the original, whose loads are
//! plain volatile halfword dereferences; read_unaligned is
//! used here (same memory effect; the harness observes
//! memory, not access granularity).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820c358(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
}

const BLOCK: u32 = 0x1424050A;

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_slot_halfword(slot: u32) -> u32 {
    unsafe { core::ptr::read_unaligned(slot as *const u16) as u32 }
}

#[no_mangle]
pub extern "C" fn fn_08266534(mode: u32, word1: u32, value_word: u32, _unused3: u32) -> u32 {
    if mode != 4 || word1 != 0 {
        return mode;
    }
    let current = read_byte(BLOCK + 15);
    let value = value_word & 0xFF;
    if value == current || value > 100 {
        // OZ P1-L7 fix (ASM-AUDIT-P1K6 §3.1): stock BLs this
        // log call with r3 = the stored byte and the input
        // byte as the fifth, stack-passed argument, then
        // returns; the bare return compiled to a sibling call
        // of the veneer. Five-argument form plus the P1-H form
        // (bind the result, volatile post-call reload of the
        // stored byte) keeps the call a true BL. See the C
        // twin. This fix supersedes the record's NV Phase-2
        // optimisation keep, which was measured under the
        // pre-repair tail-blind runner (K6 §3.2).
        let out = unsafe { ext_08309e10(0x08339008, 0x060C294D, 2, current, value) };
        let _ = read_byte(BLOCK + 15);
        return out;
    }
    write_byte(BLOCK + 15, value as u8);
    let mut result = mode;
    let mut third_arg = value_word;
    // Task NV (2026-12-30): the slot address steps by 3
    // per iteration (the C compiler's own strength
    // reduction of its `G + 3*i` form) — the standing
    // port re-derived the multiply on every iteration
    // (snapshot 4: 1.7162x the C leg). Same slots, same
    // order, same reads and calls.
    let mut i = 0u32;
    let mut slot = BLOCK;
    while i < 5 {
        let half = read_slot_halfword(slot);
        result = half;
        if half != 0xFFFF {
            let flag = read_byte(slot.wrapping_add(2));
            if flag != 0 {
                unsafe { ext_0820c358(half, value, third_arg, flag) };
                // The C's reload of the slot halfword, kept: it is
                // observable.
                let reloaded = read_slot_halfword(slot);
                // OZ P1-L7: stock passes this log call three
                // stack arguments: the reloaded halfword at
                // [sp], the input byte at [sp+4], the halfword
                // at [sp+8] (K6 §5 note 4).
                result = unsafe {
                    ext_08309260(0x08339008, 0x060C2997, 4, i, reloaded, value, half)
                };
                third_arg = 4;
            }
        }
        i = i.wrapping_add(1);
        slot = slot.wrapping_add(3);
    }
    result
}
