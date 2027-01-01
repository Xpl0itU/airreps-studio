//! S865 stock function at 0x08249c34 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ2
//! readability rewrite in `src/app/0824/app_fn_08249c34.c`.
//!
//! What it does (traced from the body): a state-byte
//! transition over the fixed byte at 0x1423AE0E. It reads
//! the current byte from the caller's pointer and reports
//! it; if the stored byte equals it, the report result is
//! returned. Otherwise each of the stored byte and the
//! current byte, when at most 3, indexes the handler table
//! at 0x1423AE10: a nonzero entry's function pointer (at
//! entry + 4) is called indirectly (first slot 0 for the
//! stored byte's stage, 1 for the current byte's), and the
//! pointer value is tracked as the register the C rewrite
//! tracks explicitly (tracked here). A final callee
//! receives the re-read stored byte, the current byte, the
//! stored byte, and the tracked value; the stored byte is
//! overwritten with the current byte and 0xF2EA is
//! returned. Only the first argument is used.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte_wide as write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825380c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
}

const STATE_BYTE: u32 = 0x1423AE0E;
const HANDLER_TABLE: u32 = 0x1423AE10;

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
// One handler-table stage: reads the entry for `index`,
// and on a nonzero entry calls its function pointer with
// `stage` in the first slot. Returns the tracked pointer
// value (the entry, or the function pointer when called),
// as the C rewrite tracks it. The transmute is the C's
// indirect call through the table: the pointer is a stock
// callee address by the table's construction.
#[inline(always)]
fn run_stage(index: u32, stage: u32, stored: u32) -> u32 {
    let entry = read_word(HANDLER_TABLE + (index << 2));
    if entry == 0 {
        return entry;
    }
    let func = read_word(entry.wrapping_add(4));
    let f: extern "C" fn(u32, u32, u32, u32) -> u32 =
        unsafe { core::mem::transmute(func) };
    f(stage, 0x060A4902, stored, func);
    func
}

#[no_mangle]
pub extern "C" fn fn_08249c34(current_ptr: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let current = read_byte(current_ptr);
    // OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.5 note): stock
    // passes the stored byte as the entry log call's
    // fifth, stack-passed argument (read before the
    // call).
    let stored0 = read_byte(STATE_BYTE);
    let report = unsafe { ext_08309260(0x08339008, 0x060A4902, 2, current, stored0) };
    let stored = read_byte(STATE_BYTE);
    if stored == current {
        return report;
    }
    // The tracked register value the two table stages
    // leave behind, as the C rewrite tracks it.
    let mut tracked = current;
    if stored <= 3 {
        tracked = run_stage(stored, 0, stored);
    }
    if current <= 3 {
        tracked = run_stage(current, 1, stored);
    }
    let reread = read_byte(STATE_BYTE);
    unsafe { ext_0825380c(reread, current, stored, tracked) };
    write_byte(STATE_BYTE, current);
    // OZ P1-L6 fix (ASM-AUDIT-P1K5 §2.5): stock's
    // change-path exit tail-calls the registration
    // routine 0x81e640c with r0 = 0xF2EA, r1 = the
    // state-byte pointer, r2 = 1, r3 = the tracked
    // table value; the port returned 0xF2EA and never
    // registered.
    unsafe { ext_081e640c(0xF2EA, STATE_BYTE, 1, tracked) }
}
