//! S865 stock function at 0x081d4440 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/081d/app_fn_081d4440.c`.
//!
//! What it does (traced from the body): a mode dispatch
//! with reporting. A first callee runs on all four
//! arguments and a reporting callee's result becomes the
//! running result. For mode 5 and for modes 3..4 (the
//! fall-through arm), two fixed values gate the rest: the
//! byte at 0x14209B0A must be nonzero and the halfword at
//! 0x14209E70 + 4 nonzero, else the log result is returned.
//! Mode 5 then runs a callee with the halfword; if the
//! first result was nonzero that callee's result is
//! returned, else a final callee's. Modes above 4 (the
//! (mode − 3) > 1 arm) run three callees with (mode − 4) as
//! the tail and finish with the mode-5 callee (first slot
//! 1) when the first result was nonzero, else the third
//! callee's result. Modes 3..4 with both gates open end
//! with the mode-5 callee's result (first slot 0).

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081d341c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d3af4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d3c24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4004(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d40b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dd85c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_gate_byte() -> u8 {
    unsafe { core::ptr::read_volatile(0x14209B0A as *const u8) }
}

#[inline(always)]
fn read_gate_halfword() -> u32 {
    unsafe { core::ptr::read_volatile((0x14209E70 + 4) as *const u16) as u32 }
}

// The two fixed gates both mode arms share: returns the
// gate halfword when both are open, None when either is
// closed.
#[inline(always)]
fn gates_open() -> Option<u32> {
    if read_gate_byte() == 0 {
        return None;
    }
    let half = read_gate_halfword();
    if half == 0 {
        return None;
    }
    Some(half)
}

#[no_mangle]
pub extern "C" fn fn_081d4440(mode: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    let first = unsafe { ext_081d341c(mode, word1, word2, word3) };
    let mut result = unsafe { ext_08309260(0x08339318, 0x06007AE0, 2, mode) };
    if mode == 5 {
        let Some(half) = gates_open() else {
            return result;
        };
        result = unsafe { ext_081d40b0(0, 0x06007AE0, 2, half) };
        if first != 0 {
            return result;
        }
        let t = unsafe { ext_0830a300(0x08339318, 0x06007B29, first, half) };
        // P1-L5A: stock exits by tail call to 0x81dd85c
        // with r0 = t, r1 = 0x06007B29, r2 = first,
        // r3 = half (all dead at the target).
        return unsafe { ext_081dd85c(t, 0x06007B29, first, half) };
    }
    let shifted = mode.wrapping_sub(3);
    if shifted > 1 {
        let tail = shifted.wrapping_sub(1);
        // The high-mode triple: one scoped block for the
        // call group.
        result = unsafe {
            ext_081d4004(mode, 0x06007AE0, 2, tail);
            ext_081d3af4(mode, 0x06007AE0, 2, tail);
            ext_081d3c24(mode, 0x06007AE0, 2, tail)
        };
        if first == 0 {
            return result;
        }
        return unsafe { ext_081d40b0(1, 0x06007AE0, 2, tail) };
    }
    let Some(half) = gates_open() else {
        return result;
    };
    unsafe { ext_081d40b0(0, 0x06007AE0, 2, half) }
}
