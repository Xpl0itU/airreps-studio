//! S865 stock function at 0x081ce640 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081ce640.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{write_frame_word, read_frame_halfword, read_frame_word};

extern "C" {
    fn ext_081e63e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ce640(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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
    write_frame_word(frame_ptr, 1016, 0);
    write_frame_word(frame_ptr, 1020, 0);
    write_frame_word(frame_ptr, 1008, 0x00000004);
    write_frame_word(frame_ptr, 1012, 0);
    let ret = unsafe { ext_081e63e0(0x2045, fp.wrapping_add(1008 + 4), fp.wrapping_add(1008), 0x00000004) };
    if ret != 0 {
        let _ = unsafe { ext_08309260(0x08339318, 0x06002884, 0, 0x00000004) };
        let _ = read_frame_word(frame_ptr, 1016);
        return 0;
    }
    read_frame_halfword(frame_ptr, 1013) & 0x000001FF
}
