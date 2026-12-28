//! S865 stock function at 0x081fd3f4 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081fd3f4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the frame record at +984 is rebuilt in place: the old
//! head word from frame + 1008 is saved into it, two link
//! words point at frame + 1012, and the two argument words
//! a1/a2 land at its head; a table word indexed by a0 from
//! 0x040243C0 then feeds the dispatch callee), but what
//! the record or the table represents is not established,
//! so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08267b0a(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Dispatch table base.
const TABLE: u32 = 0x040243C0;

#[no_mangle]
pub extern "C" fn fn_081fd3f4(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI call and volatile accesses to the frame record
    // and the dispatch table: the unsafe boundary (fixed
    // address; the frame is the chain's frame model).
    // Only the first 1024 bytes of the frame are zeroed,
    // as in the C; the head word is read from +1008,
    // beyond the zeroed half.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let link = (bp as u32).wrapping_add(984 + 0x24 + 4);
        let old = core::ptr::read_volatile(bp.add(1008) as *const u32);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, link);
        core::ptr::write_volatile(bp.add(992) as *mut u32, old);
        core::ptr::write_volatile(bp.add(996) as *mut u32, link);
        core::ptr::write_volatile(bp.add(984) as *mut u32, a1);
        core::ptr::write_volatile(bp.add(988) as *mut u32, a2);
        let v = core::ptr::read_volatile(TABLE.wrapping_add(a0 << 2) as *const u32);
        ext_08267b0a(v, 0x08329610, 0, 1)
    }
}
