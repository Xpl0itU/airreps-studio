//! S865 stock function at 0x08245044 — Rust port (Task IR6)
//! of the Task IJ4 readability rewrite in
//! `src/app/0824/app_fn_08245044.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block; the C's access discipline is kept
//! exactly (the three head word stores are plain, the
//! four byte overwrites are volatile), through scoped
//! helpers. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (the three argument words are laid at frame +1008;
//! a null first argument returns 0xFFFFFFFF; otherwise
//! four bytes of the second word are overwritten in
//! place from the first argument's fields — its
//! halfword at +2 minus one, split low byte and
//! arithmetic-shifted high byte, its byte at +4 minus
//! one, and its byte at +5 minus one masked to 6 bits —
//! and the record at frame +1012 is passed to the
//! callee with that masked value), but the record's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_08247060(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One plain word write into the frame (the C's head
/// stores are not volatile).
#[inline(always)]
unsafe fn write_word_plain(addr: u32, value: u32) {
    core::ptr::write(addr as *mut u32, value)
}

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write into the frame.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_08245044(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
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

    unsafe { write_word_plain(frame_addr.wrapping_add(1008), a0) };
    unsafe { write_word_plain(frame_addr.wrapping_add(1012), a1) };
    unsafe { write_word_plain(frame_addr.wrapping_add(1016), a2) };
    if a0 == 0 {
        return 0xFFFF_FFFF;
    }
    let hm1 = (unsafe { read_half(a0.wrapping_add(2)) } as u32).wrapping_sub(1);
    unsafe { write_byte(frame_addr.wrapping_add(1013), hm1 as u8) };
    let b4 = unsafe { read_byte(a0.wrapping_add(4)) } as u32;
    unsafe { write_byte(frame_addr.wrapping_add(1012), ((hm1 as i32) >> 8) as u8) };
    unsafe { write_byte(frame_addr.wrapping_add(1014), b4.wrapping_sub(1) as u8) };
    let v = (unsafe { read_byte(a0.wrapping_add(5)) } as u32).wrapping_sub(1) & 0x3F;
    unsafe { write_byte(frame_addr.wrapping_add(1015), v as u8) };
    unsafe {
        ext_08247060(
            0x4D,
            frame_addr.wrapping_add(1008).wrapping_add(4),
            4,
            v,
        )
    }
}
