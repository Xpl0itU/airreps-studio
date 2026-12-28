//! S865 stock function at 0x08270758 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0827/app_fn_08270758.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd558(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082706a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279f18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827a028(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's buffer is a function-local static, shared
// across calls exactly as in the C.
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_08270758(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let b0 = core::ptr::read_volatile(a1 as *const u8) as u32;
        core::ptr::write_volatile(bp.add(720) as *mut u32, b0);
        let mut r1v: u32 = 0x06044B58;
        let mut r2v: u32 = 2;
        let mut r0v = ext_081fc2e4(0x0830F809, r1v, r2v, a0);
        if a0 == 0 {
            r1v = 0x060D52C5 + 0x53;
            r0v = ext_081fc7fc(0, r1v, 0x060D52C5, 0x5D);
            r2v = 0x060D52C5;
        }
        let sub = core::ptr::read_volatile(a0.wrapping_add(12) as *const u32);
        let code = (core::ptr::read_volatile(a1 as *const u8) as u32).wrapping_sub(1);
        if code > 3 {
            return 0;
        }
        match code {
            0 => {
                if a0 == 0 {
                    return r0v;
                }
                ext_08279f18(a0, 0, r2v, code);
                0
            }
            1 => {
                let mut h = core::ptr::read_volatile(a0.wrapping_add(26) as *const u16) as u32;
                if h > 0x2A0 {
                    h = 0x2A0;
                    core::ptr::write_volatile(a0.wrapping_add(26) as *mut u16, h as u16);
                }
                let sh = core::ptr::read_volatile(sub.wrapping_add(22) as *const u16);
                core::ptr::write_volatile(bp.add(856) as *mut u16, sh);
                let h3 = core::ptr::read_volatile(a0.wrapping_add(26) as *const u16) as u32;
                core::ptr::write_volatile(bp.add(858) as *mut u16, h3 as u16);
                let v = ext_0827a028(a0, r1v, r2v, h3);
                core::ptr::write_volatile(bp.add(860) as *mut u32, v);
                let w = core::ptr::read_volatile(a1.wrapping_add(4) as *const u32);
                ext_081fd558(
                    0x20150000,
                    w,
                    frame_addr.wrapping_add(720).wrapping_add(0x88),
                    h3,
                );
                let h4 = (core::ptr::read_volatile(a0.wrapping_add(36) as *const u16) as u32) | 2;
                core::ptr::write_volatile(a0.wrapping_add(36) as *mut u16, h4 as u16);
                0
            }
            2 => {
                let h = core::ptr::read_volatile(sub.wrapping_add(22) as *const u16) as u32;
                core::ptr::write_volatile(bp.add(856) as *mut u16, h as u16);
                let v = ext_0827a028(a0, r1v, r2v, h);
                core::ptr::write_volatile(bp.add(860) as *mut u32, v);
                ext_082665c0(sub.wrapping_add(0x44), 0, 0x29, h);
                let bit = core::ptr::read_volatile(a0.wrapping_add(36) as *const u16) as u32;
                if bit & 1 != 0 {
                    ext_082706a4(a0, 0, 0x29, bit);
                }
                ext_081fd558(
                    0x20160000,
                    0,
                    frame_addr.wrapping_add(720).wrapping_add(0x88),
                    bit,
                );
                0
            }
            _ => {
                let p = core::ptr::read_volatile(a1.wrapping_add(8) as *const u32);
                let _h6 = core::ptr::read_volatile(p.wrapping_add(6) as *const u16);
                let _h4 = core::ptr::read_volatile(p.wrapping_add(4) as *const u16);
                r0v
            }
        }
    }
}
