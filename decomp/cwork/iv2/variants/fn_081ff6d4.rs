//! S865 stock function at 0x081ff6d4 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ3
//! readability rewrite in `src/app/081f/app_fn_081ff6d4.c`.
//!
//! What it does (traced from the body): walks a linked list
//! whose head pointer is the word at 0x14231F50. A null
//! head takes a reporting call and returns 0. Otherwise,
//! after a second reporting call, it iterates the nodes
//! (next pointer at node + 0, payload at node + 0xC): when
//! the first argument is nonzero, a filter callee may veto
//! the node; unvetoed nodes are built into the record at
//! frame + 988 of its 2048-byte frame (first 1024 bytes
//! zeroed, header word 0xFFFFFFFF at frame + 996) by two
//! callees. It returns 0. Arguments 1 and 2 are unused;
//! the fourth is the reporting context.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081ff3cc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn write_frame_word(frame: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_081ff6d4(filter: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the walk builds its small
    // record at frame + 984 and passes frame + 988 to the
    // callees, exactly as in the C.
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
    let head = read_word(0x14231F50);
    if head == 0 {
        unsafe { ext_08309260(0x08338C50, 0x0605FDF8, 0, ctx) };
        return 0;
    }
    unsafe { ext_08309260(0x08338C50, 0x0605FE39, 0, ctx) };
    let mut node = read_word(head.wrapping_add(8));
    while node != 0 {
        let payload = node.wrapping_add(0x0C);
        let mut build = true;
        if filter != 0 {
            let veto = unsafe { ext_0820c214(payload, filter, 6, head) };
            if veto != 0 {
                build = false;
            }
        }
        if build {
            let rec = frame_addr.wrapping_add(988);
            unsafe { ext_0820c1e6(rec, payload, 6, head) };
            write_frame_word(frame_ptr, 996, 0xFFFFFFFF);
            unsafe { ext_081ff3cc(rec, payload, 6, head) };
        }
        node = read_word(node);
    }
    0
}
