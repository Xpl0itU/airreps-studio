//! S865 stock function at 0x082434b8 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0824/app_fn_082434b8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named frame offsets, the frame zeroing
//! as one scoped block, FFI calls in their own scoped
//! blocks, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a three-word record is built in the frame from the
//! three argument words and its tail (frame + 1004) is
//! passed to a callee with the first word and the
//! constant 10; a nonzero result returns at once,
//! otherwise the record byte at frame + 1004 is
//! read-modify-written — low three bits replaced by the
//! second word's — and a second callee runs with the
//! same arguments, its result returned), but what the
//! record configures is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08242f58(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08242f66(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Frame offsets of the three record words; the record
// handed to the callees starts at the second word.
const WORD0_OFF_1000: u32 = 1000;
const WORD1_OFF_1004: u32 = 1004;
const WORD2_OFF_1008: u32 = 1008;
/// The callee key argument.
const KEY: u32 = 10;
/// Only the first 1024 bytes of the frame are zeroed,
/// as in the C.
const ZERO_LEN: usize = 1024;

/// Volatile word store at a raw address (the frame is
/// the chain's frame model; its address escapes to the
/// callees).
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile byte read at a raw address.
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_082434b8(first_word: u32, second_word: u32, third_word: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(ZERO_LEN) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    write_u32(frame_addr.wrapping_add(WORD0_OFF_1000), first_word);
    write_u32(frame_addr.wrapping_add(WORD1_OFF_1004), second_word);
    write_u32(frame_addr.wrapping_add(WORD2_OFF_1008), third_word);
    let rec = frame_addr.wrapping_add(WORD1_OFF_1004);
    // FFI call: the unsafe boundary.
    let first_result = unsafe { ext_08242f58(first_word, KEY, rec, 1) };
    if first_result != 0 {
        return first_result;
    }
    let byte = read_u8(frame_addr.wrapping_add(WORD1_OFF_1004));
    let merged = (byte & !7) | (second_word & 7);
    write_u8(frame_addr.wrapping_add(WORD1_OFF_1004), merged as u8);
    // FFI call: the unsafe boundary.
    unsafe { ext_08242f66(first_word, KEY, rec, 1) }
}
