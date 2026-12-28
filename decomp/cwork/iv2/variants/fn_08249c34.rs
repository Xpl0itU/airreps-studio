//! S865 stock function at 0x08249c34 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0824/app_fn_08249c34.c`.
//!
//! What it does (traced from the body): a state-byte
//! transition over the fixed byte at 0x1423AE0E. It reads
//! the current byte from the caller's pointer and reports
//! it; if the stored byte equals it, the report result is
//! returned. Otherwise each of the stored byte and the
//! current byte, when at most 3, indexes the handler table
//! at 0x1423AE10: a nonzero entry's function pointer (at
//! entry + 4) is called indirectly (first slot 0 for the
//! stored byte's stage, 1 for the current byte's), and the
//! pointer value is tracked as the register the C rewrite
//! tracks explicitly (tracked here). A final callee
//! receives the re-read stored byte, the current byte, the
//! stored byte, and the tracked value; the stored byte is
//! overwritten with the current byte and 0xF2EA is
//! returned. Only the first argument is used.

#![no_std]

extern "C" {
    fn ext_0825380c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08249c34(current_ptr: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile read of the caller's current byte: the
    // unsafe boundary, as in the C.
    let current = unsafe { core::ptr::read_volatile(current_ptr as *const u8) } as u32;
    // FFI reporting call: the unsafe boundary. The chain
    // binds each ext_ name to the stock callee.
    let report = unsafe { ext_08309260(0x08339008, 0x060A4902, 2, current) };
    // Volatile read of the stored state byte: the unsafe
    // boundary.
    let stored = unsafe { core::ptr::read_volatile(0x1423AE0E as *const u8) } as u32;
    if stored == current {
        return report;
    }
    // The tracked register value the two table stages
    // leave behind, as the C rewrite tracks it.
    let mut tracked = current;
    if stored <= 3 {
        // Volatile table-entry read and the indirect call
        // through its function pointer: the unsafe boundary.
        tracked = unsafe {
            let entry = core::ptr::read_volatile((0x1423AE10 + (stored << 2)) as *const u32);
            let mut tracked = entry;
            if entry != 0 {
                let func = core::ptr::read_volatile(entry.wrapping_add(4) as *const u32);
                tracked = func;
                let f: extern "C" fn(u32, u32, u32, u32) -> u32 = core::mem::transmute(func);
                f(0, 0x060A4902, stored, func);
            }
            tracked
        };
    }
    if current <= 3 {
        // Volatile table-entry read and the indirect call
        // through its function pointer: the unsafe boundary.
        tracked = unsafe {
            let entry = core::ptr::read_volatile((0x1423AE10 + (current << 2)) as *const u32);
            let mut tracked = entry;
            if entry != 0 {
                let func = core::ptr::read_volatile(entry.wrapping_add(4) as *const u32);
                tracked = func;
                let f: extern "C" fn(u32, u32, u32, u32) -> u32 = core::mem::transmute(func);
                f(1, 0x060A4902, stored, func);
            }
            tracked
        };
    }
    // Volatile re-read of the stored byte, the final call,
    // and the state store: the unsafe boundary.
    unsafe {
        let reread = core::ptr::read_volatile(0x1423AE0E as *const u8) as u32;
        ext_0825380c(reread, current, stored, tracked);
        core::ptr::write_volatile(0x1423AE0E as *mut u8, current as u8);
    }
    0xF2EA
}
