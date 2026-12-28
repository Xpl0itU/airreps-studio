//! S865 stock function at 0x082128a4 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0821/app_fn_082128a4.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, accesses through scoped volatile
//! helpers, each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a staged pipeline over a frame record at +968: two
//! gate callees must produce nonzero results, a third
//! must return zero, and bit 2 of the object's halfword
//! at +14 must be set, else the call ends with 0 or the
//! third callee's result; the record tail at frame +972
//! is then built by two callees, the object's word at
//! +4 and the masked result feed two more calls with a
//! conditional retry, and a nonzero first argument
//! takes a final call), but the pipeline's purpose is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fcb20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fcd20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fce0c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e4b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082114b8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08211f48(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082124a4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08288c94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083062e0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn fn_082128a4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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

    let fp984 = frame_addr.wrapping_add(968).wrapping_add(0x10);
    if (unsafe { ext_08211f48(fp984, a1, a2, a3) }) == 0 {
        return 0;
    }
    let obj = unsafe { ext_082114b8(fp984, a1, a2, a3) };
    if obj == 0 {
        return 0;
    }
    let t3 = unsafe { ext_082124a4(0xFF0, a1, a2, a3) };
    if t3 != 0 {
        return t3;
    }
    let hw = unsafe { read_half(obj.wrapping_add(14)) } as u32;
    if (hw & 4) == 0 {
        return 0;
    }
    let fp972 = frame_addr.wrapping_add(968).wrapping_add(4);
    unsafe { ext_083062e0(fp972, 0xC, 0x08310E5A, a0) };
    let w4 = unsafe { read_word(obj.wrapping_add(4)) };
    let u = unsafe { ext_0820e4b2(fp972, 0xC, 0x08310E5A, a0) };
    unsafe { ext_08288c94(w4, fp972, u & 0xFFFF, a0) };
    let mut t6 = unsafe { ext_081fcb20(0x88010029, fp972, u & 0xFFFF, a0) };
    if t6 != 0 {
        t6 = unsafe { ext_081fce0c(0x88010029, fp972, u & 0xFFFF, a0) };
    }
    if a0 == 0 {
        return t6;
    }
    unsafe { ext_081fcd20(0x88010029, obj, 0x3E8, 0x082121A5) }
}
