//! S865 stock function at 0x0834615c — Rust port (Task IR4,
//! idiom standard v2 rewrite Task IV3), corrected under
//! Task LX (2026-12-28).
//!
//! Defect found by Task LX: the earlier port materialised
//! the chain's 2048-byte frame model as a real local array.
//! In that model the copy source sits in a "stack-argument
//! slot" at frame + 1024 and the descriptor at frame + 880;
//! on a real AAPCS stack those offsets are the function's
//! own frame, displaced 1,048 bytes from the positions the
//! stock code means. The stock disassembly (fv sim header)
//! shows the true ABI: the source pointer is the
//! stack-passed fifth argument (`ldr r4, [sp, #0x90]` after
//! push {r4-r7,lr} / sub sp, #0x7c, i.e. [entry_sp]), and
//! the descriptor is a 7-word struct in the outgoing stack
//! area whose base the consumer (0x083460a8) loads from
//! [sp_at_call]; the consumer reads the data pointer at
//! +0x10, the byte count at +0x14 and a zero field at
//! +0x18, and writes +8/+0xc itself. Task LO's singleton
//! boot convicted the placed port (read of 0xffffffff at
//! cycle 7,069,236); Task LX breakpoint evidence shows the
//! boot calling this function periodically (count 2, real
//! fifth argument 0x02470246) while the port read its
//! source word as 0 from its own frame.
//!
//! This port uses the real ABI: the source arrives as a
//! fifth parameter (read from [entry_sp] by the calling
//! convention, whatever the frame layout), the staged copy
//! and the descriptor are ordinary locals whose addresses
//! are passed by value, and the descriptor base leaves as
//! the consumer's fifth (stack-passed) parameter.
//! Descriptor words 0..3 are uninitialised stack in stock
//! and only ever written, never read, by the consumer;
//! they are zeroed here. The staged buffer is written for
//! exactly `count` words and the consumer reads exactly
//! count << 2 bytes of it (the descriptor byte count), so
//! the unwritten tail is never observed.

#![no_std]

extern "C" {
    fn ext_083460a8(_: u32, _: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Counts above this are returned untouched.
const MAX_COUNT: u32 = 0x14;
/// Descriptor size in words (consumer field offsets
/// +0x10/+0x14/+0x18 are words 4/5/6).
const DESC_WORDS: usize = 7;
const DESC_DATA_WORD: usize = 4;
const DESC_COUNT_WORD: usize = 5;

/// Volatile word read at a raw address (the
/// caller-supplied source is genuinely raw memory).
#[inline(always)]
fn read_u32(addr: *const u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: *mut u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr, value) }
}

#[no_mangle]
pub extern "C" fn stage_frame_copy__0834615c(
    entry_value: u32,
    fwd1: u32,
    fwd2: u32,
    count: u32,
    source: u32,
) -> u32 {
    if count > MAX_COUNT {
        return entry_value;
    }
    // Staging buffer: written for exactly `count` words
    // below; the consumer reads exactly count << 2 bytes
    // through the descriptor, so the MaybeUninit tail is
    // never observed (the initialisation obligation is
    // discharged by the descriptor byte count).
    let mut staged = core::mem::MaybeUninit::<[u32; 0x14]>::uninit();
    let staged_ptr = staged.as_mut_ptr() as *mut u32;
    // The copy extent is the caller's count (bounded by
    // the check above, an unprovable source extent), so
    // the copy walks raw pointers through the scoped
    // helpers, as in the C.
    let src = source as *const u32;
    for i in 0..count as usize {
        let v = read_u32(unsafe { src.add(i) });
        write_u32(unsafe { staged_ptr.add(i) }, v);
    }
    // Descriptor: zeroed with the chain-honest volatile
    // loop, then the three fields the consumer reads.
    let mut desc = core::mem::MaybeUninit::<[u32; DESC_WORDS]>::uninit();
    let desc_ptr = desc.as_mut_ptr() as *mut u32;
    unsafe {
        let mut zp = desc_ptr;
        while zp < desc_ptr.add(DESC_WORDS) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    write_u32(unsafe { desc_ptr.add(DESC_DATA_WORD) }, staged_ptr as u32);
    write_u32(unsafe { desc_ptr.add(DESC_COUNT_WORD) }, count << 2);
    unsafe { ext_083460a8(entry_value, fwd1, 0x11, fwd2, desc_ptr as u32) }
}
