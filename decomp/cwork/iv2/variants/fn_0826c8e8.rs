//! S865 stock function at 0x0826c8e8 — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ
//! readability rewrite in `src/app/0826/app_fn_0826c8e8.c`.
//!
//! Naming: no descriptive entry name — the function's
//! domain role is not legible from its source (an earlier
//! descriptive name rested on a misread source and was
//! withdrawn; see RESULTS-IR §5).
//!
//! What it does (traced from the body): after a setup
//! callee forwarded all four arguments and a reporting
//! callee, it reads the mode word at 0x1424142C. Mode 2
//! takes the main path only when the packet's first
//! halfword is 0x0C03; other modes take it when the mode
//! word is nonzero. Off the main path, the packet halfword
//! goes to a log callee and its result is forwarded to a
//! close callee, whose result is returned. On the main
//! path it builds a 20-byte local block (volatile-zeroed):
//! the four arguments as words at +0..+12, the packet's
//! first two bytes combined as a halfword over +8, the
//! byte at packet + 2 at +10, and the unaligned word
//! packet + 3 at +11 (plain stores, as in the C); a worker
//! callee runs on block + 8 and its result is forwarded to
//! the close callee and returned.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0826c8e8(pkt: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    // FFI setup and reporting calls: the unsafe boundary,
    // as in the C. The chain binds each ext_ name to the
    // stock callee. The buffer accesses below are plain in
    // the original; the word store at block + 11 is
    // unaligned there and uses write_unaligned here (same
    // memory effect).
    unsafe {
        ext_082832d0(pkt, word1, word2, word3);
        ext_081fc2e4(0x0830F7B1, 0x06042624, 0, word3);
    }
    // Volatile read of the fixed mode word: the unsafe
    // boundary.
    let mode = unsafe { core::ptr::read_volatile(0x1424142C as *const u32) };
    let main_path = if mode == 2 {
        // Volatile read of the packet's head halfword: the
        // unsafe boundary.
        unsafe { core::ptr::read_volatile(pkt as *const u16) == 0x0C03 }
    } else {
        mode != 0
    };
    if !main_path {
        // Volatile head read and the log/close calls: the
        // unsafe boundary.
        return unsafe {
            let head = core::ptr::read_volatile(pkt as *const u16) as u32;
            let logged = ext_081fc33c(0x0830F7B1, 0x060425DF, 2, head);
            ext_082832ec(logged, 0x060425DF, 2, head)
        };
    }
    // Volatile reads of the packet's first three bytes:
    // the unsafe boundary.
    let (byte1, byte0, byte2) = unsafe {
        (
            core::ptr::read_volatile((pkt + 1) as *const u8) as u32,
            core::ptr::read_volatile(pkt as *const u8) as u32,
            core::ptr::read_volatile((pkt + 2) as *const u8) as u32,
        )
    };
    let combined = byte0 | (byte1 << 8);
    let tail_ptr = pkt.wrapping_add(3);
    // The C's 20-byte local block.
    let mut abuf = core::mem::MaybeUninit::<[u32; 5]>::uninit();
    let buf_ptr = abuf.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the block and its plain field
    // stores (plain in the C), in the C's order: the unsafe
    // boundary.
    unsafe {
        let mut zp = buf_ptr;
        while zp < buf_ptr.add(20) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write(buf_ptr as *mut u32, pkt);
        core::ptr::write(buf_ptr.add(4) as *mut u32, word1);
        core::ptr::write(buf_ptr.add(8) as *mut u32, word2);
        core::ptr::write(buf_ptr.add(12) as *mut u32, word3);
        core::ptr::write(buf_ptr.add(8) as *mut u16, combined as u16);
        core::ptr::write(buf_ptr.add(10) as *mut u8, byte2 as u8);
        core::ptr::write_unaligned(buf_ptr.add(11) as *mut u32, tail_ptr);
    }
    let buf_addr = buf_ptr as u32;
    // FFI worker and close calls: the unsafe boundary.
    unsafe {
        let produced = ext_0826bfb0(buf_addr.wrapping_add(8), 0, 0, byte2);
        ext_082832ec(produced, 0, 0, byte2)
    }
}
