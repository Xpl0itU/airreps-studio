#![no_std]
#[no_mangle]
pub extern "C" fn probe_chunks_exact(ptr: u32, n: u32, _a2: u32, _a3: u32) -> u32 {
    let s = unsafe { core::slice::from_raw_parts(ptr as *const u8, n as usize) };
    let mut acc: u32 = 0;
    for c in s.chunks_exact(4) {
        acc = acc.wrapping_add(u32::from_le_bytes([c[0], c[1], c[2], c[3]]));
    }
    acc
}
