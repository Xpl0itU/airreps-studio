//! S865 stock function at 0x08275d20 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0827/app_fn_08275d20.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08274ef8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08275c34(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static, shared across
// calls exactly as in the C. Its slots at +1000.. are the
// log calls' stack-passed payload area.
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_08275d20(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    // The argument registers are tracked explicitly
    // (r0v/r1v/r2v) where calls leave values in them, as
    // the C rewrite does.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write_volatile(bp.add(1000) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, a1);
        core::ptr::write_volatile(bp.add(1008) as *mut u32, a2);
        core::ptr::write_volatile(bp.add(1012) as *mut u32, a3);
        core::ptr::write_volatile(bp.add(1012) as *mut u32, a0);
        let v = ext_08274ef8(a0, a1, a2, a3);
        let obj = core::ptr::read_volatile(bp.add(1012) as *const u32);
        let obj2: u32;
        if v != 0 {
            obj2 = core::ptr::read_volatile(v as *const u32);
            core::ptr::write_volatile(v.wrapping_add(10) as *mut u8, 1u8);
        } else {
            obj2 = 0;
        }
        core::ptr::write_volatile(bp.add(1000) as *mut u32, obj2);
        let mut r0v = ext_081fc2e4(0x0830F803, 0x0604BE7B, 2, obj);
        let mut r1v: u32 = 0x0604BE7B;
        let mut r2v: u32 = 2;
        if obj2 == 0 {
            return 0x10000004;
        }
        let b = core::ptr::read_volatile(obj2.wrapping_add(25) as *const u8) as u32;
        if b != 0 {
            core::ptr::write_volatile(bp.add(1000) as *mut u32, b);
            core::ptr::write_volatile(bp.add(1004) as *mut u32, 5);
            r0v = ext_081fc33c(0x0830F803, 0x0604BE25, 3, obj2);
            r1v = 0x0604BE25;
            r2v = 3;
        }
        core::ptr::write_volatile(obj2.wrapping_add(25) as *mut u8, 5u8);
        core::ptr::write_volatile(obj2.wrapping_add(26) as *mut u8, 0x13u8);
        ext_08275c34(r0v, r1v, r2v, 0x13);
        0
    }
}
