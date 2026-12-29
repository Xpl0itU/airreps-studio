//! S865 stock function at 0x081cef2c - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081cef2c.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_word, write_frame_word};

extern "C" {
    fn ext_081cedc8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081cee40(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cef2c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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

    write_frame_word(frame_ptr, 1016, a3);
    write_frame_word(frame_ptr, 1020, 0);
    if a0 == 0 {
        let mut r0 = unsafe { ext_081cedc8(a0, a1, a2, a3) };
        write_word(0x14209694, r0);
        if (r0 as i32) < 0 {
            return 1;
        }
        r0 = unsafe { ext_081cee40(r0, a1, 0x14209694, a3) };
        write_word(0x14209690, r0);
    }
    write_word(0x14209698, 0x0830C728);
    0
}
