//! S865 stock function at 0x0833fa28 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0833/app_fn_0833fa28.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! the FFI call in its own scoped block, control flow
//! in safe code).
//!
//! What it does (traced from the body): stores 1 at
//! offset 20 of the block pointed to by the word at
//! 0x14206DA8; when the gate word at 0x1422F668 is
//! non-zero it is cleared and the tail helper is called
//! (its result returned) — the discarded load of the
//! word at 0x14206DA0 before the tail call is the C's own
//! and is kept. With the gate word zero, returns
//! `passthrough`.

#![no_std]

extern "C" {
    fn ext_0833bce4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0833f950(_: u32, _: u32, _: u32, _: u32, _: f32) -> u32;
}

/// The cell holding the block pointer.
const BLOCK_PTR_CELL: u32 = 0x14206DA8;
/// The gate word's fixed address.
const GATE_CELL: u32 = 0x1422F668;
/// The cell loaded (and discarded) before the tail
/// call, as the C performs it.
const DISCARDED_CELL: u32 = 0x14206DA0;
/// The stored word is at block + 20.
const WORD_OFF_20: u32 = 20;

/// Volatile word read at a raw address (fixed cells,
/// read through the C's volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_0833fa28(passthrough: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let block = read_u32(BLOCK_PTR_CELL);
    write_u32(block.wrapping_add(WORD_OFF_20), 1);
    let gate = read_u32(GATE_CELL);
    // OC fix (NX R3 F15a): both exits tail-call
    // 0x0833BCE4 at 0x0833FA50. On the gate-zero exit the
    // registers are (passthrough, 0, 1, GATE_CELL).
    if gate == 0 {
        return unsafe { ext_0833bce4(passthrough, 0, 1, GATE_CELL) };
    }
    write_u32(GATE_CELL, 0);
    // OC fix (NX R3 F15b): stock loads s0 from the float
    // cell at 0x14206DA0 before the call; the callee
    // multiplies s0. The f32 parameter carries it
    // (hard-float ABI: first FP argument lands in s0).
    let fv = unsafe { core::ptr::read_volatile(DISCARDED_CELL as *const f32) };
    // FFI calls: the unsafe boundary.
    let r = unsafe { ext_0833f950(0x3E8, 1, 1, DISCARDED_CELL, fv) };
    unsafe { ext_0833bce4(r, 1, 1, DISCARDED_CELL) }
}
