//! S865 stock function at 0x081e5378 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081e5378.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_081dd958(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08305498(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static working
// buffer: the argument struct at frame + 992 and the
// byte payload at frame + 1004 are passed to callees
// by pointer. Mirrored as a static cell (IR2 pattern).
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_081e5378(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
        core::ptr::write_volatile(bp.add(992) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(996) as *mut u32, a1);
        let o = ext_08305498(frame_addr.wrapping_add(992), a1, a2, a3);
        let ob = o as *mut u8;
        let f20 = core::ptr::read_volatile(ob.add(20) as *const u32);
        core::ptr::write_volatile(ob.add(20) as *mut u32, f20.wrapping_add(0x76C));
        let f16 = core::ptr::read_volatile(ob.add(16) as *const u32);
        let r1v = f20.wrapping_sub(0x78);
        core::ptr::write_volatile(ob.add(16) as *mut u32, f16.wrapping_add(1));
        if r1v > 0x7F {
            return 0;
        }
        core::ptr::write_volatile(bp.add(1010), f20.wrapping_add(0x788) as u8);
        core::ptr::write_volatile(bp.add(1008), f16.wrapping_add(1) as u8);
        let v = core::ptr::read_volatile(ob.add(12) as *const u32);
        core::ptr::write_volatile(bp.add(1007), v as u8);
        let v = core::ptr::read_volatile(ob.add(8) as *const u32);
        core::ptr::write_volatile(bp.add(1006), v as u8);
        let v = core::ptr::read_volatile(ob.add(4) as *const u32);
        core::ptr::write_volatile(bp.add(1005), v as u8);
        let v = core::ptr::read_volatile(ob as *const u32);
        core::ptr::write_volatile(bp.add(1004), v as u8);
        let v = core::ptr::read_volatile(ob.add(24) as *const u32);
        core::ptr::write_volatile(bp.add(1009), v as u8);
        core::ptr::write_volatile(bp.add(1012) as *mut u16, 0);
        let tail = core::ptr::read_volatile(ob.add(32) as *const u32);
        core::ptr::write_volatile(0x14230344 as *mut u32, tail);
        let flag = core::ptr::read_volatile(0x14230341 as *const u8) as u32;
        if flag != 0 {
            return 1;
        }
        let t = ext_081dd958(frame_addr.wrapping_add(992).wrapping_add(0x0C), r1v, tail, flag);
        if t != 0 {
            return 0;
        }
        core::ptr::write_volatile(0x14230341 as *mut u8, 1);
        1
    }
}
