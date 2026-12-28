//! S865 stock function at 0x08266534 — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/0826/app_fn_08266534.c`.
//!
//! Naming: no descriptive entry name — the function's
//! domain role is not legible from its source (an earlier
//! descriptive name rested on a misread source and was
//! withdrawn; see RESULTS-IR §5).
//!
//! What it does (traced from the body): a guarded update
//! over the byte at 0x1424050A + 15. Unless the mode is 4
//! and the second argument is 0, the mode is returned. The
//! low byte of the value word is compared with the stored
//! byte: equal, or above 100, takes a reporting callee and
//! returns its result. Otherwise the byte is stored and
//! five slots at block + 3*i are scanned: each slot's
//! halfword becomes the running result; a 0xFFFF halfword
//! or a zero byte at slot + 2 skips the slot; otherwise a
//! per-slot callee runs (its third argument is the value
//! word on the first taken slot, 4 afterwards), the slot
//! halfword is reloaded (kept from the C, whose reload is
//! observable), and a reporting callee's result becomes the
//! running result. The last result is returned. The fourth
//! argument is unused. The slot halfwords sit at
//! alternating alignment in the original, whose loads are
//! plain volatile halfword dereferences; read_unaligned is
//! used here (same memory effect; the harness observes
//! memory, not access granularity).

#![no_std]

extern "C" {
    fn ext_0820c358(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08266534(mode: u32, word1: u32, value_word: u32, _unused3: u32) -> u32 {
    const BLOCK: u32 = 0x1424050A;
    if mode != 4 || word1 != 0 {
        return mode;
    }
    // Volatile read of the stored byte: the unsafe
    // boundary, as in the C.
    let current = unsafe { core::ptr::read_volatile((BLOCK + 15) as *const u8) } as u32;
    let value = value_word & 0xFF;
    if value == current || value > 100 {
        // FFI reporting call: the unsafe boundary. The
        // chain binds each ext_ name to the stock callee.
        return unsafe { ext_08309e10(0x08339008, 0x060C294D, 2, current) };
    }
    // Volatile store of the new byte: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile((BLOCK + 15) as *mut u8, value as u8);
    }
    let mut result = mode;
    let mut third_arg = value_word;
    for i in 0..5u32 {
        let slot = BLOCK.wrapping_add(3u32.wrapping_mul(i));
        // Unaligned volatile slot-halfword read: the unsafe
        // boundary.
        let half = unsafe { core::ptr::read_unaligned(slot as *const u16) } as u32;
        result = half;
        if half == 0xFFFF {
            continue;
        }
        // Volatile read of the slot's flag byte: the unsafe
        // boundary.
        let flag = unsafe { core::ptr::read_volatile((slot + 2) as *const u8) } as u32;
        if flag == 0 {
            continue;
        }
        // FFI per-slot call, the kept reload, and the
        // reporting call: the unsafe boundary.
        result = unsafe {
            ext_0820c358(half, value, third_arg, flag);
            let _ = core::ptr::read_unaligned(slot as *const u16);
            ext_08309260(0x08339008, 0x060C2997, 4, i)
        };
        third_arg = 4;
    }
    result
}
