//! S865 stock function at 0x08361ab4 — Rust port (Task IR5)
//! of the Task IJ readability rewrite in
//! `src/app/0836/app_fn_08361ab4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a 48-byte local block stages the four arguments and,
//! after two callee passes that read and patch the objects
//! at a0/a1 and the register pair at 0xB0010000 + 1632,
//! fields from the block are scattered into the object at
//! a2; a signed-byte sign test on a0's first byte selects
//! the multiplier 0x12C or 0x1E applied to a 13-bit field
//! of a0's first word for the middle call), but what the
//! objects or the computation represent is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0835e6c4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e7b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08364954(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Register block base.
const MB: u32 = 0xB0010000;

#[no_mangle]
pub extern "C" fn fn_08361ab4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 48-byte local block, 4-aligned here by
    // construction ([u32; 12]); only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut buf = core::mem::MaybeUninit::<[u32; 12]>::uninit();
    let bp = buf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the caller
    // objects and the register block; plain accesses to
    // the local block mirror the C's mix: the unsafe
    // boundary (caller buffers and fixed addresses).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(48) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let bufaddr = bp as u32;
        core::ptr::write(bp as *mut u32, a0);
        core::ptr::write(bp.add(4) as *mut u32, a1);
        core::ptr::write(bp.add(8) as *mut u32, a2);
        core::ptr::write(bp.add(12) as *mut u32, a3);
        let p = core::ptr::read_volatile(a1 as *const u32);
        core::ptr::write(bp.add(44) as *mut u32, a3);
        ext_08364954(p, a1, a2, a3);
        let b0 = core::ptr::read_volatile(a0 as *const u8) as u32;
        core::ptr::write_volatile(p.wrapping_add(8) as *mut u8, (b0 & 0x3F) as u8);
        let mut b2 = core::ptr::read_volatile(a0.wrapping_add(2) as *const u8) as u32;
        let mut t = core::ptr::read_volatile(a1.wrapping_add(8) as *const u8) as u32;
        t = (t & !1) | ((b2 >> 5) & 1);
        core::ptr::write_volatile(a1.wrapping_add(8) as *mut u8, t as u8);
        b2 = core::ptr::read_volatile(a0.wrapping_add(2) as *const u8) as u32;
        t &= 0xFF;
        t = (t & !2) | (((b2 >> 5) << 1) & 2);
        core::ptr::write_volatile(a1.wrapping_add(8) as *mut u8, t as u8);
        let w = core::ptr::read_volatile(MB.wrapping_add(1632) as *const u32);
        core::ptr::write(bp as *mut u32, w);
        let h = core::ptr::read_volatile(MB.wrapping_add(1636) as *const u16) as u32;
        core::ptr::write(bp.add(4) as *mut u16, h as u16);
        ext_0835e7b8(bufaddr.wrapping_add(44), bufaddr, bufaddr.wrapping_add(8), h);
        let sb = core::ptr::read_volatile(a0 as *const i8) as i32;
        let w0 = core::ptr::read_volatile(a0 as *const u32);
        let mult = if sb < 0 { 0x12C } else { 0x1E };
        let field = (w0 >> 8) & 0x1FFF;
        let prod = field.wrapping_mul(mult);
        ext_0835e6c4(prod, bufaddr.wrapping_add(8), bufaddr.wrapping_add(8), field);
        let v8 = core::ptr::read(bp.add(8) as *const u32);
        core::ptr::write_volatile(a2.wrapping_add(4) as *mut u32, v8);
        let o0 = core::ptr::read(bp.add(8) as *const u32);
        let o1 = core::ptr::read(bp.add(12) as *const u32);
        let h12 = core::ptr::read(bp.add(12) as *const u16) as u32;
        core::ptr::write_volatile(a2 as *mut u16, h12 as u16);
        core::ptr::write_volatile(a2.wrapping_add(12) as *mut u32, o0);
        core::ptr::write_volatile(a2.wrapping_add(16) as *mut u32, o1);
        o0
    }
}
