//! S865 stock function at 0x082d057c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d057c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (when the byte reached through the first
//! argument's +16 pointer, at +4, equals 5: a callee
//! runs, the bit named by the struct's index byte at
//! +4 is cleared in the byte at 0x14242404 + 8, the
//! struct's first 0x28 bytes are cleared through the
//! clear callee, and the index byte is set to 0xFF),
//! but the record's role is not established, so the
//! entry keeps its fn_ name. The shift helper is the
//! C's own sh_lsl, with its carry cell.

#![no_std]

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d1650(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The C's carry cell for sh_lsl (its static _shc).
static mut SHC: i32 = 0;
/// Bitset cell whose byte at +8 loses the cleared bit.
const BITSET: u32 = 0x14242404;

/// The C's sh_lsl helper verbatim: variable-count
/// left shift recording the shifted-out bit in SHC.
#[inline(always)]
fn sh_lsl(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    // The carry cell is written on every path, exactly
    // as in the C; it is private to this module.
    unsafe {
        if n == 0 {
            SHC = -1;
            return v;
        }
        if n < 32 {
            SHC = ((v >> (32 - n)) & 1) as i32;
            return v << n;
        }
        if n == 32 {
            SHC = (v & 1) as i32;
            return 0;
        }
        SHC = 0;
        0
    }
}

#[no_mangle]
pub extern "C" fn fn_082d057c(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses over the
    // caller-supplied struct and the bitset cell: the
    // unsafe boundary (raw addresses of unprovable
    // extent).
    unsafe {
        let obj = a0 as *mut u8;
        let inner = core::ptr::read_volatile(obj.add(16) as *const u32);
        let kind = core::ptr::read_volatile((inner as *const u8).add(4));
        if kind != 5 {
            return 0;
        }
        let index = core::ptr::read_volatile(obj.add(4)) as u32;
        let field8 = core::ptr::read_volatile(obj.add(8) as *const u32);
        ext_082d1650(field8, a1, a2, kind as u32);
        let mask = sh_lsl(1, index) as u8;
        let cell = (BITSET as *mut u8).add(8);
        let cleared = core::ptr::read_volatile(cell) & !mask;
        core::ptr::write_volatile(cell, cleared);
        ext_082665c0(a0, 0, 0x28, cleared as u32);
        core::ptr::write_volatile(obj.add(4), 0xFF);
        1
    }
}
