//! S865 stock function at 0x081ce8a0 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081ce8a0.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word, arm_lsr, write_frame_word};

#[no_mangle]
pub extern "C" fn fn_081ce8a0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

    let mut frame = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let fp = frame_ptr as u32;

    write_frame_word(frame_ptr, 1016, 0);
    write_frame_word(frame_ptr, 1020, 0);
    if a0 > 0x00000017 {
        return !0x00000001u32;
    }
    let idx = arm_lsr(a0, 5);
    let base = read_word(0x14206D50);
    let bit = 1u32 << (a0 & 0x0000001F);
    let off = if a1 == 0 { idx.wrapping_add(0x14) } else { idx.wrapping_add(0x10) };
    write_word(base.wrapping_add(off << 2), bit);
    0
}
