//! S865 stock function at 0x0823d220 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0823/app_fn_0823d220.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081d44d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823d220(_a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 8-byte buffer, 4-aligned here ([u32; 2]);
    // the callee fills its second word, read back with
    // the C's plain load.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let base = bp as u32;
        ext_081d44d4(base.wrapping_add(4), base.wrapping_add(3), a2, 0);
        let v = core::ptr::read(bp.add(4) as *const u32);
        core::ptr::write_volatile(0x1420768D as *mut u8, v as u8);
        ext_08309260(0x08339318, 0x0609D9DC, 1, v & 0xFF)
    }
}
