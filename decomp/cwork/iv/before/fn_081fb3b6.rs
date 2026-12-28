//! S865 stock function at 0x081fb3b6 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081fb3b6.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081fb230(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb302(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081fb3b6(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; only the shared buffer
    // address at frame + 976 escapes, to both callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and the volatile zeroing: the unsafe
    // boundary, mirroring the C.
    let (u, v) = unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let buf = (bp as u32).wrapping_add(976);
        let u = ext_081fb230(buf, a0, a1, a2);
        let v = ext_081fb302(buf, a2, a1, a2);
        (u, v)
    };
    let s = ((if u != 0 { 1 } else { 0 }) << 1) as u32;
    if v != 0 {
        0u32.wrapping_sub(s)
    } else {
        1u32.wrapping_sub(s)
    }
}
