//! S865 stock function at 0x08263814 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0826/app_fn_08263814.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (builds a record in the frame at +896 from three
//! constant blobs in flash — 24, 8+6 and 16+4 bytes copied
//! in 8-byte steps with the C's exact trailing copies —
//! plus a header word/halfword from 0x0832919D, two hex
//! ASCII renderings of a0 stored twice each, fixed field
//! constants and self-referential pointers, then hands the
//! record to the callee), but what the record describes is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08274ccc(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08263814(a0: u32, _a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI call and volatile accesses to the frame record
    // and the constant blobs: the unsafe boundary (fixed
    // addresses; the frame is the chain's frame model).
    // Only the first 1024 bytes of the frame are zeroed,
    // as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let rec = (bp as u32).wrapping_add(896);
        let copy8 = |dst: u32, src: u32| {
            core::ptr::write_volatile(
                dst as *mut u32,
                core::ptr::read_volatile(src as *const u32),
            );
            core::ptr::write_volatile(
                dst.wrapping_add(4) as *mut u32,
                core::ptr::read_volatile(src.wrapping_add(4) as *const u32),
            );
        };
        core::ptr::write_volatile(
            bp.add(904) as *mut u32,
            core::ptr::read_volatile(0x0832919Du32 as *const u32),
        );
        core::ptr::write_volatile(
            bp.add(908) as *mut u16,
            core::ptr::read_volatile(0x0832919Du32.wrapping_add(4) as *const u16),
        );
        let mut src = 0x0830B11Au32;
        let mut dst = rec.wrapping_add(0x50);
        loop {
            copy8(dst, src);
            dst = dst.wrapping_add(8);
            src = src.wrapping_add(8);
            if src == 0x0830B11A + 0x18 {
                break;
            }
        }
        core::ptr::write_volatile(bp.add(920) as *mut u8, 0);
        core::ptr::write_volatile(bp.add(932) as *mut u8, 0);
        src = 0x0830B132;
        dst = rec.wrapping_add(0x28);
        loop {
            copy8(dst, src);
            dst = dst.wrapping_add(8);
            src = src.wrapping_add(8);
            if src == 0x0830B132 + 0x08 {
                break;
            }
        }
        core::ptr::write_volatile(
            dst as *mut u32,
            core::ptr::read_volatile(src as *const u32),
        );
        core::ptr::write_volatile(
            dst.wrapping_add(4) as *mut u16,
            core::ptr::read_volatile(src.wrapping_add(4) as *const u16),
        );
        src = 0x0830B141;
        dst = rec.wrapping_add(0x38);
        loop {
            copy8(dst, src);
            dst = dst.wrapping_add(8);
            src = src.wrapping_add(8);
            if src == 0x0830B141 + 0x10 {
                break;
            }
        }
        core::ptr::write_volatile(
            dst as *mut u32,
            core::ptr::read_volatile(src as *const u32),
        );
        // Hex ASCII of a0, with the C's exact digit arms
        // (the high arm tests the whole byte).
        let mut hi = a0 >> 4;
        let mut lo = a0 & 0xF;
        hi = hi.wrapping_add(if a0 <= 0x9F { 0x30 } else { 0x37 });
        lo = lo.wrapping_add(if lo <= 9 { 0x30 } else { 0x37 });
        core::ptr::write_volatile(bp.add(950) as *mut u8, lo as u8);
        core::ptr::write_volatile(bp.add(972) as *mut u8, lo as u8);
        core::ptr::write_volatile(bp.add(912) as *mut u16, 0x0F);
        core::ptr::write_volatile(bp.add(924) as *mut u16, 0x15);
        core::ptr::write_volatile(bp.add(949) as *mut u8, hi as u8);
        core::ptr::write_volatile(bp.add(971) as *mut u8, hi as u8);
        core::ptr::write_volatile(bp.add(896) as *mut u32, rec.wrapping_add(0x1C));
        core::ptr::write_volatile(bp.add(998) as *mut u8, a0 as u8);
        core::ptr::write_volatile(bp.add(916) as *mut u32, 0x0830B132);
        core::ptr::write_volatile(bp.add(928) as *mut u32, rec.wrapping_add(0x38));
        core::ptr::write_volatile(bp.add(909) as *mut u8, a0 as u8);
        ext_08274ccc(a0, rec.wrapping_add(8), a2, rec.wrapping_add(0x10))
    }
}
