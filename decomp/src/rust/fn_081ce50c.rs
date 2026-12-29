//! S865 stock function at 0x081ce50c - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081ce50c.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word, write_frame_word, write_frame_byte, read_frame_byte};

extern "C" {
    fn ext_081cf610(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a2b0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ce50c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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

    write_frame_word(frame_ptr, 1008, a0);
    write_frame_word(frame_ptr, 1012, a1);
    write_frame_word(frame_ptr, 1016, a2);
    write_frame_word(frame_ptr, 1020, 0);
    write_frame_byte(frame_ptr, 1015, 0x1F);
    let _ = unsafe { ext_081cf610(0x00000009, fp.wrapping_add(1008 + 7), 0x00000001, 0x0000001F) };
    let r3 = read_frame_byte(frame_ptr, 1015);
    let w = read_word(0xA00D0000 + 28);
    let r1 = (w & !0x00001F00u32) | ((r3 << 8) & 0x00001F00u32);
    write_word(0xA00D0000 + 28, r1);
    unsafe { ext_0830a2b0(0xA2110CC0, 0, 0, r3) }
}
