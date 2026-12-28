//! S865 stock function at 0x0827d4c0 — Rust port (Task IR)
//! of the Task IJ2 readability rewrite in
//! `src/app/0827/app_fn_0827d4c0.c`, restated to the
//! Task IX idiom standard v2: the shipped port's single
//! function-wide unsafe block becomes scoped volatile
//! helpers with all control flow in safe code, register
//! names become flow names, and the frame zeroing is a
//! range loop. Field loads through self_ptr are reloaded
//! at exactly the points the C reloads them. Behaviour
//! transcribed statement by statement from the shipped
//! port; proof is the fw-opt adjudication of this source
//! through fw_opt_driver_rs.py (see RESULTS-IX /
//! adjudication-ix.json).

#![no_std]

extern "C" {
    fn ext_0827c2b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281af0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281b34(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281b4c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082824b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// The callee family's error result.
const ERR_F2: u32 = 0x03FFFFF2;
const SELF_WORD_52: u32 = 52;
const SELF_WORD_56: u32 = 56;
const SELF_HALF_70: u32 = 70;

#[inline(always)]
fn vread8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn vread16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn vread32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn vwrite8(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value as u8) }
}

#[inline(always)]
fn vwrite32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

// The C's always_inline helper, kept as a helper under
// the same always_inline discipline (the orphan-section
// tripwire in the chain refuses a surviving out-of-line
// copy).
#[inline(always)]
fn b34pair(self_ptr: u32, cursor: u32, remaining: u32, arg2: u32, span: u32) {
    let head = vread32(self_ptr + SELF_WORD_52);
    unsafe {
        ext_08281b34(head.wrapping_sub(4), remaining, arg2, span);
    }
    let head2 = vread32(self_ptr + SELF_WORD_52);
    unsafe {
        ext_08281b34(
            head2.wrapping_sub(6),
            cursor.wrapping_sub(head) & 0xFFFF,
            arg2,
            span,
        );
    }
}

#[no_mangle]
pub extern "C" fn fn_0827d4c0(self_ptr: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's frame is a static _frame[2048]; the port
    // uses the pilot's stack frame ([u32; 512] here,
    // first 1024 bytes zeroed) — the chain relativises
    // frame addresses, as for every other frame port.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let fp = frame.as_mut_ptr() as *mut u8;
    let fp_addr = fp as u32;
    unsafe {
        for off in 0..1024usize {
            core::ptr::write_volatile(fp.add(off), 0);
        }
    }
    let mut arg1 = a1;
    let mut arg2 = a2;
    let mut arg3 = a3;
    let pending = vread32(self_ptr + SELF_WORD_56);
    if pending != 0 {
        let flag = if vread8(pending - 2) != 0 { 1u32 } else { 0u32 };
        vwrite8(fp_addr + 988, flag);
        let span = unsafe { ext_08281b4c(pending.wrapping_sub(4), arg1, arg2, flag) };
        vwrite32(fp_addr + 984, span);
        vwrite32(fp_addr + 980, vread32(self_ptr + SELF_WORD_56));
        let res = unsafe {
            ext_0827c2b0(
                self_ptr,
                0x36,
                fp_addr + 980,
                vread32(self_ptr + SELF_WORD_56),
            )
        };
        if res == ERR_F2 {
            return res;
        }
        if res != 0 {
            unsafe {
                ext_082824b0(
                    0,
                    vread32(self_ptr + SELF_WORD_56).wrapping_sub(0x1C),
                    0x0832CCED,
                    0x314,
                );
            }
            arg1 = vread32(self_ptr + SELF_WORD_56).wrapping_sub(0x1C);
            arg2 = 0x0832CCED;
        } else {
            arg1 = 0x36;
            arg2 = fp_addr + 980;
        }
        arg3 = 0;
        vwrite32(self_ptr + SELF_WORD_56, 0);
    }
    let head = vread32(self_ptr + SELF_WORD_52);
    if head == 0 {
        return head;
    }
    let mut remaining = unsafe { ext_08281b4c(head.wrapping_sub(4), arg1, arg2, arg3) };
    let head2 = vread32(self_ptr + SELF_WORD_52);
    let span2 = unsafe { ext_08281b4c(head2.wrapping_sub(6), arg1, arg2, arg3) };
    let mut cursor = head2.wrapping_add(span2);
    loop {
        if remaining == 0 {
            unsafe {
                ext_082824b0(
                    remaining,
                    vread32(self_ptr + SELF_WORD_52).wrapping_sub(0x1C),
                    0x0832CCED,
                    0x358,
                );
            }
            vwrite32(self_ptr + SELF_WORD_52, remaining);
            return remaining;
        }
        let limit = vread16(self_ptr + SELF_HALF_70);
        let span = remaining.wrapping_add(4);
        let (len, mode) = if limit >= span {
            (remaining, 2u32)
        } else {
            (limit.wrapping_sub(4) & 0xFFFF, 3u32)
        };
        let alloc = unsafe { ext_08281af0(0, len.wrapping_add(9), arg2, span) };
        let payload = alloc.wrapping_add(9);
        if alloc == 0 {
            b34pair(self_ptr, cursor, remaining, arg2, span);
            return ERR_F2;
        }
        unsafe {
            ext_08309de0(payload, cursor, len, span);
        }
        vwrite8(alloc + 8, mode);
        let flag_byte = vread8(vread32(self_ptr + SELF_WORD_52) - 2);
        vwrite8(alloc + 7, flag_byte);
        unsafe {
            ext_08281b34(alloc.wrapping_add(5), len, len, flag_byte);
        }
        vwrite32(fp_addr + 980, payload);
        vwrite32(fp_addr + 984, len);
        let flag_byte2 = vread8(vread32(self_ptr + SELF_WORD_52) - 2);
        let flag2 = if flag_byte2 != 0 { 1u32 } else { 0u32 };
        vwrite8(fp_addr + 988, flag2);
        let res2 = unsafe { ext_0827c2b0(self_ptr, 0x36, fp_addr + 980, flag2) };
        let diff = remaining.wrapping_sub(len) & 0xFFFF;
        remaining = diff;
        cursor = cursor.wrapping_add(len);
        let saved = res2;
        arg2 = fp_addr + 980;
        if res2 == 0 {
            continue;
        }
        if res2 == ERR_F2 {
            vwrite32(self_ptr + SELF_WORD_56, payload);
            b34pair(self_ptr, cursor, diff, arg2, flag2);
            return saved;
        }
        unsafe {
            ext_082824b0(0, alloc.wrapping_sub(0x13), 0x0832CCED, 0x34F);
            ext_082824b0(
                0,
                vread32(self_ptr + SELF_WORD_52).wrapping_sub(0x1C),
                0x0832CCED,
                0x350,
            );
        }
        vwrite32(self_ptr + SELF_WORD_52, 0);
        return saved;
    }
}
