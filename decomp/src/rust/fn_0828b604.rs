//! S865 stock function at 0x0828b604 — Rust port (Task IR6)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_0828b604.c`. Written to the Task
//! IX idiom standard v2: the frame is a `MaybeUninit`
//! buffer zeroed by an explicit volatile loop in one
//! scoped block, the switch is a `match` with the C's
//! arms, frame/device accesses through scoped volatile
//! helpers, each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the dispatch is fully
//! traced (on the argument record's first byte minus 6;
//! arms 0/7/12/13 assemble a small frame record carrying
//! the object pointer and the record's field at +4 and
//! hand it to the send callee under per-arm headers,
//! arms 2/10 store that field into the object and call
//! their own callees, arm 3 forwards to a helper, all
//! other values are no-ops returning 0), but what the
//! subtypes mean is not established, so the entry keeps
//! its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd558(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08289520(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828b32c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828b488(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

/// The frame slot at +1013 is written unaligned in the
/// C (a volatile halfword store at an odd offset); the
/// frame is this function's own memory, so the
/// unaligned form is the honest transcription.
#[inline(always)]
unsafe fn write_half_unaligned(addr: u32, value: u16) {
    core::ptr::write_unaligned(addr as *mut u16, value)
}

/// One volatile word write.
#[inline(always)]
unsafe fn write_word(addr: u32, value: u32) {
    core::ptr::write_volatile(addr as *mut u32, value)
}

#[no_mangle]
pub extern "C" fn fn_0828b604(obj: u32, msg: u32, _a2: u32, _a3: u32) -> u32 {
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

    let d = (unsafe { read_byte(msg) } as u32).wrapping_sub(6);
    if d > 13 {
        return 0;
    }
    match d {
        0 => {
            let b4 = unsafe { read_byte(msg.wrapping_add(4)) } as u32;
            unsafe { write_word(frame_addr.wrapping_add(1008), obj) };
            unsafe { write_byte(frame_addr.wrapping_add(1012), b4 as u8) };
            unsafe { ext_081fd558(0x30000009, 0, frame_addr.wrapping_add(1008), b4) };
        }
        2 => {
            let b4 = unsafe { read_byte(msg.wrapping_add(4)) } as u32;
            unsafe { write_byte(obj.wrapping_add(100), b4 as u8) };
            unsafe { ext_08289520(0x0832DA88, obj.wrapping_add(0x5B), 9, msg) };
        }
        3 => {
            unsafe { ext_0828b488(obj, msg, d, msg) };
        }
        7 => {
            let h4 = unsafe { read_half(msg.wrapping_add(4)) } as u32;
            unsafe { write_word(frame_addr.wrapping_add(1008), obj) };
            unsafe { write_word(frame_addr.wrapping_add(1012), h4) };
            unsafe { ext_081fd558(0x30000008, 0, frame_addr.wrapping_add(1008), h4) };
        }
        10 => {
            let b4 = unsafe { read_byte(msg.wrapping_add(4)) } as u32;
            unsafe { write_byte(obj.wrapping_add(90), b4 as u8) };
            unsafe { ext_0828b32c(obj, 0x400, 1, b4) };
        }
        12 => {
            let b4 = unsafe { read_byte(msg.wrapping_add(4)) } as u32;
            unsafe { write_word(frame_addr.wrapping_add(1008), obj) };
            unsafe { write_half_unaligned(frame_addr.wrapping_add(1013), 0) };
            unsafe { write_byte(frame_addr.wrapping_add(1015), 0) };
            unsafe { write_byte(frame_addr.wrapping_add(1012), b4 as u8) };
            unsafe { ext_081fd558(0x3000001C, 0, frame_addr.wrapping_add(1008), b4) };
        }
        13 => {
            let h4 = unsafe { read_half(msg.wrapping_add(4)) } as u32;
            unsafe { write_word(frame_addr.wrapping_add(1008), obj) };
            unsafe { write_half(frame_addr.wrapping_add(1014), 0) };
            unsafe { write_half(frame_addr.wrapping_add(1012), h4 as u16) };
            unsafe { ext_081fd558(0x3000001D, 0, frame_addr.wrapping_add(1008), h4) };
        }
        _ => {}
    }
    0
}
