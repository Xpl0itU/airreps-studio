//! S865 stock function at 0x0820f2dc — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_0820f2dc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08221fd0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0820f2dc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary. The object pointer is reloaded from *a0
    // before every store, as in the C.
    unsafe {
        if a0 == 0 {
            ext_08267e20(0x0607341Cu32.wrapping_add(0x51), 0x0607341C, 0xE0, a3);
        }
        let p = ext_08221fd0(1, a1, a2, a3);
        core::ptr::write_volatile(a0 as *mut u32, p);
        let mut ret = p;
        if p == 0 {
            ret = ext_08267e20(0x06073471u32.wrapping_add(0x51), 0x06073471, 0xE3, a3);
        }
        let obj = core::ptr::read_volatile(a0 as *const u32);
        core::ptr::write_volatile((obj as *mut u8).add(18), 6);
        let obj = core::ptr::read_volatile(a0 as *const u32);
        core::ptr::write_volatile((obj as *mut u8).add(32) as *mut u32, 0x08210425);
        let obj = core::ptr::read_volatile(a0 as *const u32);
        core::ptr::write_volatile((obj as *mut u8).add(36) as *mut u32, 0x08210379);
        let obj = core::ptr::read_volatile(a0 as *const u32);
        core::ptr::write_volatile((obj as *mut u8).add(40) as *mut u32, 0x0820FC81);
        let obj = core::ptr::read_volatile(a0 as *const u32);
        core::ptr::write_volatile((obj as *mut u8).add(44) as *mut u32, 0x0820FE65);
        let obj = core::ptr::read_volatile(a0 as *const u32);
        core::ptr::write_volatile((obj as *mut u8).add(48) as *mut u32, 0x0820EED1);
        ret
    }
}
