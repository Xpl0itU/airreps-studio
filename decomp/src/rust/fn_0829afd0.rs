//! S865 stock function at 0x0829afd0 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0829/app_fn_0829afd0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a repeated probe pattern — the C's static helper,
//! inlined here as a closure: a context word is staged in
//! the frame at +984, the probe callee runs
//! over a fixed string/table pair, and its result byte is
//! kept at frame + 999 — applied to six fields of the
//! record at a0; each result byte minus one, kept in a
//! per-field global byte, indexes a halfword table whose
//! entry is published at a per-field destination + 20,
//! and the last field also packs two table halfwords into
//! the register word at 0xB1000034 and sets its low bit),
//! but what the fields or tables represent is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0829aa14(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.


#[no_mangle]
pub extern "C" fn fn_0829afd0(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the frame, the globals and the caller record: the
    // unsafe boundary (the frame is the chain's frame
    // model). Only the first 1024 bytes of the frame are
    // zeroed, as in the C.
    unsafe {
        let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
        let bp = frame.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let hw = |p: u32| core::ptr::read_volatile(p as *const u16) as u32;
        let wd = |p: u32| core::ptr::read_volatile(p as *const u32);
        // The C's static probe helper, inlined: stage the
        // context word, run the probe callee, keep the
        // result byte in the frame.
        let probe = |code: u32, field: u32, s: u32, tbl: u32, ctx: u32| -> u32 {
            core::ptr::write_volatile(bp.add(984) as *mut u32, ctx);
            let r = ext_0829aa14(code, field, s, tbl);
            core::ptr::write_volatile(bp.add(999) as *mut u8, r as u8);
            r
        };
        // Table lookup for a result byte, as the C renders
        // it: ((res - 1) as a wrapping offset) << 1.
        let lookup = |tbl_addr: u32, res: u32| -> u32 {
            let tbl = wd(tbl_addr);
            hw(tbl.wrapping_add(res.wrapping_add(0x7FFFFFFF) << 1))
        };
        let publish = |dst_addr: u32, val: u32| {
            let dst = wd(dst_addr);
            core::ptr::write_volatile(dst.wrapping_add(20) as *mut u16, val as u16);
        };
        let field = |off: u32| hw(a0.wrapping_add(off)) & 0xFF;

        let mut r = probe(1, field(2), 0x14208925, 0x14241D8C, 0x14241D50);
        let mut res = r & 0xFF;
        core::ptr::write_volatile(0x14208924 as *mut u8, res.wrapping_sub(1) as u8);
        let val = lookup(0x14241D8C, res);
        publish(0x14208948, val);
        if core::ptr::read_volatile(0x142423E8 as *const u8) == 0 {
            r = probe(0x0B, field(22), 0x14208937, 0x14241DA8, 0x14241D6C);
            res = r & 0xFF;
            core::ptr::write_volatile(0x14208936 as *mut u8, res.wrapping_sub(1) as u8);
            let val = lookup(0x14241DA8, res);
            publish(0x14208938, val);
            r = probe(0x0C, field(24), 0x14208935, 0x14241DA4, 0x14241D68);
            res = r & 0xFF;
            core::ptr::write_volatile(0x14208934 as *mut u8, res.wrapping_sub(1) as u8);
        }
        r = probe(2, field(4), 0x1420892F, 0x14241D98, 0x14241D5C);
        res = r & 0xFF;
        core::ptr::write_volatile(0x1420892E as *mut u8, res.wrapping_sub(1) as u8);
        let val = lookup(0x14241D98, res);
        publish(0x14208938, val);
        r = probe(3, field(6), 0x1420892B, 0x14241D90, 0x14241D54);
        res = r & 0xFF;
        core::ptr::write_volatile(0x1420892A as *mut u8, res.wrapping_sub(1) as u8);
        r = probe(0, field(0), 0x1420891F, 0x14241D78, 0x14241D3C);
        res = r & 0xFF;
        core::ptr::write_volatile(0x1420891E as *mut u8, res.wrapping_sub(1) as u8);
        let base2 = wd(0x14241D3C);
        let val = lookup(0x14241D78, res);
        publish(0x14208944, val);
        let off = res.wrapping_add(0x7FFFFFFF) << 1;
        let lo = hw(base2.wrapping_add(off));
        let hi = hw(base2.wrapping_add(off));
        core::ptr::write_volatile(0xB1000034 as *mut u32, (lo & 0xFFFF) | (hi << 16));
        let reg = 0xB1000034u32.wrapping_sub(48);
        let w = wd(reg);
        core::ptr::write_volatile(reg as *mut u32, w | 1);
        r
    }
}
