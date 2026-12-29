//! S865 stock function at 0x083610fc — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0836/app_fn_083610fc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (fills the frame record at +968 from the descriptor at
//! a2 and the object at a1 — including a rate division
//! 0x1E0/w, a scaled quotient q from the callee result
//! over h64*0x4E2, and masked address arithmetic — passes
//! it through four callees, then scatters fields into the
//! output at a3, whose odd offsets (+27 word, +26 flag
//! byte) are transcribed verbatim), but what the
//! descriptor or the computed values represent is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08342ba0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e764(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ea44(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08361060(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08361094(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_083610fc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame record
    // and the caller objects: the unsafe boundary (caller
    // buffers; the frame is the chain's frame model).
    // Only the first 1024 bytes of the frame are zeroed,
    // as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let dst = a3;
        let fbase = bp as u32;
        let rec = fbase.wrapping_add(968);
        let w = core::ptr::read_volatile(a1.wrapping_add(128) as *const u32);
        let n = if w >= 0x1E0 {
            1
        } else if w != 0 {
            0x1E0 / w
        } else {
            0
        };
        let inner = core::ptr::read_volatile(a1.wrapping_add(16) as *const u32);
        let sum = (core::ptr::read_volatile(inner.wrapping_add(10) as *const u16) as u32)
            .wrapping_add(n);
        core::ptr::write_volatile(dst.wrapping_add(16) as *mut u16, sum as u16);
        ext_08361060(a1, n, rec, sum);
        let e = ext_0835e764(a2.wrapping_add(0x44), rec, rec, sum);
        let h64 = core::ptr::read_volatile(a2.wrapping_add(64) as *const u16) as u32;
        let prod = h64.wrapping_mul(0x4E2);
        let mut q = (if prod != 0 { e / prod } else { 0 }).wrapping_add(1);
        q &= 0xFFFF;
        core::ptr::write_volatile(
            bp.add(984) as *mut u32,
            (core::ptr::read_volatile(a2.wrapping_add(68) as *const u32)
                .wrapping_add(h64.wrapping_mul(q) << 2))
                & !0xF0000000,
        );
        core::ptr::write_volatile(
            bp.add(988) as *mut u16,
            core::ptr::read_volatile(a2.wrapping_add(72) as *const u16),
        );
        let p = core::ptr::read_volatile(a2.wrapping_add(16) as *const u32);
        core::ptr::write_volatile(
            bp.add(992) as *mut u32,
            core::ptr::read_volatile(p.wrapping_add(24) as *const u32),
        );
        let h20 = core::ptr::read_volatile(p.wrapping_add(20) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(996) as *mut u16, h20 as u16);
        ext_0835ea44(
            rec.wrapping_add(0x10),
            rec.wrapping_add(0x18),
            rec.wrapping_add(0x08),
            h20,
        );
        let e2 = ext_0835e764(rec, rec.wrapping_add(0x08), rec.wrapping_add(0x08), h20);
        ext_08361094(e2, dst.wrapping_add(0x12), rec.wrapping_add(0x08), h20);
        core::ptr::write_volatile(
            dst.wrapping_add(20) as *mut u16,
            core::ptr::read_volatile(a2.wrapping_add(64) as *const u16),
        );
        // The C re-reads the a2 + 16 pointer for each of
        // the remaining field loads; the fresh reads are
        // kept in its order.
        let p_a = core::ptr::read_volatile(a2.wrapping_add(16) as *const u32);
        core::ptr::write_volatile(
            dst.wrapping_add(27) as *mut u32,
            core::ptr::read_volatile(p_a as *const u32),
        );
        let p_b = core::ptr::read_volatile(a2.wrapping_add(16) as *const u32);
        core::ptr::write_volatile(
            dst.wrapping_add(31) as *mut u8,
            core::ptr::read_volatile(p_b.wrapping_add(4) as *const u8),
        );
        let p_c = core::ptr::read_volatile(a2.wrapping_add(16) as *const u32);
        core::ptr::write_volatile(
            dst.wrapping_add(32) as *mut u8,
            core::ptr::read_volatile(p_c.wrapping_add(5) as *const u8),
        );
        let p_d = core::ptr::read_volatile(a2.wrapping_add(16) as *const u32);
        let b6 = core::ptr::read_volatile(p_d.wrapping_add(6) as *const u8) as u32;
        core::ptr::write_volatile(dst.wrapping_add(33) as *mut u8, b6 as u8);
        let p_e = core::ptr::read_volatile(a2.wrapping_add(16) as *const u32);
        let res = ext_08342ba0(dst.wrapping_add(0x16), p_e.wrapping_add(0x0C), 5, b6);
        let bits = (core::ptr::read_volatile(a0.wrapping_add(660) as *const u8) as u32) >> 5;
        let old = core::ptr::read_volatile(dst.wrapping_add(26) as *const u8) as u32;
        core::ptr::write_volatile(
            dst.wrapping_add(26) as *mut u8,
            ((old & !0xE0) | ((bits << 5) & 0xE0)) as u8,
        );
        core::ptr::write_volatile(
            dst.wrapping_add(34) as *mut u16,
            q.wrapping_add(core::ptr::read_volatile(a2.wrapping_add(88) as *const u16) as u32)
                as u16,
        );
        res
    }
}
