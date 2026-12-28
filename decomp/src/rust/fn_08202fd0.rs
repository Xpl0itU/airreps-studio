//! S865 stock function at 0x08202fd0 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0820/app_fn_08202fd0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08221a30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08202fd0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 8-byte buffer, 4-aligned here ([u32; 2]);
    // its address is the second callee's argument.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let v1 = ext_08221a30(a0, a1, a2, a3);
        let v2 = ext_083056a8(v1, bp as u32, 6, a3);
        if v2 != 0 {
            return 0;
        }
        ext_08309260(0x08338C50, 0x06062969, v2, a3);
        1
    }
}
