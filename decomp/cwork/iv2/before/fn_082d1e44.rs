//! S865 stock function at 0x082d1e44 — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/082d/app_fn_082d1e44.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d1e44(base0: u32, base1: u32, field_byte: u32, ctx: u32) -> u32 {
    const S: u32 = 0x14242C67;
    let sv = S.wrapping_sub(0x13);
    // All accesses below are volatile byte/halfword reads
    // and writes through caller-supplied and fixed
    // addresses, plus the ext_ copies — the unsafe block
    // mirrors the C's access pattern exactly.
    unsafe {
        let dst = base1
            .wrapping_add(2)
            .wrapping_add(core::ptr::read_volatile(base1 as *const u16) as u32);
        ext_08309de0(dst.wrapping_add(5), S, 6, ctx);
        let ret = ext_08309de0(dst.wrapping_add(0x13), S.wrapping_sub(0x12), 6, ctx);
        let d = dst as *mut u8;
        let sp = S as *const u8;
        let vp = sv as *const u8;
        core::ptr::write_volatile(
            d.add(4),
            core::ptr::read_volatile(sp.sub(1)),
        );
        core::ptr::write_volatile(
            d.add(18),
            core::ptr::read_volatile(sp.sub(19)),
        );
        core::ptr::write_volatile(
            d.add(2) as *mut u16,
            core::ptr::read_volatile(sp.sub(2)) as u16,
        );
        core::ptr::write_volatile(
            d.add(11),
            core::ptr::read_volatile(sp.sub(12)),
        );
        core::ptr::write_volatile(
            d.add(12),
            core::ptr::read_volatile(sp.sub(11)),
        );
        core::ptr::write_volatile(
            d.add(16) as *mut u16,
            core::ptr::read_volatile(vp.add(14) as *const u16),
        );
        core::ptr::write_volatile(
            d.add(15),
            core::ptr::read_volatile(vp.add(11)),
        );
        core::ptr::write_volatile(
            d.add(14),
            core::ptr::read_volatile(vp.add(12)),
        );
        core::ptr::write_volatile(d.add(1), 1);
        core::ptr::write_volatile(d.add(25), field_byte as u8);
        let v = if core::ptr::read_volatile(vp.add(16)) & 1 != 0 {
            core::ptr::read_volatile(vp.add(26)) >> 4
        } else {
            0xFF
        };
        core::ptr::write_volatile(d.add(13), v);
        if core::ptr::read_volatile(vp.add(9)) == 0 {
            return ret;
        }
        let h0 = core::ptr::read_volatile(base0 as *const u16) as u32;
        ext_08309de0(
            dst.wrapping_add(0x1A),
            h0.wrapping_add(base0)
                .wrapping_add(core::ptr::read_volatile(vp.add(10)) as u32),
            field_byte,
            ctx,
        )
    }
}
