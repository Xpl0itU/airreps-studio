//! S865 stock function at 0x0823ee18 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0823/app_fn_0823ee18.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081e2f3c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e479c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308e80(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a0c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823ee18(_a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 16-byte stack buffer; its word reads at
    // +4/+8/+12 are plain in the C and plain here, the
    // zeroing is volatile in both.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 4]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and raw accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(16) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let base = bp as u32;
        ext_0830a0c0(1, base.wrapping_add(4), a2, 0);
        let mut last: u32;
        loop {
            let b = core::ptr::read_volatile((0x14239FCCu32 + 1) as *const u8) as u32;
            let v1 = ext_081e2f3c(b, 0x16, 0, 0);
            last = ext_0830a0c0(1, base.wrapping_add(8), 0, 0);
            if last != 0 {
                break;
            }
            let w4 = core::ptr::read(bp.add(4) as *const u32);
            let w8 = core::ptr::read(bp.add(8) as *const u32);
            last = ext_08308e80(w4, w8, base.wrapping_add(12), 0);
            if last != 0 {
                break;
            }
            if v1 == 0 {
                break;
            }
        }
        let w12 = core::ptr::read(bp.add(12) as *const u32);
        ext_081e479c(0x0609FAD9, w12, last, 0)
    }
}
