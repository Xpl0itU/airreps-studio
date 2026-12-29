//! S865 stock function at 0x081cea18 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081cea18.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_word, arm_lsl, write_frame_word};

extern "C" {
    fn ext_081ce8d0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cea18(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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

    write_frame_word(frame_ptr, 1000, a0);
    write_frame_word(frame_ptr, 1004, a1);
    write_frame_word(frame_ptr, 1008, a2);
    write_frame_word(frame_ptr, 1012, 0);
    write_frame_word(frame_ptr, 1016, 0);
    write_frame_word(frame_ptr, 1020, 0);
    if a0 > 0x00000017 {
        return !0x00000001u32;
    }
    let entry = 0x00000016u32.wrapping_mul(a0).wrapping_add(0x0830C4AF);
    let b8 = read_byte(entry.wrapping_add(8));
    if b8 != 0x000000FF {
        write_frame_word(frame_ptr, 1000, 0);
        let _ = unsafe { ext_081ce8d0(a0, 0, 0, 0) };
        return 0;
    }
    let b6 = read_byte(entry.wrapping_add(6));
    if b6 == 0x000000FF {
        return 0;
    }
    let b5 = read_byte(entry.wrapping_add(5));
    let b4 = read_byte(entry.wrapping_add(4));
    let mask = arm_lsl(1, b6);
    write_word(b5.wrapping_add(0xA20C0008), mask);
    write_word(b4.wrapping_add(0xA20C0008), mask);
    0
}
