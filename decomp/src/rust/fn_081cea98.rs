//! S865 stock function at 0x081cea98 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081cea98.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, write_word, arm_lsl};

#[no_mangle]
pub extern "C" fn fn_081cea98(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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

    if a0 > 0x00000017 {
        return !0x00000001u32;
    }
    let entry = 0x00000016u32.wrapping_mul(a0).wrapping_add(0x0830C4AF);
    let b19 = read_byte(entry.wrapping_add(19));
    if b19 == 0x000000FF {
        return 0;
    }
    let mask = arm_lsl(1, b19);
    let hw = read_halfword_wide(entry.wrapping_add(17));
    write_word(hw.wrapping_add(0xA20C0004), mask);
    0
}
