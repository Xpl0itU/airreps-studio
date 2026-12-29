//! S865 stock function at 0x081ceca8 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081ceca8.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word, arm_lsl, arm_lsr};

#[no_mangle]
pub extern "C" fn fn_081ceca8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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

    let base = 0xE000EDF0u32;
    let w = read_word(base);
    let s = arm_lsl(w, 0x1F);
    if (s >> 31) == 0 {
        let w2 = read_word(base.wrapping_add(12));
        let s2 = arm_lsl(w2, 0x0F);
        if (s2 >> 31) == 0 {
            let mut w3 = read_word(base.wrapping_add(12));
            w3 |= 0x01000000;
            w3 |= 0x00010000;
            write_word(base.wrapping_add(12), w3);
        }
        let w4 = read_word(0xE0001000);
        let v = arm_lsr(w4, 0x1C);
        write_word(0x142094B8, v);
    }
    a0
}
