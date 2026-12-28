//! S865 stock function at 0x081fb3b6 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the readability rewrite in
//! `src/app/081f/app_fn_081fb3b6.c`.
//!
//! What it does (traced from the body): passes a shared
//! frame buffer (frame + 976) to two helpers in turn with
//! the three context arguments in differing positions,
//! then folds their zero/non-zero results into a signed
//! code: with s = (first != 0) << 1, returns -s when the
//! second result is non-zero, else 1 - s.

#![no_std]

extern "C" {
    fn ext_081fb230(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb302(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081fb3b6(ctx0: u32, ctx1: u32, ctx2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; only the shared buffer
    // address at frame + 976 escapes, to both callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and the volatile zeroing: the unsafe
    // boundary (the chain's frame model), mirroring the C.
    let (first, second) = unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let buf = (bp as u32).wrapping_add(976);
        let first = ext_081fb230(buf, ctx0, ctx1, ctx2);
        let second = ext_081fb302(buf, ctx2, ctx1, ctx2);
        (first, second)
    };
    let sign = ((if first != 0 { 1 } else { 0 }) << 1) as u32;
    if second != 0 {
        0u32.wrapping_sub(sign)
    } else {
        1u32.wrapping_sub(sign)
    }
}
