//! S865 stock function at 0x08201074 — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ3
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

extern "C" {
    fn ext_081ff8f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0821f59c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08221b84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08201074(count: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    const BLOCK: u32 = 0x14231F4C;
    // The C's _frame[2048] stack area ([u32; 512] here),
    // first 1024 bytes zeroed with the C's volatile loop;
    // every access below is a raw-pointer access, exactly
    // as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the frame's first 1024 bytes,
    // the chain's frame model: the unsafe boundary.
    unsafe {
        let mut p = frame_ptr;
        while p < frame_ptr.add(1024) {
            core::ptr::write_volatile(p, 0);
            p = p.add(1);
        }
    }
    // FFI first call: the unsafe boundary. The chain binds
    // each ext_ name to the stock callee.
    let first = unsafe { ext_08221b84(count, word1, word2, word3) };
    // Volatile frame seeding from the two fixed blocks, in
    // the C's order: the unsafe boundary.
    unsafe {
        let head = core::ptr::read_volatile(BLOCK as *const u32);
        let byte1 = core::ptr::read_volatile((head + 1) as *const u8) as u32;
        core::ptr::write_volatile(frame_ptr.add(980) as *mut u32, count);
        core::ptr::write_volatile(frame_ptr.add(984) as *mut u32, byte1);
        let head2 = core::ptr::read_volatile(0x14231F50 as *const u32);
        let byte0 = core::ptr::read_volatile(head2 as *const u8) as u32;
        core::ptr::write_volatile(frame_ptr.add(976) as *mut u32, byte0);
    }
    // FFI log call: the unsafe boundary.
    let mut result = unsafe { ext_08309260(0x08338C50, 0x060610CD, 4, first) };
    if count > 3 {
        return result;
    }
    // Volatile clears of the frame record's tail words:
    // the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(frame_ptr.add(996) as *mut u32, 0);
        core::ptr::write_volatile(frame_ptr.add(1000) as *mut u32, 0);
        core::ptr::write_volatile(frame_ptr.add(1004) as *mut u32, 0);
    }
    let limit = count.wrapping_add(1);
    let mut counter: u32 = 1;
    let mut flow_arg = count.wrapping_sub(3);
    while counter != limit {
        // FFI per-item call: the unsafe boundary.
        let item = unsafe { ext_0821f59c(counter, 0x060610CD, 4, flow_arg) };
        if item == 0 {
            return 0;
        }
        let record = (frame_ptr as u32).wrapping_add(976);
        // FFI build call, the masked-word derivation from
        // the fixed block, and the per-item tail call: the
        // unsafe boundary.
        let masked = unsafe {
            ext_0820c1e6(record.wrapping_add(0x14), item, 6, flow_arg);
            let head = core::ptr::read_volatile(BLOCK as *const u32);
            let word8 = core::ptr::read_volatile((head + 8) as *const u32);
            let masked = word8 & !0x100;
            core::ptr::write_volatile(frame_ptr.add(1004) as *mut u32, masked);
            masked
        };
        counter = counter.wrapping_add(1);
        // FFI per-item tail call: the unsafe boundary.
        result = unsafe { ext_081ff8f0(record.wrapping_add(0x14), item, 6, masked) };
        flow_arg = masked;
    }
    result
}
