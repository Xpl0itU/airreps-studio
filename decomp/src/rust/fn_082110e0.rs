//! S865 stock function at 0x082110e0 — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ4
//! readability rewrite in `src/app/0821/app_fn_082110e0.c`.
//!
//! What it does (traced from the body): a lookup callee
//! maps the four arguments to an entry pointer; a null
//! entry or a first argument above 0x0F returns 0. It
//! forwards the entry's word at +164 to a callee, builds a
//! record at frame + 984 of its 2048-byte frame (first
//! 1024 bytes zeroed): the entry + 8 pointer is stored at
//! frame + 988 and the mask (first argument | !0x0F) as a
//! byte at frame + 992. Two callees consume the record (the
//! second reloading the stored pointer), three frame words
//! at +996..+1004 are cleared, a sizing callee runs on the
//! record, and a final pair of callees runs on the record
//! tail at frame + 996 with the size — the last forwarding
//! the entry's word at +4 and the size masked to 16 bits.
//! The full path returns 1.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0820e4b2(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820e5d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820ec04(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210878(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08210eaa(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08212ec4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08288c94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083062e0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn read_frame_word(frame: *mut u8, offset: usize) -> u32 {
    unsafe { core::ptr::read_volatile(frame.add(offset) as *const u32) }
}

#[inline(always)]
fn write_frame_word(frame: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u32, value) }
}

#[inline(always)]
fn write_frame_byte(frame: *mut u8, offset: usize, value: u8) {
    unsafe { core::ptr::write_volatile(frame.add(offset), value) }
}

#[no_mangle]
pub extern "C" fn fn_082110e0(word0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 984 is
    // built in place and frame addresses reach four
    // callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound raw
    // operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = frame_ptr as u32;
    let entry = unsafe { ext_08212ec4(word0, word1, word2, word3) };
    if entry == 0 || word0 > 0x0F {
        return 0;
    }
    let mask = word0 | !0x0F;
    let word164 = read_word(entry.wrapping_add(164));
    unsafe { ext_0820ec04(word164, word0, word2, word3) };
    write_frame_word(frame_ptr, 988, entry.wrapping_add(0x08));
    write_frame_byte(frame_ptr, 992, mask as u8);
    unsafe { ext_08210878(entry.wrapping_add(0x08), word0, word2, mask) };
    let rec_plus8 = frame_addr.wrapping_add(984).wrapping_add(0x08);
    let saved = read_frame_word(frame_ptr, 988);
    unsafe { ext_08210eaa(saved, rec_plus8, 0x01, mask) };
    write_frame_word(frame_ptr, 996, 0);
    write_frame_word(frame_ptr, 1000, 0);
    write_frame_word(frame_ptr, 1004, 0);
    let rec_tail = frame_addr.wrapping_add(984).wrapping_add(0x0C);
    let size = unsafe { ext_0820e5d4(word0, rec_plus8, 0x01, 0) };
    unsafe { ext_083062e0(rec_tail, 0x0C, 0x08310984, size) };
    let produced = unsafe { ext_0820e4b2(rec_tail, 0x0C, 0x08310984, size) };
    let word4 = read_word(entry.wrapping_add(4));
    unsafe { ext_08288c94(word4, rec_tail, produced & 0xFFFF, size) };
    1
}
