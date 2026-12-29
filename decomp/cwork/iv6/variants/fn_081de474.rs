//! S865 stock function at 0x081de474 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081de474.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped access
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a register-programming script over the block at
//! 0xA2080000: the cells at +52 and +136 are plain
//! (non-volatile) word accesses in the C and are
//! transcribed as such, interleaved with callee passes
//! whose argument registers are tracked explicitly where
//! the guarded log call overwrites them; the exit checks
//! the volatile word at +116 against 0x600), but what the
//! block configures is not established, so the entry keeps
//! its fn_ name.

#![no_std]

extern "C" {
    fn ext_081de118(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de258(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de27c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Register block base.
const B: u32 = 0xA2080000;
/// Cell offsets (bytes): the plain-access cells at +52
/// and +136, and the volatile exit-check word at +116.
const CELL_OFF_52: u32 = 52;
const CELL_OFF_116: u32 = 116;
const CELL_OFF_136: u32 = 136;

/// Plain (non-volatile) word read of a block cell,
/// matching the C's plain pointer dereference.
#[inline(always)]
fn read_cell(off: u32) -> u32 {
    unsafe { core::ptr::read(B.wrapping_add(off) as *const u32) }
}

/// Plain (non-volatile) word write of a block cell,
/// matching the C's plain pointer dereference.
#[inline(always)]
fn write_cell(off: u32, value: u32) {
    unsafe { core::ptr::write(B.wrapping_add(off) as *mut u32, value) }
}

/// Volatile word read of a block cell (the +116 exit
/// check is volatile in the C).
#[inline(always)]
fn read_cell_volatile(off: u32) -> u32 {
    unsafe { core::ptr::read_volatile(B.wrapping_add(off) as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_081de474(_unused0: u32, _unused1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // FFI calls and the register accesses: the unsafe
    // boundary (fixed addresses). The +52/+136 cells use
    // plain accesses, matching the C's non-volatile
    // pointer dereferences; +116 is volatile, as in the C.
    // FFI calls: each is its own scoped block.
    let mut v = unsafe { ext_081de258(0, 0x101, fwd2, fwd3) };
    v = unsafe { ext_081de258(2, 0x103, fwd2, fwd3) };
    write_cell(CELL_OFF_52, 0x100);
    v = unsafe { ext_081de118(v, 0x103, fwd2, 0x100) };
    write_cell(CELL_OFF_52, 0x101);
    v = unsafe { ext_081de118(v, 0x103, fwd2, 0x101) };
    v = unsafe { ext_081de27c(1, 0x103, fwd2, 0x101) };
    let mut r1v = v | 0x80;
    let mut r2v = fwd2;
    v = unsafe { ext_081de258(1, r1v, r2v, 0x101) };
    let mut w = read_cell(CELL_OFF_52) | 2;
    write_cell(CELL_OFF_52, w);
    v = unsafe { ext_081de118(v, r1v, r2v, w) };
    w = read_cell(CELL_OFF_52) | 6;
    write_cell(CELL_OFF_52, w);
    v = unsafe { ext_081de118(v, r1v, r2v, w) };
    v = unsafe { ext_08308fc0(0x3E8, r1v, r2v, w) };
    w = read_cell(CELL_OFF_52) & !4;
    write_cell(CELL_OFF_52, w);
    v = unsafe { ext_081de118(v, r1v, r2v, w) };
    w = read_cell(CELL_OFF_52) | 2;
    write_cell(CELL_OFF_52, w);
    v = unsafe { ext_081de118(v, r1v, r2v, w) };
    if w & 1 != 0 {
        v = unsafe { ext_08309e10(0x08339318, 0x06011182, 1, read_cell(CELL_OFF_52)) };
        r1v = 0x06011182;
        r2v = 1;
    }
    write_cell(CELL_OFF_136, 0x101);
    v = unsafe { ext_081de118(v, r1v, r2v, 0x101) };
    write_cell(CELL_OFF_136, 0x201);
    v = unsafe { ext_081de118(v, r1v, r2v, 0x201) };
    v = unsafe { ext_08308fc0(0xC8, r1v, r2v, 0x201) };
    let w116 = read_cell_volatile(CELL_OFF_116) & 0x600;
    if w116 == 0x600 {
        return v;
    }
    // FFI call in its own scoped block.
    unsafe { ext_08309e10(0x08339318, 0x060111CD, 1, read_cell_volatile(CELL_OFF_116)) }
}
