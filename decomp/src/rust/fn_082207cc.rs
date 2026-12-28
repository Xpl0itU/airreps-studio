//! S865 stock function at 0x082207cc — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0822/app_fn_082207cc.c`. Written to the Task
//! IX idiom standard v2: the C's 2048-byte frame is a
//! `MaybeUninit` buffer whose first 1024 bytes are
//! zeroed by an explicit volatile loop in one scoped
//! block (a zeroed array literal is chain-refused),
//! frame slots are reached through scoped volatile
//! helpers, each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a small record is assembled in the frame around a
//! callee call: the byte at obj + 6, widened by 0x1860,
//! addresses the callee, which receives slot_value by
//! pointer at frame + 1004; the callee's return and the
//! possibly-updated slot are collected at frame + 988 /
//! + 992, the byte again at + 984, and a fixed
//! destination is notified), but the record's purpose is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081e63e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Returned when the first callee's result is nonzero
/// (the C's 0x03FFFFF1 arm).
const FAIL_CODE: u32 = 0x03FFFFF1;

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

/// One volatile byte read from caller memory.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

#[no_mangle]
pub extern "C" fn fn_082207cc(obj: u32, a1: u32, slot_value: u32, a3: u32) -> u32 {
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

    let mut b = unsafe { read_byte(obj.wrapping_add(6)) } as u32;
    unsafe { write_word(frame_addr.wrapping_add(1004), slot_value) };
    let t = unsafe {
        ext_081e63e0(
            b.wrapping_add(0x1860),
            a1,
            frame_addr.wrapping_add(1004),
            a3,
        )
    };
    let slot = unsafe { read_word(frame_addr.wrapping_add(1004)) };
    unsafe { write_word(frame_addr.wrapping_add(988), t) };
    unsafe { write_word(frame_addr.wrapping_add(992), slot) };
    b = unsafe { read_byte(obj.wrapping_add(6)) } as u32;
    unsafe { write_word(frame_addr.wrapping_add(984), b) };
    unsafe { ext_08309260(0x08338C88, 0x06083E2F, 4, obj) };
    if t == 0 {
        0
    } else {
        FAIL_CODE
    }
}
