//! S865 stock function at 0x0826c8e8 — Rust port (Task IR),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ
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
//! byte at packet + 2 at +10, and the packet address + 3
//! as an unaligned word at +11 (plain stores, as in the C;
//! the word is stored by byte reconstruction per the v2
//! standard); a worker callee runs on block + 8 and its
//! result is forwarded to the close callee and returned.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826bfb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn fn_0826c8e8(pkt: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    unsafe {
        ext_082832d0(pkt, word1, word2, word3);
        ext_081fc2e4(0x0830F7B1, 0x06042624, 0, word3);
    }
    let mode = read_word(0x1424142C);
    let main_path = if mode == 2 {
        read_halfword(pkt) == 0x0C03
    } else {
        mode != 0
    };
    if !main_path {
        let head = read_halfword(pkt) as u32;
        let logged = unsafe { ext_081fc33c(0x0830F7B1, 0x060425DF, 2, head) };
        return unsafe { ext_082832ec(logged, 0x060425DF, 2, head) };
    }
    let byte1 = read_byte(pkt.wrapping_add(1));
    let byte0 = read_byte(pkt);
    let byte2 = read_byte(pkt.wrapping_add(2));
    let combined = byte0 | (byte1 << 8);
    let tail_ptr = pkt.wrapping_add(3);
    // The C's 20-byte local block.
    let mut abuf = core::mem::MaybeUninit::<[u32; 5]>::uninit();
    let buf_ptr = abuf.as_mut_ptr() as *mut u8;
    // Buffer zeroing: one scoped block for the compound
    // raw operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut zp = buf_ptr;
        while zp < buf_ptr.add(20) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    // Plain field stores into the block (plain in the C),
    // in the C's order; the unaligned word at +11 goes
    // through its little-endian bytes, per the v2
    // standard's byte-reconstruction form.
    unsafe {
        core::ptr::write(buf_ptr as *mut u32, pkt);
        core::ptr::write(buf_ptr.add(4) as *mut u32, word1);
        core::ptr::write(buf_ptr.add(8) as *mut u32, word2);
        core::ptr::write(buf_ptr.add(12) as *mut u32, word3);
        core::ptr::write(buf_ptr.add(8) as *mut u16, combined as u16);
        core::ptr::write(buf_ptr.add(10), byte2 as u8);
        let tail_bytes = tail_ptr.to_le_bytes();
        core::ptr::write(buf_ptr.add(11), tail_bytes[0]);
        core::ptr::write(buf_ptr.add(12), tail_bytes[1]);
        core::ptr::write(buf_ptr.add(13), tail_bytes[2]);
        core::ptr::write(buf_ptr.add(14), tail_bytes[3]);
    }
    let buf_addr = buf_ptr as u32;
    let produced = unsafe { ext_0826bfb0(buf_addr.wrapping_add(8), 0, 0, byte2) };
    unsafe { ext_082832ec(produced, 0, 0, byte2) }
}
