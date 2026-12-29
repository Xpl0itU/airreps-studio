//! S865 stock function at 0x081cebb4 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081cebb4.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_word, write_byte_wide, arm_lsr, write_frame_word};

#[no_mangle]
pub extern "C" fn fn_081cebb4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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
    let off = 0x00000016u32.wrapping_mul(a0);
    let entry = 0x0830C4AFu32.wrapping_add(off);
    let b0 = read_byte(0x0830C4AFu32.wrapping_add(off));
    let b1 = read_byte(entry.wrapping_add(1));
    let target = b0.wrapping_add(0xA2000000).wrapping_add(0x000C0000);
    let w = read_word(target);
    let v = arm_lsr(w, b1) & 0x00000003;
    write_byte_wide(a1, v);
    0
}
