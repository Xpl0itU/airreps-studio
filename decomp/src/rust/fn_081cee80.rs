//! S865 stock function at 0x081cee80 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081cee80.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081cee50(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081cee80(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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

    let w = read_word(0x142094D0);
    // OZ P1-G fix (ASM-AUDIT-P1F record 2, item (a)):
    // stock tail-branches to 0x081CEE50 with r0 = a0,
    // r1 = the word at 0x142094D0 and r3 = 0x142094D0
    // itself (stock loads r3 from its pool word before
    // the branch; the entry a3 does not survive).
    // SAFETY: FFI call to the chain-bound tail target.
    unsafe { ext_081cee50(a0, w, a2, 0x142094D0) }
}
