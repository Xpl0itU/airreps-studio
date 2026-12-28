//! S865 stock function at 0x0834ab7c — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0834/app_fn_0834ab7c.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, frame slots through scoped volatile
//! helpers, the multiply-shift chain transcribed term
//! for term, each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a two-word record holding the first two arguments
//! is passed by address to a parse callee, which may
//! update the first word; the quotient of the updated
//! word by the second argument is formed, the
//! remainder-times-625 field is computed by the C's
//! multiply-shift chain and stored over the record's
//! second word, the callee runs again, and the negated
//! quotient is returned; a nonzero first-callee result
//! short-circuits), but the record's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0834aa9c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ea44(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile word write into the frame.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

/// One volatile word read from the frame.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile halfword write into the frame.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

#[no_mangle]
pub extern "C" fn fn_0834ab7c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame: 2048 bytes, the first 1024 zeroed
    // by its volatile prelude. The frame address escapes
    // only as integer FFI arguments.
    let mut storage = core::mem::MaybeUninit::<[u8; 2048]>::uninit();
    let frame = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(frame.add(off), 0);
        }
    }
    let frame_addr = frame as u32;

    unsafe { write_word(frame_addr.wrapping_add(1000), a0) };
    unsafe { write_word(frame_addr.wrapping_add(1004), a1) };
    let u = unsafe { ext_0834aa9c(a0, a1, a2, a3) };
    if u != 0 {
        return u;
    }
    unsafe { ext_0835ea44(a2, a0, frame_addr.wrapping_add(1000), a3) };
    let val = unsafe { read_word(frame_addr.wrapping_add(1000)) };
    let q = if a1 != 0 { val / a1 } else { 0 };
    let prod = a1.wrapping_mul(q);
    unsafe { write_word(frame_addr.wrapping_add(1000), prod) };
    let m = prod & 3;
    let t = (m << 5).wrapping_sub(m);
    let m2 = m.wrapping_add(t << 2);
    let m3 = m2.wrapping_add(m2 << 2);
    unsafe { write_half(frame_addr.wrapping_add(1004), m3 as u16) };
    unsafe { ext_0835ea44(a2, frame_addr.wrapping_add(1000), a2, t) };
    0u32.wrapping_sub(q)
}
