//! S865 stock function at 0x08228ea0 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0822/app_fn_08228ea0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_0822644c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082fd5d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08228ea0(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; on the main path the
    // record at frame + 792 is built in place and its
    // address passed to the first callee. The frame is
    // zeroed on every path, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let mode = core::ptr::read_volatile(0x142352CD as *const u8) as u32;
        if mode > 1 {
            if mode == 2 {
                ext_082fd5d0(0, a1, a2, mode.wrapping_sub(1));
            }
        } else {
            let rec = frame_addr.wrapping_add(792).wrapping_add(0x10);
            ext_082665c0(rec, 0, 0xC0, mode);
            let b = core::ptr::read_volatile(0x142352C0 as *const u8) as u32;
            core::ptr::write_volatile(bp.add(892), b as u8);
            ext_08309260(0x08338908, 0x0608EEE0, 1, b);
            core::ptr::write_volatile(bp.add(796) as *mut u32, 0);
            core::ptr::write_volatile(bp.add(800) as *mut u32, 0);
            core::ptr::write_volatile(bp.add(792) as *mut u32, rec);
            ext_0822644c(1, 0, 0, 0x15);
            core::ptr::write_volatile(0x142352C0 as *mut u8, 0);
        }
        core::ptr::write_volatile(0x142352C1 as *mut u8, 0);
        let m2 = core::ptr::read_volatile(0x142352CD as *const u8) as u32;
        ext_08309260(0x08338908, 0x0608EF1F, 1, m2);
        0
    }
}
