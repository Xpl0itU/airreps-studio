//! S865 stock function at 0x0827b290 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/0827/app_fn_0827b290.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence (the C header's own description): the
//! record at frame + 992 is built in place from the
//! arguments (tag byte 9, a byte, a halfword and a word)
//! and passed to the final callee, whose result is
//! returned.

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827aa78(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_record__0827b290(
    a0: u32,
    byte_arg: u32,
    word_arg: u32,
    halfword_arg: u32,
) -> u32 {
    // The C's 2048-byte frame; the record at frame + 992
    // is passed to the final callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        if a0 == 0 {
            ext_081fc7fc(0, 0x060DAB07 + 0x4A, 0x060DAB07, 0x3BF);
        }
        core::ptr::write_volatile(bp.add(992), 0x09);
        core::ptr::write_volatile(bp.add(993), byte_arg as u8);
        core::ptr::write_volatile(bp.add(994) as *mut u16, halfword_arg as u16);
        core::ptr::write_volatile(bp.add(996) as *mut u32, word_arg);
        let frame_addr = bp as u32;
        ext_0827aa78(a0, frame_addr.wrapping_add(992), 0, 0x09)
    }
}
