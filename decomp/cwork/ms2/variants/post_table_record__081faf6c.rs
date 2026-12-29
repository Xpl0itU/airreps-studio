//! S865 stock function at 0x081faf6c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081faf6c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers, control flow in safe code).
//!
//! Understanding: full (mechanics) — asks the query
//! callee for a result; if the state word at
//! 0x142313B0 + 16 is already set, returns it directly.
//! Otherwise copies the five-word template record from
//! the constant table at 0x0830A5A0 into the frame and
//! posts it to 0x142313B0 through the submit callee,
//! passing the template's last word along.

#![no_std]

extern "C" {
    fn ext_081fa5d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// State word that says the record was already posted.
const STATE_WORD: u32 = 0x142313C0;
/// Submission target named by the final call.
const TARGET: u32 = 0x142313B0;
/// The five-word template record, in flash.
const TEMPLATE: u32 = 0x0830A5A0;
/// The staged record lives at frame + 988.
const RECORD_OFF: u32 = 988;
/// Template words copied, last word included.
const TEMPLATE_WORDS: u32 = 5;

/// Volatile word read at a raw address (fixed state and
/// the frame model cannot be safe references).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn post_table_record__081faf6c(fwd0: u32, fwd1: u32, fwd2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame: the staged record lives
    // at frame + 988. The frame is part of the chain's
    // frame model, so it stays a raw buffer; only the
    // first 1024 bytes are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp as *mut u32, 0);
            zp = zp.add(4);
        }
    }
    let frame_addr = bp as u32;
    let result = unsafe { ext_081fa5d4(fwd0, fwd1, fwd2, fwd3) };
    if read_u32(STATE_WORD) != 0 {
        return result;
    }
    let rec = frame_addr.wrapping_add(RECORD_OFF);
    let mut last = 0;
    for i in 0..TEMPLATE_WORDS {
        let v = read_u32(TEMPLATE.wrapping_add(i * 4));
        write_u32(rec.wrapping_add(i * 4), v);
        last = v;
    }
    unsafe { ext_08309de0(TARGET, rec, 0x14, last) }
}
