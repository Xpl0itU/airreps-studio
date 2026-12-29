//! S865 stock function at 0x081ccd6c — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ccd6c.c`, transliterated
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
//! returns 0xFFFFFFFE; at or below, it loads a word
//! from the table at 0x0830C368 indexed by the first
//! argument, shifts the second argument right by the
//! byte at that entry + 5, returns 0xFFFFFFFF when
//! the shifted value exceeds 0x3F, else stores the
//! shifted value at the entry + 48 and returns 0.
//! The entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_word};

/// The render's sh_lsr helper, with its carry cell:
/// count masked to 8 bits; 0 yields the value with
/// carry -1, 1..31 shifts, 32 yields 0, above yields
/// 0 with carry 0.
#[inline(always)]
fn sh_lsr(v: u32, n: u32, shc: &mut i32) -> u32 {
    let n = n & 0xFF;
    if n == 0 {
        *shc = -1;
        return v;
    }
    if n < 32 {
        *shc = ((v >> (n - 1)) & 1) as i32;
        return v >> n;
    }
    if n == 32 {
        *shc = ((v >> 31) & 1) as i32;
        return 0;
    }
    *shc = 0;
    0
}

#[no_mangle]
pub extern "C" fn fn_081ccd6c(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let mut r1 = a1;
    let mut r2: u32;
    let mut r3 = a3;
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
    // L081ccd6c: subtract 0x15 with the render's flag
    // computation.
    let d: i64 = (r0 as i64) - (0x00000015u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r0 ^ 0x00000015u32) & (r0 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (f_n, f_v);
    if f_c != 0 && f_z == 0 {
        // L081ccd84
        r0 = !0x00000001u32;
        return r0;
    }
    // L081ccd70
    r3 = 0x0830C368;
    r3 = read_word(r3.wrapping_add(r0 << 2));
    r2 = read_byte(r3.wrapping_add(5));
    r1 = sh_lsr(r1, r2, &mut shc);
    res = r1;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    if shc >= 0 {
        f_c = shc;
    }
    // Subtract 0x3F with the render's flag computation.
    let d: i64 = (r1 as i64) - (0x0000003Fu32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r1 ^ 0x0000003Fu32) & (r1 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z, f_v);
    if f_c != 0 && f_z == 0 {
        // L081ccd8a
        r0 = 0xFFFFFFFF;
        return r0;
    }
    // L081ccd7e
    write_word(r3.wrapping_add(48), r1);
    r0 = 0;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0
}
