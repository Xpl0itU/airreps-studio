//! S865 stock function at 0x0825e0ec — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_0825e0ec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08256ac0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static working
// buffer: fields at frame + 984/+992/+996 are read and
// written around the calls. Mirrored as a static cell
// (IR2 pattern).
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_0825e0ec(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary, in the C's exact order.
    unsafe {
        let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let slot = frame_addr.wrapping_add(984).wrapping_add(8);
        ext_082665c0(slot, 0, 0x10, a3);
        core::ptr::write_volatile(bp.add(984) as *mut u32, a1);
        ext_08309260(0x08339008, 0x060B97FA, 2, a0);
        let code = a0.wrapping_sub(1);
        if code > 3 {
            ext_08309260(0x08339008, 0x060B984B, 0, code);
            return 0;
        }
        core::ptr::write_volatile(bp.add(992) as *mut u32, a0.wrapping_add(0x34));
        if a1 != 0 {
            let h = core::ptr::read_volatile(bp.add(996) as *const u16) | 4;
            core::ptr::write_volatile(bp.add(996) as *mut u16, h);
        }
        let v = ext_08256ac0(slot, 0, 2, code);
        // The C's guarded clz (32 when v is zero);
        // leading_zeros states the same values.
        let clz = if v != 0 { v.leading_zeros() } else { 32 };
        clz >> 5
    }
}
