//! S865 stock function at 0x081e4fc8 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081e4fc8.c`.
//!
//! What it does (traced from the body): parks the three
//! argument words in the frame record at +992..+1000,
//! overwrites the second word with 4, logs the status
//! word at 0x04024404, runs the status helper over the
//! record, then logs each of the eight status bits
//! individually (the status byte is reloaded for each, as
//! the C performs it) and the full word once more.
//! Returns the status helper's result.

#![no_std]

extern "C" {
    fn ext_081e63e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn report_status_bits__081e4fc8(word0: u32, word1: u32, word2: u32, _unused3: u32) -> u32 {
    const BASE: u32 = 0x04024404;
    const LOGF: u32 = 0x08339318;
    const NAMES: u32 = 0x0601A37E;
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary
    // (the chain's frame model).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write(bp.add(992) as *mut u32, word0);
        core::ptr::write(bp.add(996) as *mut u32, word1);
        core::ptr::write(bp.add(1000) as *mut u32, word2);
        core::ptr::write_volatile(bp.add(996) as *mut u32, 4);
        let frame_addr = bp as u32;
        let status_word = core::ptr::read_volatile(BASE as *const u32);
        ext_08309260(LOGF, NAMES, 1, status_word);
        let result = ext_081e63e0(0x0000F080, BASE, frame_addr.wrapping_add(996), status_word);
        // One log call per status bit; the status byte is
        // reloaded for each, as the C performs it.
        let bit = |shift: u32| -> u32 {
            (core::ptr::read_volatile(BASE as *const u8) as u32 >> shift) & 1
        };
        ext_08309260(LOGF, NAMES.wrapping_add(0x2C), 1, bit(0));
        ext_08309260(LOGF, NAMES.wrapping_add(0x59), 1, bit(1));
        ext_08309260(LOGF, NAMES.wrapping_add(0x8D), 1, bit(2));
        ext_08309260(LOGF, NAMES.wrapping_add(0xC3), 1, bit(3));
        ext_08309260(LOGF, NAMES.wrapping_add(0xF2), 1, bit(4));
        ext_08309260(LOGF, NAMES.wrapping_add(0x124), 1, bit(5));
        ext_08309260(LOGF, NAMES.wrapping_add(0x151), 1, bit(6));
        let bit7 = core::ptr::read_volatile((BASE + 1) as *const u8) as u32 & 1;
        ext_08309260(LOGF, NAMES.wrapping_add(0x17C), 1, bit7);
        ext_08309260(
            LOGF,
            NAMES.wrapping_add(0x1AD),
            1,
            core::ptr::read_volatile(BASE as *const u32),
        );
        result
    }
}
