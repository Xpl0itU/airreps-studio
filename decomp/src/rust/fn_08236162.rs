//! S865 stock function at 0x08236162 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_08236162.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, pair-table stores through a scoped
//! volatile helper in the C's order, each FFI call in
//! its own unsafe block. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a null first argument returns the callee's result
//! directly; otherwise, after a first callee call, the
//! pair table at frame + 956 is filled with the
//! constant set (3, 1, 0xE, 0x300 in the head words, the
//! 0x258/0x3E80 pair at +984/+988, zeros at +972..+980)
//! and handed to the register callee, whose result
//! feeds the final call), but the table's meaning is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081d9428(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d96b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082360ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile word write into the frame.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

/// One volatile word read from the frame (the
/// anti-sibling-call reload, OZ P1-L form).
#[inline(always)]
unsafe fn read_frame_word(frame: *const u8, offset: usize) -> u32 {
    core::ptr::read_volatile(frame.add(offset) as *const u32)
}

#[no_mangle]
pub extern "C" fn fn_08236162(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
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
    if a0 == 0 {
        // Stock calls ext_082360ec with BL and returns
        // (0x0823616e, then the epilogue at 0x08236172).
        // The result is bound and the frame word reloaded
        // after the call so the frame stays live across
        // it and LLVM cannot sibling-call the site
        // (OZ P1-L3, ASM-AUDIT-P1K2 §3; P1-L form).
        let res = unsafe { ext_082360ec(1, 0, 1, a3) };
        let _ = unsafe { read_frame_word(frame, 984) };
        return res;
    }

    unsafe { ext_082360ec(1, 0, 0, a3) };
    unsafe { write_word(frame_addr.wrapping_add(956), 3) };
    unsafe { write_word(frame_addr.wrapping_add(960), 1) };
    unsafe { write_word(frame_addr.wrapping_add(964), 0xE) };
    unsafe { write_word(frame_addr.wrapping_add(968), 0x300) };
    unsafe { write_word(frame_addr.wrapping_add(984), 0x258) };
    unsafe { write_word(frame_addr.wrapping_add(988), 0x3E80) };
    unsafe { write_word(frame_addr.wrapping_add(972), 0) };
    unsafe { write_word(frame_addr.wrapping_add(976), 0) };
    unsafe { write_word(frame_addr.wrapping_add(980), 0) };
    let t = unsafe { ext_081d96b0(frame_addr.wrapping_add(956), 0x34, 0xB, 0x3E80) };
    unsafe { ext_081d9428(0x40, 0, t, 1) }
}
