//! S865 stock function at 0x082f7fec — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082f/app_fn_082f7fec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a record is assembled at frame + 888 from
//! the second argument's fields, its tail region is
//! cleared and stamped with a header, the first
//! argument is validated against a fixed value set,
//! and the record is submitted through two callees),
//! but what the record represents is not established,
//! so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08226b20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082358fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08235900(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The first argument's accepted set: {1, 2, 4, 8}
/// through the (1 << a0) & 0x116 bit test, plus the
/// three large values — the C's exact test sequence.
fn tag_accepted(a0: u32) -> bool {
    if a0 == 0x100 {
        true
    } else if a0 > 0x100 {
        a0 == 0x200 || a0 == 0x2000
    } else if a0.wrapping_sub(1) > 7 {
        false
    } else {
        ((1u32 << a0) & 0x116) != 0
    }
}

#[no_mangle]
pub extern "C" fn fn_082f7fec(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame: the record lives at
    // frame + 888. The frame is part of the chain's
    // frame model, so it stays a raw buffer; only the
    // first 1024 bytes are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame and
    // the caller-supplied struct: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        if a0 == 1 {
            let v = ext_082358fc(a0, a1, a2, a3);
            if v != 0 {
                ext_08235900(0, 0x060957A9, a0, a0);
                return 2;
            }
        }
        let src = a1 as *const u8;
        let rec = bp.add(888);
        let w = |off: usize| core::ptr::read_volatile(src.add(off) as *const u32);
        let v = w(16);
        core::ptr::write_volatile(rec.add(16) as *mut u32, v);
        let v = core::ptr::read_volatile(src.add(9)) as u32;
        core::ptr::write_volatile(rec.add(12) as *mut u32, v);
        let v = w(12);
        core::ptr::write_volatile(rec.add(8) as *mut u32, v);
        let v = w(4);
        core::ptr::write_volatile(rec.add(4) as *mut u32, v);
        let v = core::ptr::read_volatile(src.add(8)) as u32;
        core::ptr::write_volatile(rec as *mut u32, v);
        ext_08235900(0, 0x06097697, 6, a0);
        ext_082665c0(frame_addr.wrapping_add(916), 0, 0x5C, a0);
        core::ptr::write_volatile(bp.add(916) as *mut u32, 8);
        core::ptr::write_volatile(bp.add(920) as *mut u16, a0 as u16);
        if !tag_accepted(a0) {
            return 0xFFFFFFFF;
        }
        ext_08309de0(frame_addr.wrapping_add(924), a1, 0x54, 8);
        ext_08226b20(0xFFFFFFFF, frame_addr.wrapping_add(916), 0x54, 8);
        0
    }
}
