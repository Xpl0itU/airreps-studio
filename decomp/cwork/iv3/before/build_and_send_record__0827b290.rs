//! S865 stock function at 0x0827b290 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/0827/app_fn_0827b290.c`.
//!
//! What it does (traced from the body): builds a record in
//! the chain's frame model at frame + 992 — tag byte 0x09,
//! then the caller's byte, halfword and word fields — and
//! submits it through the final callee (kind 0x09),
//! returning its result. A null `handle` first triggers a
//! diagnostic report call. The record layout and the
//! frame's stack-passed reads follow the C exactly.

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827aa78(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_record__0827b290(
    handle: u32,
    byte_field: u32,
    word_field: u32,
    halfword_field: u32,
) -> u32 {
    // The C's 2048-byte frame; the record at frame + 992
    // is passed to the final callee.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary
    // (the chain's frame model), mirroring the C's mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        if handle == 0 {
            ext_081fc7fc(0, 0x060DAB07 + 0x4A, 0x060DAB07, 0x3BF);
        }
        core::ptr::write_volatile(bp.add(992), 0x09);
        core::ptr::write_volatile(bp.add(993), byte_field as u8);
        core::ptr::write_volatile(bp.add(994) as *mut u16, halfword_field as u16);
        core::ptr::write_volatile(bp.add(996) as *mut u32, word_field);
        let frame_addr = bp as u32;
        ext_0827aa78(handle, frame_addr.wrapping_add(992), 0, 0x09)
    }
}
