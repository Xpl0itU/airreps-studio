//! S865 stock function at 0x082434b8 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0824/app_fn_082434b8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a three-word record is built in the frame from
//! a0/a1/a2 and its tail (frame + 1004) is passed to a
//! callee with a0 and the constant 10; a nonzero result
//! returns at once, otherwise the record byte at
//! frame + 1004 is read-modify-written — low three bits
//! replaced by a1's — and a second callee runs with the
//! same arguments, its result returned), but what the
//! record configures is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08242f58(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08242f66(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082434b8(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame
    // record: the unsafe boundary (the frame is the
    // chain's frame model; the record's address escapes
    // to the callees). Only the first 1024 bytes of the
    // frame are zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write_volatile(bp.add(1000) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, a1);
        core::ptr::write_volatile(bp.add(1008) as *mut u32, a2);
        let rec = (bp as u32).wrapping_add(1004);
        let u = ext_08242f58(a0, 10, rec, 1);
        if u != 0 {
            return u;
        }
        let b = core::ptr::read_volatile(bp.add(1004) as *const u8) as u32;
        let b = (b & !7) | (a1 & 7);
        core::ptr::write_volatile(bp.add(1004) as *mut u8, b as u8);
        ext_08242f66(a0, 10, rec, 1)
    }
}
