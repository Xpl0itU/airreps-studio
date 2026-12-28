//! S865 stock function at 0x08201074 — Rust port (Task IR),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/0820/app_fn_08201074.c`.
//!
//! What it does (traced from the body): builds a list
//! record in its 2048-byte frame at frame + 976 (first
//! 1024 bytes zeroed). A first callee's result is reported
//! through a log callee; the frame record is seeded from
//! two fixed blocks (the word at 0x14231F4C: its byte at +1
//! goes to frame + 984 and the count to +980; the word at
//! 0x14231F50: its first byte goes to frame + 976). If
//! count > 3 the log result is returned. Otherwise three
//! frame words at +996..+1004 are cleared and a loop runs
//! count times (counter 1..=count): each item callee must
//! return nonzero (else 0); the item is built at
//! frame + 996 by a build callee, the masked word (the
//! fixed block's word at +8 with bit 0x100 cleared) is
//! stored at frame + 1004 and becomes both the running
//! result (via a final per-item callee) and the next
//! iteration's fourth argument — the render's r3 flow,
//! tracked here as flow_arg. Arguments 1..3 are forwarded
//! to the first callee only.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081ff8f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f59c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BLOCK: u32 = 0x14231F4C;
const BLOCK2: u32 = 0x14231F50;

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn write_frame_word(frame: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_08201074(count: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop;
    // every access below is a raw-pointer access, exactly
    // as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound raw
    // operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut p = frame_ptr;
        while p < frame_ptr.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
    }
    let first = unsafe { ext_08221b84(count, word1, word2, word3) };
    // Frame seeding from the two fixed blocks, in the C's
    // order.
    let head = read_word(BLOCK);
    write_frame_word(frame_ptr, 980, count);
    write_frame_word(frame_ptr, 984, read_byte(head.wrapping_add(1)));
    let head2 = read_word(BLOCK2);
    write_frame_word(frame_ptr, 976, read_byte(head2));
    let mut result = unsafe { ext_08309260(0x08338C50, 0x060610CD, 4, first) };
    if count > 3 {
        return result;
    }
    write_frame_word(frame_ptr, 996, 0);
    write_frame_word(frame_ptr, 1000, 0);
    write_frame_word(frame_ptr, 1004, 0);
    let record = (frame_ptr as u32).wrapping_add(976);
    let limit = count.wrapping_add(1);
    let mut counter: u32 = 1;
    let mut flow_arg = count.wrapping_sub(3);
    while counter != limit {
        let item = unsafe { ext_0821f59c(counter, 0x060610CD, 4, flow_arg) };
        if item == 0 {
            return 0;
        }
        unsafe { ext_0820c1e6(record.wrapping_add(0x14), item, 6, flow_arg) };
        let head = read_word(BLOCK);
        let masked = read_word(head.wrapping_add(8)) & !0x100;
        write_frame_word(frame_ptr, 1004, masked);
        counter = counter.wrapping_add(1);
        result = unsafe { ext_081ff8f0(record.wrapping_add(0x14), item, 6, masked) };
        flow_arg = masked;
    }
    result
}
