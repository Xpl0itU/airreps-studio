//! S865 stock function at 0x081ce5cc - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081ce5cc.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

#[no_mangle]
pub extern "C" fn fn_081ce5cc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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

    let w = read_word(0xA2060000 + 24);
    write_word(0xA2060000 + 24, (w & !0x01FF0000u32) | ((a0 << 16) & 0x01FF0000));
    let w = read_word(0xA2060000 + 24);
    write_word(0xA2060000 + 24, w | 0x00000001);
    a0
}
