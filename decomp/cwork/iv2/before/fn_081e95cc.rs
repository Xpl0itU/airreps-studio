//! S865 stock function at 0x081e95cc — Rust port (Task IR2)
//! of the Task IJ readability rewrite in
//! `src/app/081e/app_fn_081e95cc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081e9544(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08294370(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081e95cc(obj: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 24-byte stack array; its stores at +8/+12
    // are plain in the C and plain here, the zeroing is
    // volatile in both.
    let mut abuf = core::mem::MaybeUninit::<[u32; 6]>::uninit();
    let ab = abuf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        if obj == 0 {
            return 0;
        }
        let b16 = core::ptr::read_volatile(obj.wrapping_add(16) as *const u8) as u32;
        if b16 == 0 {
            return 0;
        }
        let b4 = core::ptr::read_volatile(obj.wrapping_add(4) as *const u8) as u32;
        if b4 != 0x20 {
            return 0;
        }
        let p12 = core::ptr::read_volatile(obj.wrapping_add(12) as *const u32);
        if p12 == 0 {
            return 0x03FFFFF1;
        }
        let g: u32 = 0x142304A0;
        let w0 = core::ptr::read_volatile(obj as *const u32);
        ext_08309de0(g, w0, 6, b4);
        core::ptr::write_volatile(g.wrapping_add(16) as *mut u8, 1);
        let h2 = core::ptr::read_volatile(p12.wrapping_add(2) as *const u16);
        core::ptr::write_volatile(g.wrapping_add(8) as *mut u16, h2);
        let h0 = core::ptr::read_volatile(p12 as *const u16) as u32;
        core::ptr::write_volatile(g.wrapping_add(6) as *mut u16, h0 as u16);
        let w0b = core::ptr::read_volatile(obj as *const u32);
        let v2 = ext_08294370(w0b, h0 & 0xFF, 6, 1);
        core::ptr::write_volatile(g.wrapping_add(12) as *mut u32, v2);
        let h8 = core::ptr::read_volatile(g.wrapping_add(8) as *const u16) as u32;
        let mut zp = ab;
        while zp < ab.add(24) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let abufaddr = ab as u32;
        core::ptr::write(ab.add(8) as *mut u32, 0);
        core::ptr::write(ab.add(12) as *mut u32, 0);
        core::ptr::write(ab.add(8) as *mut u16, h8 as u16);
        let w0c = core::ptr::read_volatile(obj as *const u32);
        ext_08309de0(abufaddr.wrapping_add(10), w0c, 6, h8);
        ext_081e9544(0, abufaddr.wrapping_add(4), 6, h8)
    }
}
