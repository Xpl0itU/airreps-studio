//! S865 stock function at 0x082c3820 — Rust port (Task IR6)
//! of the Task IJ readability rewrite in
//! `src/app/082c/app_fn_082c3820.c`. Written to the Task
//! IX idiom standard v2: the 96-byte local buffer is a
//! `MaybeUninit` array zeroed by an explicit volatile
//! loop in one scoped block (a zeroed array literal is
//! chain-refused), each call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (two 0x20-byte chunks are copied from the source
//! record's fields at +0xE4 and +0x104 into the local
//! buffer at +0x20 and +0x40, a processing callee runs
//! over the buffer with the fixed slot's word, and the
//! buffer's first chunk is copied back to the record at
//! +0x124 under the slot address as the final argument),
//! but the transformation is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd240(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082c376c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed slot whose word feeds the processing callee
/// and whose address is the final copy's last argument.
const FIXED_SLOT: u32 = 0x14242EE8;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn fn_082c3820(src: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    let mut storage = core::mem::MaybeUninit::<[u8; 96]>::uninit();
    let fbuf = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..96usize {
            core::ptr::write_volatile(fbuf.add(off), 0);
        }
    }
    let fbufaddr = fbuf as u32;

    unsafe { ext_082c376c(fbufaddr.wrapping_add(0x20), src.wrapping_add(0xE4), 0x20, a3) };
    unsafe { ext_082c376c(fbufaddr.wrapping_add(0x40), src.wrapping_add(0x104), 0x20, a3) };
    let w = unsafe { read_word(FIXED_SLOT) };
    unsafe { ext_081fd240(fbufaddr.wrapping_add(0x20), w, fbufaddr, FIXED_SLOT) };
    unsafe { ext_082c376c(src.wrapping_add(0x124), fbufaddr, 0x20, FIXED_SLOT) }
}
