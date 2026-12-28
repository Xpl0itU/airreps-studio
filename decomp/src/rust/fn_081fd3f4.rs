//! S865 stock function at 0x081fd3f4 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081fd3f4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named frame offsets, the frame zeroing
//! as one scoped block, the FFI call in its own scoped
//! block, control flow in safe code).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the frame record at +984 is rebuilt in place: the old
//! head word from frame + 1008 is saved into it, two link
//! words point at frame + 1012, and the two argument words
//! land at its head; a table word indexed by the first
//! argument from 0x040243C0 then feeds the dispatch
//! callee), but what the record or the table represents
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08267b0a(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Dispatch table base.
const TABLE: u32 = 0x040243C0;
// Frame offsets: the record at +984, its head words,
// the saved old head at +992's neighbour slots, and
// the link target at +1012 (record + 0x24 + 4).
const REC_OFF_984: u32 = 984;
const REC_WORD1_OFF_988: u32 = 988;
const SAVED_OFF_992: u32 = 992;
const LINK_OFF_996: u32 = 996;
const LINK2_OFF_1004: u32 = 1004;
const OLD_HEAD_OFF_1008: u32 = 1008;
const LINK_TARGET_OFF_1012: u32 = 1012;
/// Only the first 1024 bytes of the frame are zeroed,
/// as in the C.
const ZERO_LEN: usize = 1024;

/// Volatile word read at a raw address (the frame and
/// the dispatch table, read through the C's volatile
/// discipline).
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
pub extern "C" fn fn_081fd3f4(table_index: u32, first_word: u32, second_word: u32, _unused3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does. Only the
    // first 1024 bytes of the frame are zeroed, as in
    // the C; the head word is read from +1008, beyond
    // the zeroed half.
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
    let frame_addr = bp as u32;
    let link = frame_addr.wrapping_add(LINK_TARGET_OFF_1012);
    let old_head = read_u32(frame_addr.wrapping_add(OLD_HEAD_OFF_1008));
    write_u32(frame_addr.wrapping_add(LINK2_OFF_1004), link);
    write_u32(frame_addr.wrapping_add(SAVED_OFF_992), old_head);
    write_u32(frame_addr.wrapping_add(LINK_OFF_996), link);
    write_u32(frame_addr.wrapping_add(REC_OFF_984), first_word);
    write_u32(frame_addr.wrapping_add(REC_WORD1_OFF_988), second_word);
    let entry = read_u32(TABLE.wrapping_add(table_index << 2));
    // FFI call: the unsafe boundary.
    unsafe { ext_08267b0a(entry, 0x08329610, 0, 1) }
}
