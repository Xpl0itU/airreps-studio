//! S865 stock function at 0x082f7d78 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/082f/app_fn_082f7d78.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_082357e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235958(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082f7d78(a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame; the buffer at frame + 1004
    // is passed to three callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and the volatile zeroing: the unsafe
    // boundary, mirroring the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let buf = (bp as u32).wrapping_add(1004);
        ext_082665c0(buf, 0, 9, ctx);
        ext_08309de0(buf, a0, 8, ctx);
        let t = ext_082357e8(0xE1E5, buf, 9, ctx);
        if t != 0 {
            return ext_08235958(0, 0x060984FA, 1, t);
        }
        t
    }
}
