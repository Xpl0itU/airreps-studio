//! S865 stock function at 0x082a5ab0 — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/082a/app_fn_082a5ab0.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers,
//! control flow in safe code, each FFI call in its own
//! unsafe block. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a halfword offset is read from the object, a callee
//! is asked for a second object; on success either the
//! halfword at object + offset + 3 is published into a
//! fixed register block, or a marker byte is stamped
//! into the second object, and both outcomes are
//! reported to two further callees), but the purpose of
//! the objects is not established, so the entry keeps
//! its fn_ name.

#![no_std]

extern "C" {
    fn ext_082abc2c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082abdb2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed register block that receives the published
/// halfword.
const REG_BLOCK: u32 = 0x142422A4;

/// One volatile halfword read from caller/device
/// memory.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_082a5ab0(obj: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    let h = unsafe { read_half(obj) } as u32;
    let v = unsafe { ext_082abdb2(0x0C18, 1, a2, a3) };
    if v == 0 {
        return 1;
    }
    let base = obj.wrapping_add(h);
    let w = unsafe { read_half(base.wrapping_add(3)) } as u32;
    let (r2v, r3v);
    if w != 0 {
        unsafe { write_half(REG_BLOCK.wrapping_add(12), w as u16) };
        r2v = REG_BLOCK;
        r3v = w;
    } else {
        let dst = v.wrapping_add(unsafe { read_half(v) } as u32);
        unsafe { write_byte(dst.wrapping_add(5), 0x12) };
        r2v = 0x12;
        r3v = dst;
    }
    unsafe { ext_08309150(obj, 1, r2v, r3v) };
    unsafe { ext_082abc2c(v, 1, r2v, r3v) };
    0
}
