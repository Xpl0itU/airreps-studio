//! S865 stock function at 0x082511b4 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_082511b4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0824079c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08255668(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082511b4(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        if a1 != 0 {
            // The C's 32-byte stack buffer, 4-aligned here
            // by construction ([u32; 8]).
            let mut fbuf = core::mem::MaybeUninit::<[u32; 8]>::uninit();
            let bp = fbuf.as_mut_ptr() as *mut u8;
            let mut zp = bp;
            while zp < bp.add(32) {
                core::ptr::write_volatile(zp, 0);
                zp = zp.add(1);
            }
            let head = core::ptr::read_volatile(a0 as *const u16);
            core::ptr::write(bp.add(20) as *mut u16, head);
            ext_08255668(1, 0x4A, (bp as u32).wrapping_add(14), 2);
        }
        let b0 = core::ptr::read_volatile(a0 as *const u8) as u32;
        ext_08309260(0x08339008, 0x060ABE6D, 4, b0);
        ext_0824079c(0, 4, 1, 0x4A)
    }
}
