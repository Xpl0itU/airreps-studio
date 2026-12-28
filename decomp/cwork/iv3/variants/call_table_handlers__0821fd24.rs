//! S865 stock function at 0x0821fd24 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_0821fd24.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, the table walk in safe code; the indirect
//! call keeps its own scoped block).
//!
//! Understanding: partial (mechanics, from the shipped
//! port) — logs through the trace callee, then reads a
//! mode byte at the state block + 60: when its bits 1-2
//! are set it stores 4 there and returns the log result;
//! otherwise it stores 2 at the block base and walks
//! ten handler words from block + 0x14, calling each
//! nonzero word as a function with (3, 0, 0, 0) and
//! keeping the last result.

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// State block base.
const STATE_BLOCK: u32 = 0x14234754;
/// The mode byte is at block + 60.
const MODE_OFF_60: u32 = 60;
/// The handler table starts at block + 0x14.
const TABLE_OFF_14: u32 = 0x14;
/// Handler words walked.
const HANDLER_COUNT: u32 = 0x0A;

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn call_table_handlers__0821fd24(_a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // The return value tracks the last indirect call's
    // result (the log call's when none runs), as in the C.
    let mut ret = unsafe { ext_08309260(0x08338C88, 0x06082FE4, 0, ctx) };
    let m = (read_u8(STATE_BLOCK + MODE_OFF_60) as u32) & 0x06;
    write_u8(STATE_BLOCK, 2);
    if m != 0 {
        write_u8(STATE_BLOCK + MODE_OFF_60, 4);
        return ret;
    }
    let mut p: u32 = STATE_BLOCK + TABLE_OFF_14;
    let mut i: u32 = 0;
    loop {
        if i == HANDLER_COUNT {
            return ret;
        }
        let fword = read_u32(p);
        p = p.wrapping_add(4);
        if fword != 0 {
            // The C's indirect call through the stored
            // word, with its (3, 0, 0, 0) arguments: one
            // scoped block for the transmuted call.
            ret = unsafe {
                let f: extern "C" fn(u32, u32, u32, u32) -> u32 = core::mem::transmute(fword);
                f(3, 0, 0, 0)
            };
        }
        i = i.wrapping_add(1);
    }
}
