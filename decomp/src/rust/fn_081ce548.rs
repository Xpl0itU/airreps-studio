//! S865 stock function at 0x081ce548 - Rust port (Task NV-D)
//! of the C source of record in `decomp/src/app/081c/app_fn_081ce548.c`
//! (gen_band sim render). Idiom standard v2: 2048-byte
//! frame as MaybeUninit with the chain-honest volatile
//! zeroing loop, register/flag locals as plain locals,
//! shared volatile helpers, arm shift helpers for the
//! C's sh_* helpers (carry cell never read in this
//! record, the shared-helper precedent).

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word, write_frame_word};

extern "C" {
    fn ext_081ce4a0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081ce50c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082623a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309b20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ce548(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {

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
    let mut r0 = unsafe { ext_082623a8(a0, a1, a2, a3) };
    r0 = unsafe { ext_081ce4a0(r0, a1, a2, a3) };
    r0 = unsafe { ext_081ce50c(r0, a1, a2, a3) };
    let _ = r0;
    let w = read_word(0xA00D0000 + 20);
    write_word(0xA00D0000 + 20, (w & !0x0000000Fu32) | (0x00000007 & 0x0000000F));
    let w = read_word(0xA00D0000 + 52);
    write_word(0xA00D0000 + 52, (w & !0x00003FFFu32) | (0x1FCA & 0x00003FFF));
    let w = read_word(0xA2060000);
    write_word(0xA2060000, w | 0x00000001);
    let w = read_word(0xA2060000 + 16);
    write_word(0xA2060000 + 16, (w & !0x000001FFu32) | (0x00000001 & 0x000001FF));
    let w = read_word(0xA2060000 + 12);
    write_word(0xA2060000 + 12, (w & !0xFF000000u32) | ((1u32 << 24) & 0xFF000000));
    let w = read_word(0xA2060000 + 12);
    write_word(0xA2060000 + 12, (w & !0x00FF0000u32) | ((0x5Au32 << 16) & 0x00FF0000));
    let w = read_word(0xA2060000 + 12);
    write_word(0xA2060000 + 12, (w & !0x0000FF00u32) | ((6u32 << 8) & 0x0000FF00));
    let w = read_word(0xA2060000 + 16);
    write_word(0xA2060000 + 16, (w & !0x00FF0000u32) | ((0xAu32 << 16) & 0x00FF0000));
    let lo = read_word(0xA2060000 + 32);
    let hi = read_word(0xA2060000 + 32);
    let merged = ((lo & 0xFFFF) | 0x00000002);
    write_word(0xA2060000 + 32, (hi & !0x0000FFFFu32) | (merged & 0x0000FFFF));
    // OZ P1-L4 fix (ASM-AUDIT-P1K3 §2, mirror of the C
    // twin): stock exits by a tail call to the log
    // veneer 0x08309B20 with r0 = 0xFF, r1 = 0x64,
    // r2 = merged (stock's r2 at the tail) and r3 =
    // the restored entry a3; the port plain-returned
    // 0xFF and the veneer never executed.
    unsafe { ext_08309b20(0x000000FF, 0x00000064, merged, a3) }
}
