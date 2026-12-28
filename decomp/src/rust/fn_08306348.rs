//! S865 stock function at 0x08306348 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0830/app_fn_08306348.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08308220(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static working
// buffer: a descriptor is built at frame + 896 and
// passed to the callee by pointer. Mirrored as a
// static cell (IR2 pattern).
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_08306348(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile accesses: the unsafe
    // boundary, in the C's exact order (p advances by
    // 4 after the word read, before the final stores).
    unsafe {
        let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let mut p = frame_addr.wrapping_add(896).wrapping_add(0x74);
        core::ptr::write_volatile(bp.add(904) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(920) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(924) as *mut u32, 0x7FFFFFFF);
        core::ptr::write_volatile(bp.add(912) as *mut u32, 0x7FFFFFFF);
        let w = core::ptr::read_volatile(p as *const u32);
        p = p.wrapping_add(4);
        core::ptr::write_volatile(bp.add(916) as *mut u32, 0xFFFF0208);
        core::ptr::write_volatile(bp.add(900) as *mut u32, p);
        let head = core::ptr::read_volatile(0x14208D8C as *const u32);
        let v = ext_08308220(head, frame_addr.wrapping_add(896).wrapping_add(8), w, p);
        let slot = core::ptr::read_volatile(bp.add(904) as *const u32);
        core::ptr::write_volatile(slot as *mut u8, 0);
        v
    }
}
