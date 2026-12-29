//! S865 stock function at 0x083536a4 — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/0835/app_fn_083536a4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_0834a9a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834ae10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834e554(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08366878(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_083536a4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the three leading stores
    // are the C's plain stores and the two trailing ones
    // its volatile stores, exactly as written there.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write(bp.add(992) as *mut u32, a0);
        core::ptr::write(bp.add(996) as *mut u32, a1);
        core::ptr::write(bp.add(1000) as *mut u32, a2);
        let frame_addr = bp as u32;
        let base: u32 = 0x04025B98;
        let alt: u32 = 0x0402445C;
        let v = ext_0834baf4(1, a1, a2, a3);
        core::ptr::write_volatile(base.wrapping_add(92) as *mut u8, 2u8);
        ext_0834a9a4(v, a1, a2, 2);
        let b160 = core::ptr::read_volatile(base.wrapping_add(160) as *const u8) as u32;
        let b161 = core::ptr::read_volatile(base.wrapping_add(161) as *const u8) as u32;
        let sel = if b160 > 1 { b161 } else { 0 };
        core::ptr::write_volatile(
            base.wrapping_add(161) as *mut u8,
            (b161 ^ 1) as u8,
        );
        core::ptr::write_volatile(
            (0x04297350 + 4) as *mut u32,
            sel.wrapping_mul(0x28).wrapping_add(0x28).wrapping_add(0x04297720),
        );
        core::ptr::write_volatile(alt.wrapping_add(106) as *mut u8, 1u8);
        let h174 = core::ptr::read_volatile(base.wrapping_add(174) as *const u16) as u32;
        let h = if h174 != 0 {
            h174
        } else {
            core::ptr::read_volatile(base.wrapping_add(176) as *const u16) as u32
        };
        let h178 = core::ptr::read_volatile(base.wrapping_add(178) as *const u16) as u32;
        let mut v3 = h;
        if h178 == h {
            let p: u32 = 0xB0010000;
            v3 = (core::ptr::read_volatile(p.wrapping_add(1285) as *const u8) as u32)
                & !0x1Fu32;
            core::ptr::write_volatile(p.wrapping_add(1285) as *mut u8, v3 as u8);
        }
        let res = ext_0834e554(
            0x04025C3C,
            core::ptr::read_volatile(base.wrapping_add(93) as *const u8) as u32,
            (core::ptr::read_volatile(base.wrapping_add(124) as *const i16) as i32) as u32,
            v3,
        );
        if res != 0 {
            let p: u32 = 0xB0010000;
            let b = core::ptr::read_volatile(p.wrapping_add(1286) as *const u8) as u32;
            core::ptr::write_volatile(
                p.wrapping_add(1286) as *mut u8,
                ((b & !0x1Fu32) | (b.wrapping_add(0x10) & 0x1F)) as u8,
            );
        }
        let mut h172 = core::ptr::read_volatile(base.wrapping_add(172) as *const u16) as u32;
        if h172 <= 1 {
            h172 = 2;
            core::ptr::write_volatile(base.wrapping_add(172) as *mut u16, h172 as u16);
        }
        h172 = core::ptr::read_volatile(base.wrapping_add(172) as *const u16) as u32;
        let p: u32 = 0xB0010000;
        core::ptr::write_volatile(p.wrapping_add(492) as *mut u32, h172 << 1);
        core::ptr::write_volatile(p.wrapping_add(496) as *mut u32, 0);
        core::ptr::write_volatile(p.wrapping_add(1297) as *mut u8, 0u8);
        core::ptr::write_volatile(p.wrapping_add(412) as *mut u8, 1u8);
        core::ptr::write_volatile(p.wrapping_add(388) as *mut u32, 0x04297354);
        core::ptr::write_volatile(p.wrapping_add(504) as *mut u32, 0);
        let u0 = ext_08366878(1, 1, h178, 0x04297354);
        core::ptr::write_volatile(p.wrapping_add(416) as *mut u32, 0xC3);
        core::ptr::write_volatile(p.wrapping_add(420) as *mut u8, 1u8);
        core::ptr::write_volatile(alt.wrapping_add(28) as *mut u32, 6);
        core::ptr::write_volatile(alt.wrapping_add(20) as *mut u32, 0x04010DA9);
        let u = ext_0835e52c(u0, 1, h178, 0x04010DA9);
        core::ptr::write_volatile(bp.add(996) as *mut u16, 0u16);
        core::ptr::write_volatile((0x14245CB0 + 4) as *mut u32, u);
        let masked = (u & !0xF0000000u32) & !0x03u32;
        let b0 = core::ptr::read_volatile(alt as *const u8) as u32;
        core::ptr::write_volatile(bp.add(992) as *mut u32, masked);
        let out = ext_0834ae10(0x04024480, frame_addr.wrapping_add(992), 0x0A, b0);
        core::ptr::write_volatile(alt.wrapping_add(32) as *mut u8, 0u8);
        let c = core::ptr::read_volatile((0x14245CF6 + 22) as *const u16) as u32;
        core::ptr::write_volatile(
            (0x14245CF6 + 22) as *mut u16,
            c.wrapping_add(1) as u16,
        );
        out
    }
}
