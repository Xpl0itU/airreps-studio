//! S865 stock function at 0x081ed7f0 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/081e/app_fn_081ed7f0.c`. Rewritten to idiom
//! standard v2 under Task IV3 (scoped frame helpers with
//! named offsets, the frame zeroing as one scoped block).
//!
//! What it does (traced from the body; the port's original
//! name evidence): copies five words from the constant
//! table at 0x0830A508 into the frame record at frame +
//! 988, validates through the check helper (a non-zero
//! result diverts to the report helper, whose result is
//! returned), then passes the record through the two
//! submit helpers and finishes with a notification
//! carrying the word the second submit parked at frame +
//! 980. No argument is used.

#![no_std]

extern "C" {
    fn ext_081f4500(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f4838(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fa474(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fd440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Constant source table.
const TABLE: u32 = 0x0830A508;
// Frame offsets: the record at +988, the parked word
// at +980 (the chain's frame model, so the names stay
// mechanical).
const RECORD_OFF_988: usize = 988;
const PARKED_OFF_980: usize = 980;

/// Volatile word read at a raw address (the constant
/// table or the frame, both raw).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile word read from the frame at `off`.
#[inline(always)]
fn frame_read_u32(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off) as *const u32) }
}

/// Volatile word store into the frame at `off`.
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn copy_table_to_record__081ed7f0(_unused0: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 988
    // is passed to two callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    let record = frame_addr.wrapping_add(RECORD_OFF_988 as u32);
    for i in 0..4u32 {
        let word = read_u32(TABLE.wrapping_add(i * 4));
        write_u32(record.wrapping_add(i * 4), word);
    }
    let last_word = read_u32(TABLE.wrapping_add(16));
    write_u32(record.wrapping_add(16), last_word);
    let check = unsafe { ext_081fd440(0, 0x9210, 0x081F4941, last_word) };
    if check != 0 {
        return unsafe { ext_08309e10(0x083393DC, 0x06021C4C, 0x01, check) };
    }
    frame_write_u32(bp, PARKED_OFF_980, 0);
    let token = unsafe { ext_081fa474(0x06, record, 0x081F4941, last_word) };
    unsafe { ext_081f4838(token, record, 0x081F4941, last_word) };
    let parked = frame_read_u32(bp, PARKED_OFF_980);
    unsafe { ext_081f4500(0x14230E28, 0x081ED595, parked, parked) }
}
