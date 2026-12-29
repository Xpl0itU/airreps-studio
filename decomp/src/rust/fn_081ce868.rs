//! S865 stock function at 0x081ce868 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081ce868.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_byte_wide, arm_lsr};

#[no_mangle]
pub extern "C" fn fn_081ce868(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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
    if a1 == 0 {
        return 0xFFFFFFFF;
    }
    let idx = arm_lsr(a0, 5);
    let base = read_word(0x14206D50);
    let w = read_word(base.wrapping_add(idx.wrapping_add(0x18) << 2));
    let bit = 1u32 << (a0 & 0x0000001F);
    let res = bit & w;
    write_byte_wide(a1, if res != 0 { 1 } else { 0 });
    0
}
