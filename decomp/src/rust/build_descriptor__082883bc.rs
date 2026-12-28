//! S865 stock function at 0x082883bc — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0828/app_fn_082883bc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279960(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static, shared across
// calls exactly as in the C.
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn build_descriptor__082883bc(obj: u32, byte_field: u32, word_field: u32, half_field: u32) -> u32 {
    let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        if obj == 0 {
            ext_081fc7fc(0, 0x060E1E7A + 0x58, 0x060E1E7A, 0xAB);
        }
        core::ptr::write_volatile(bp.add(992) as *mut u8, 0x18u8);
        core::ptr::write_volatile(bp.add(993) as *mut u8, byte_field as u8);
        core::ptr::write_volatile(bp.add(994) as *mut u16, half_field as u16);
        core::ptr::write_volatile(bp.add(996) as *mut u32, word_field);
        ext_08279960(obj, (bp as u32).wrapping_add(992), 0, 0x18)
    }
}
