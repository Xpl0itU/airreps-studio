//! S865 stock function at 0x081ed7f0 — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081ed7f0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).
//!
//! Name evidence: the body copies five words from the
//! constant table at 0x0830A508 into the frame record at
//! frame + 988 and passes that record to two callees.
//! No argument is used.

#![no_std]

extern "C" {
    fn ext_081f4500(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4838(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fa474(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn copy_table_to_record__081ed7f0(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 988
    // is passed to two callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let src: u32 = 0x0830A508;
        let dst = frame_addr.wrapping_add(976).wrapping_add(0x0C);
        for k in 0..4u32 {
            let w = core::ptr::read_volatile(src.wrapping_add(k * 4) as *const u32);
            core::ptr::write_volatile(dst.wrapping_add(k * 4) as *mut u32, w);
        }
        let w4 = core::ptr::read_volatile(src.wrapping_add(16) as *const u32);
        core::ptr::write_volatile(dst.wrapping_add(16) as *mut u32, w4);
        let v = ext_081fd440(0, 0x9210, 0x081F4941, w4);
        if v != 0 {
            return ext_08309e10(0x083393DC, 0x06021C4C, 0x01, v);
        }
        core::ptr::write_volatile(bp.add(980) as *mut u32, 0);
        let t = ext_081fa474(0x06, dst, 0x081F4941, w4);
        ext_081f4838(t, dst, 0x081F4941, w4);
        let saved = core::ptr::read_volatile(bp.add(980) as *const u32);
        ext_081f4500(0x14230E28, 0x081ED595, saved, saved)
    }
}
