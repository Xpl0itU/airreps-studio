//! S865 stock function at 0x081cef04 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081cef04.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_frame_word};

extern "C" {
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ceea4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cef04(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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

    write_frame_word(frame_ptr, 1008, 0);
    write_frame_word(frame_ptr, 1012, 0);
    write_frame_word(frame_ptr, 1016, 0);
    write_frame_word(frame_ptr, 1020, 0);
    let _ = unsafe { ext_082665c0(a2, 0, 0x00000010, a3) };
    // OZ P1-L4 fix (ASM-AUDIT-P1K3 §2, mirror of the C
    // twin): stock exits by a tail call to 0x081CEEA4
    // with r0 = a0, r1 = a1, r2 = a2 and r3 = the pool
    // word at 0x142094D0 dereferenced (NOT entry a3);
    // the port performed the dereference and plain-
    // returned a0, dropping the call.
    let tail_r3 = read_word(0x142094D0);
    unsafe { ext_081ceea4(a0, a1, a2, tail_r3) }
}
