//! S865 stock function at 0x0825a0fc — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_0825a0fc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08259cc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08259ef4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f03c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static working
// buffer: a descriptor is built at frame + 992 and
// passed by pointer. Mirrored as a static cell (IR2
// pattern).
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_0825a0fc(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary. The argument register r3 is tracked
    // explicitly (r3v), as in the C.
    unsafe {
        let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let s: u32 = 0x0830ACCA;
        let sb = s as *mut u8;
        let w0 = core::ptr::read_volatile(sb as *const u32);
        let w1 = core::ptr::read_volatile(sb.add(4) as *const u32);
        core::ptr::write_volatile(bp.add(996) as *mut u32, w0);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, w1);
        let h = core::ptr::read_volatile(sb.add(8) as *const u16) as u32;
        let b = core::ptr::read_volatile(sb.add(10)) as u32;
        core::ptr::write_volatile(bp.add(1004) as *mut u16, h as u16);
        core::ptr::write_volatile(bp.add(1006), b as u8);
        core::ptr::write_volatile(bp.add(1003), a1 as u8);
        let mut r3v = frame_addr.wrapping_add(992).wrapping_add(0x0C);
        let v = ext_0825f03c(w0, h, b, r3v);
        if v == 1 && a1 == 1 {
            let t = ext_08259cc0(a0, h, b, r3v);
            if t == 1 {
                r3v = 3;
                core::ptr::write_volatile(bp.add(1003), 3);
            }
        }
        ext_08259ef4(a0, frame_addr.wrapping_add(992).wrapping_add(4), 0x0B, r3v)
    }
}
