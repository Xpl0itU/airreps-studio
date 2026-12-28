//! S865 stock function at 0x081dc5ec — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/081d/app_fn_081dc5ec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (two chained callees produce a value whose
//! arithmetic-shift parity selects one of two table
//! words; the selected word's bits 16..19 are tested
//! against the bit named by the first argument), but
//! the test's meaning is not established, so the
//! entry keeps its fn_ name. The shift helpers are
//! the C's own, with ARM register-count semantics.

#![no_std]

extern "C" {
    fn ext_081dbae0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081dc5d8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The C's asr32 helper: arithmetic shift with the
/// count masked to a byte, saturating at the sign.
#[inline(always)]
fn asr32(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        v
    } else if n < 32 {
        ((v as i32) >> n) as u32
    } else {
        ((v as i32) >> 31) as u32
    }
}

/// The C's lsl32 helper: logical shift with the count
/// masked to a byte, shifting to zero past 31.
#[inline(always)]
fn lsl32(v: u32, n: u32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        v
    } else if n < 32 {
        v << n
    } else {
        0
    }
}

#[no_mangle]
pub extern "C" fn fn_081dc5ec(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses over the table
    // base cell and the selected entry: the unsafe
    // boundary (raw addresses of unprovable extent).
    unsafe {
        let u = ext_081dbae0(a0, a1, a2, a3);
        let v = ext_081dc5d8(u, a1, a2, a3);
        let s = asr32(v, a0);
        let base = core::ptr::read_volatile(0x14206D88 as *const u32) as *const u8;
        let sel = if (s & 1) != 0 {
            core::ptr::read_volatile(base.add(172) as *const u32)
        } else {
            core::ptr::read_volatile(base.add(128) as *const u32)
        };
        let nib = (sel >> 16) & 0xF;
        ext_08309260(0x08338DBC, 0x0600F801, 2, a0);
        let shifted = lsl32(1, a0);
        if (shifted & nib) != 0 {
            1
        } else {
            0
        }
    }
}
