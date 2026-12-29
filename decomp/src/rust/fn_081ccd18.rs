//! S865 stock function at 0x081ccd18 — Rust port (Task
//! NV-C) of the gen_band sim render in
//! `src/app/081c/app_fn_081ccd18.c`, transliterated
//! statement by statement to the Task IX idiom
//! standard v2: the 2048-byte frame is a MaybeUninit
//! buffer whose first 1024 bytes are zeroed by the
//! chain-honest volatile loop, register and flag
//! locals are plain locals, volatile access goes
//! through the shared JD helpers. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-NVC /
//! adjudication-nvc.json).
//!
//! Understanding: partial — the render compares the
//! first argument against 0x15 (unsigned): above, it
//! returns 0xFFFFFFFE; at or below with a null second
//! argument it returns 0xFFFFFFFF; otherwise it loads
//! a word from the table at 0x0830C368 indexed by the
//! first argument, stores the low bit of the byte at
//! that entry + 7 as a byte through the second
//! argument and returns 0. The entry keeps its fn_
//! name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte_wide};

#[no_mangle]
pub extern "C" fn fn_081ccd18(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let mut r0 = a0;
    let r1 = a1;
    let mut r3 = a3;
    let mut res: u32;
    let mut f_n: i32;
    let mut f_z: i32;
    let f_c: i32;
    let mut f_v: i32;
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
    // L081ccd18: subtract 0x15 with the render's flag
    // computation.
    let d: i64 = (r0 as i64) - (0x00000015u32 as i64);
    res = d as u32;
    f_c = (d >= 0) as i32;
    f_v = ((((r0 ^ 0x00000015u32) & (r0 ^ res)) >> 31) & 1) as i32;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (f_n, f_v);
    if f_c != 0 && f_z == 0 {
        // L081ccd30
        r0 = !0x00000001u32;
        return r0;
    }
    // L081ccd1c
    if r1 == 0 {
        // L081ccd36
        r0 = 0xFFFFFFFF;
        return r0;
    }
    // L081ccd1e
    r3 = 0x0830C368;
    r3 = read_word(r3.wrapping_add(r0 << 2));
    r3 = read_byte(r3.wrapping_add(7));
    r3 &= 0x00000001;
    write_byte_wide(r1, r3);
    r0 = 0;
    res = r0;
    f_n = (res >> 31) as i32;
    f_z = (res == 0) as i32;
    let _ = (res, f_n, f_z);
    r0
}
