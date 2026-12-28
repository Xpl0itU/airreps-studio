//! S865 stock function at 0x081e95cc — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ
//! readability rewrite in `src/app/081e/app_fn_081e95cc.c`.
//!
//! What it does (traced from the body): a guarded publish
//! into the fixed block at 0x142304A0. The object must be
//! non-null with a nonzero byte at +16 and byte 0x20 at
//! +4 (else 0), and a non-null pointer at +12 (else
//! 0x03FFFFF1). It copies the object's first word into the
//! block via a callee, sets the block byte at +16, copies
//! the pointed-to halfwords at +2 and +0 into block +8 and
//! block +6, runs a worker callee on the object's word and
//! stores its result at block +12. It then builds a 24-byte
//! local buffer (volatile-zeroed; plain stores at +8/+12
//! as in the C, the halfword at block +8 merged at +8) and
//! runs two callees on pointers into it, returning the
//! last one's result. Only the first argument is used.
//! The local buffer's stores at +8/+12 are plain in the C
//! and plain here; its zeroing is volatile in both.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081e9544(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08294370(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const BLOCK: u32 = 0x142304A0;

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
fn read_halfword(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

#[inline(always)]
fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[inline(always)]
fn write_word(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[inline(always)]
fn write_halfword(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_081e95cc(obj: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    if obj == 0 {
        return 0;
    }
    if read_byte(obj.wrapping_add(16)) == 0 {
        return 0;
    }
    if read_byte(obj.wrapping_add(4)) != 0x20 {
        return 0;
    }
    let inner = read_word(obj.wrapping_add(12));
    if inner == 0 {
        return 0x03FFFFF1;
    }
    let head = read_word(obj);
    unsafe { ext_08309de0(BLOCK, head, 6, 0x20) };
    write_byte(BLOCK.wrapping_add(16), 1);
    write_halfword(BLOCK.wrapping_add(8), read_halfword(inner.wrapping_add(2)));
    let half0 = read_halfword(inner) as u32;
    write_halfword(BLOCK.wrapping_add(6), half0 as u16);
    let produced = unsafe { ext_08294370(head, half0 & 0xFF, 6, 1) };
    write_word(BLOCK.wrapping_add(12), produced);
    // The C's 24-byte stack array.
    let mut abuf = core::mem::MaybeUninit::<[u32; 6]>::uninit();
    let buf_ptr = abuf.as_mut_ptr() as *mut u8;
    let block_half8 = read_halfword(BLOCK.wrapping_add(8)) as u32;
    // Buffer zeroing: one scoped block for the compound
    // raw operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut zp = buf_ptr;
        while zp < buf_ptr.add(24) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let buf_addr = buf_ptr as u32;
    // Plain buffer stores (plain in the C): one scoped
    // block for the raw writes, in the C's order.
    unsafe {
        core::ptr::write(buf_ptr.add(8) as *mut u32, 0);
        core::ptr::write(buf_ptr.add(12) as *mut u32, 0);
        core::ptr::write(buf_ptr.add(8) as *mut u16, block_half8 as u16);
    }
    let head = read_word(obj);
    unsafe { ext_08309de0(buf_addr.wrapping_add(10), head, 6, block_half8) };
    unsafe { ext_081e9544(0, buf_addr.wrapping_add(4), 6, block_half8) }
}
