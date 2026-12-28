//! S865 stock function at 0x08240064 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/alloc_struct_install_handlers__08240064.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: full — allocates a 0x50-byte structure
//! through the first callee (a null result is returned
//! as-is), clears it through two further callees, and
//! installs the three handler entry points 0x0823FFF1,
//! 0x0823FF61 and 0x0823FF25 at +68/+72/+76 before
//! returning the structure.

#![no_std]

extern "C" {
    fn ext_0823fea8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308c90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309c20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn alloc_struct_install_handlers__08240064(_a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the volatile handler installs into
    // the fresh structure: the unsafe boundary (caller
    // buffer returned by the allocator callee).
    unsafe {
        let v = ext_08308c90(0x50, a1, a2, a3);
        if v == 0 {
            return v;
        }
        ext_08309c20(v, 0, 0x50, a3);
        ext_0823fea8(v, 0, 0x50, a3);
        core::ptr::write_volatile(v.wrapping_add(68) as *mut u32, 0x0823FFF1);
        core::ptr::write_volatile(v.wrapping_add(72) as *mut u32, 0x0823FF61);
        core::ptr::write_volatile(v.wrapping_add(76) as *mut u32, 0x0823FF25);
        v
    }
}
