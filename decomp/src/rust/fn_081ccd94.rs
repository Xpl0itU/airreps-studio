//! S865 stock function at 0x081ccd94 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ccd94.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals, the render's shift helper
//! is a local #[inline(always)] function carrying the
//! render's carry cell, volatile access goes through
//! the shared JD helpers. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — the render compares the
//! first argument against 0x15 (unsigned): above, it
//! returns 0xFFFFFFFE; at or below with a null second
//! argument it returns 0xFFFFFFFF; otherwise it loads
//! a word from the table at 0x0830C368 indexed by the
//! first argument, shifts the word at that entry + 40
//! left by the byte at the entry + 5, stores the
//! result through the second argument and returns 0.
//! The entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_word};

/// The render's sh_lsl helper, with its carry cell:
/// count masked to 8 bits; 0 yields the value with
/// carry -1, 1..31 shifts, 32 yields 0, above yields
/// 0 with carry 0.
#[inline(always)]
fn sh_lsl(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        *shc = -1;
        return v;
    }
    if n < 32 {
        *shc = ((v >> (32 - n)) & 1) as i32;
        return v << n;
    }
    if n == 32 {
        *shc = (v & 1) as i32;
        return 0;
    }
    *shc = 0;
    0
}

#[no_mangle]
pub extern "C" fn fn_081ccd94(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut r0 = a0;
    let r1 = a1;
    let mut r2: u32;
    let mut r3: u32 = 0;
    let _a3 = _a3;
    let mut res: u32;
    let mut f_n: i32;
    let mut f_z: i32;
    let mut f_c: i32;
    let mut f_v: i32;
    let mut shc: i32 = 0;
    // The render's 2048-byte frame, first 1024 bytes
    // zeroed by the volatile loop: the unsafe boundary.
    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    // L081ccd94: subtract 0x15 with the render's flag
    // computation.
    let d: i64 = (r0 as i64) - (0x00000015u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r0 ^ 0x00000015u32) & (r0 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (f_n, f_v);
    if f_c != 0 && f_z == 0 {
        // L081ccdac
        r0 = !0x00000001u32;
        return r0;
    }
    // L081ccd98
    if r1 == 0 {
        // L081ccdb2
        r0 = 0xFFFFFFFF;
        return r0;
    }
    // L081ccd9a
    r3 = 0x0830C368;
    r2 = read_word(r3.wrapping_add(r0 << 2));
    r0 = read_byte(r2.wrapping_add(5));
    r3 = read_word(r2.wrapping_add(40));
    r3 = sh_lsl(r3, r0, &mut shc);
    res = r3;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    if shc >= 0 {
        f_c = shc;
    }
    let _ = (res, f_n, f_z, f_c);
    write_word(r1, r3);
    r0 = 0;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0
}
