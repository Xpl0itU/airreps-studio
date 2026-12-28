//! S865 stock function at 0x081e4fc8 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081e4fc8.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! the frame zeroing as one scoped block, the frame's
//! plain word stores through the initialised reference,
//! FFI calls in their own scoped blocks).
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

/// Status register base.
const BASE: u32 = 0x04024404;
/// The log callee's context and name-table base.
const LOGF: u32 = 0x08339318;
const NAMES: u32 = 0x0601A37E;
// Frame offsets: the three parked words (+992..+1000,
// word indices 248..250) and the overwritten word.
const WORD0_IDX: usize = 248;
const WORD1_IDX: usize = 249;
const WORD2_IDX: usize = 250;
const WORD1_OFF: u32 = 996;
/// Only the first 1024 bytes of the frame are zeroed,
/// as in the C.
const ZERO_LEN: usize = 1024;

/// Volatile word read at a raw address (the status
/// register).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// One status bit: the status byte is reloaded for
/// each bit, as the C performs it.
#[inline(always)]
fn status_bit(shift: u32) -> u32 {
    (unsafe { core::ptr::read_volatile(BASE as *const u8) } as u32 >> shift) & 1
}

/// Volatile word store at a raw address (the frame's
/// overwritten word).
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn report_status_bits__081e4fc8(word0: u32, word1: u32, word2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]).
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(ZERO_LEN) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    // The frame is initialised past this point; its
    // plain stores go through the reference.
    let frame_ref = unsafe { frame.assume_init_mut() };
    frame_ref[WORD0_IDX] = word0;
    frame_ref[WORD1_IDX] = word1;
    frame_ref[WORD2_IDX] = word2;
    let frame_addr = bp as u32;
    write_u32(frame_addr.wrapping_add(WORD1_OFF), 4);
    let status_word = read_u32(BASE);
    // FFI calls: each is its own scoped block.
    unsafe { ext_08309260(LOGF, NAMES, 1, status_word) };
    let result = unsafe { ext_081e63e0(0x0000F080, BASE, frame_addr.wrapping_add(WORD1_OFF), status_word) };
    // One log call per status bit; the status byte is
    // reloaded for each, as the C performs it.
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0x2C), 1, status_bit(0)) };
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0x59), 1, status_bit(1)) };
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0x8D), 1, status_bit(2)) };
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0xC3), 1, status_bit(3)) };
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0xF2), 1, status_bit(4)) };
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0x124), 1, status_bit(5)) };
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0x151), 1, status_bit(6)) };
    let bit7 = (unsafe { core::ptr::read_volatile((BASE + 1) as *const u8) } as u32) & 1;
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0x17C), 1, bit7) };
    let status_again = read_u32(BASE);
    unsafe { ext_08309260(LOGF, NAMES.wrapping_add(0x1AD), 1, status_again) };
    result
}
