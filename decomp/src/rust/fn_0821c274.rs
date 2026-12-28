//! S865 stock function at 0x0821c274 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0821/app_fn_0821c274.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the entry arguments are staged in the frame, the slot
//! at frame + 1004 is passed to a lookup pair whose result
//! object is populated from the descriptor at a1 — fields
//! at +20/+32 copied, a packed halfword at +24, and a
//! field at +16 derived from the descriptor byte's high
//! nibble shift — and when the result links onward, a
//! chain call is made with path-dependent arguments), but
//! what the objects represent is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fda92(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082186b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082186b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821c1e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0821c274(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame slots
    // and the descriptor/result objects: the unsafe
    // boundary (caller buffers; the frame is the chain's
    // frame model). Only the first 1024 bytes of the
    // frame are zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write(bp.add(1000) as *mut u32, a0);
        core::ptr::write(bp.add(1004) as *mut u32, a1);
        core::ptr::write(bp.add(1008) as *mut u32, a2);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, a0);
        let argp = (bp as u32).wrapping_add(1004);
        let v = ext_082186b8(0x0A, argp, a2, a3);
        let u = ext_082186b0(v, argp, a2, a3);
        let nxt = core::ptr::read_volatile(u.wrapping_add(4) as *const u32);
        if v != 0 {
            let old = core::ptr::read_volatile(v.wrapping_add(16) as *const u32);
            core::ptr::write_volatile(v.wrapping_add(16) as *mut u32, old | 4);
        }
        let desc_hw = core::ptr::read_volatile(a1.wrapping_add(10) as *const u16) as u32;
        core::ptr::write_volatile(
            u.wrapping_add(24) as *mut u16,
            ((desc_hw >> 4) & 0xFFF) as u16,
        );
        core::ptr::write_volatile(
            u.wrapping_add(20) as *mut u32,
            core::ptr::read_volatile(a1.wrapping_add(12) as *const u32),
        );
        core::ptr::write_volatile(
            u.wrapping_add(32) as *mut u32,
            core::ptr::read_volatile(a1.wrapping_add(16) as *const u32),
        );
        let desc_byte = core::ptr::read_volatile(a1.wrapping_add(10) as *const u8) as u32;
        // The C's byte-count shift: the byte moved to the
        // top of the word (count 28 < 32, no masking
        // subtlety); it doubles as the field-valid test.
        let sh = desc_byte << 28;
        let field = if sh != 0 { desc_byte & 0xF } else { 0xFFFFFFFF };
        core::ptr::write_volatile(u.wrapping_add(16) as *mut u32, field);
        if nxt == 0 {
            return u;
        }
        let w = ext_081fda92(nxt.wrapping_add(4), sh, nxt, field);
        let mut v1 = sh;
        let mut v2 = nxt;
        if w == 0 {
            ext_08267e20(0x0607F193u32.wrapping_add(0x4E), 0x0607F193, 0x3ED, field);
            v1 = 0x0607F193;
            v2 = 0x3ED;
        }
        ext_0821c1e0(w, v1, v2, field)
    }
}
