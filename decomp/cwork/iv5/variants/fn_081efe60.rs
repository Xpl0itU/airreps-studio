//! S865 stock function at 0x081efe60 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081efe60.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a 20-byte local table is copied from the fixed table
//! at 0x0830A524, a globals cell is defaulted when zero, a
//! registration callee runs, two halfword constants are
//! stamped, and two chained callees run over the local
//! table), but what the table or the registration
//! represent is not established, so the entry keeps its
//! fn_ name. No argument is used.

#![no_std]

extern "C" {
    fn ext_081efe20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4500(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fa474(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed source table.
const TAB: u32 = 0x0830A524;
/// Globals cells beside the registration record.
const CELL_DEFAULTED: u32 = 0x14230E48;
const CELL_DEFAULT_VALUE: u32 = 0x14230E2E;
const CELL_REG_ARG: u32 = 0x14230E4C;
const CELL_STAMP_WIDE: u32 = 0x14230E50;
const CELL_STAMP_NARROW: u32 = 0x14230E2C;

/// Volatile word read at a raw address (fixed tables
/// and globals cells are raw memory).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Plain word store into the local table at `index`
/// (the table is this function's own storage, filled
/// before its address escapes to the callees).
#[inline(always)]
fn table_write(tab_ptr: *mut u32, index: usize, value: u32) {
    unsafe { core::ptr::write(tab_ptr.add(index), value) }
}

#[no_mangle]
pub extern "C" fn fn_081efe60(_unused0: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The local table is filled word by word below
    // before its address escapes; it starts uninitialised
    // (a zero-initialised array would lower to the
    // __aeabi_memclr4 libcall, which the chain refuses).
    let mut table = core::mem::MaybeUninit::<[u32; 5]>::uninit();
    let tab_ptr = table.as_mut_ptr() as *mut u32;
    for i in 0..5 {
        table_write(tab_ptr, i, read_u32(TAB.wrapping_add(4 * i as u32)));
    }
    if read_u32(CELL_DEFAULTED) == 0 {
        write_u32(CELL_DEFAULTED, CELL_DEFAULT_VALUE);
    }
    unsafe { ext_081f4500(CELL_REG_ARG, 0x081F0F91, 0, CELL_DEFAULTED) };
    write_u16(CELL_STAMP_WIDE, 0xC8);
    write_u16(CELL_STAMP_NARROW, 0x15E);
    let base = tab_ptr as u32;
    let chained = unsafe { ext_081fa474(7, base, 0x15E, CELL_STAMP_NARROW) };
    unsafe { ext_081efe20(chained, base, 0x15E, CELL_STAMP_NARROW) }
}
