//! S865 stock function at 0x08283940 — Rust port (Task IR6)
//! of the Task IJ readability rewrite in
//! `src/app/0828/app_fn_08283940.c`. Written to the Task
//! IX idiom standard v2: the 4-word record is a safe
//! local array (its address escapes only as the integer
//! slot argument), volatile reads through scoped
//! helpers, each FFI call in its own unsafe block.
//! Proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the dispatch is fully
//! traced (mode 0, 1 or 2 assembles the record from the
//! arguments and fields read from the source object,
//! notifies the message callee under a per-mode id, and
//! returns a send callee's result with a mode-tagged
//! header word; any other mode returns the mode
//! unchanged), but what the three modes select between
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd558(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One volatile halfword read from the source object.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile word read from the source object.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

#[no_mangle]
pub extern "C" fn fn_08283940(mode: u32, src: u32, a2: u32, a3: u32) -> u32 {
    let mut buf: [u32; 4] = [mode, src, a2, a3];
    let slotaddr = (buf.as_mut_ptr() as u32).wrapping_add(4);
    if mode == 1 {
        let w = unsafe { read_half(src) } as u32;
        unsafe { ext_081fc310(0x0830F83A, 0x06038E00, 1, w) };
        let v4 = unsafe { read_word(src.wrapping_add(4)) };
        buf[2] = v4;
        let w2 = unsafe { read_half(src) } as u32;
        // The C stores the re-read halfword over the
        // low half of buf[1] only.
        buf[1] = (buf[1] & 0xFFFF_0000) | w2;
        buf[3] = a2;
        return unsafe { ext_081fd558(0x28000001, 0, slotaddr, w2) };
    }
    if mode == 2 {
        let w32 = unsafe { read_word(src) };
        unsafe { ext_081fc310(0x0830F83A, 0x06038DB9, 1, w32) };
        buf[1] = a2;
        return unsafe { ext_081fd558(0x28000002, w32, slotaddr, w32) };
    }
    if mode == 0 {
        let w = unsafe { read_half(src) } as u32;
        unsafe { ext_081fc310(0x0830F83A, 0x06038E4D, 1, w) };
        let w2 = unsafe { read_half(src) } as u32;
        buf[1] = (buf[1] & 0xFFFF_0000) | w2;
        let v4 = unsafe { read_word(src.wrapping_add(4)) };
        buf[3] = a2;
        buf[2] = v4;
        return unsafe { ext_081fd558(0x28000000, 0, slotaddr, v4) };
    }
    mode
}
