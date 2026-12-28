#![no_std]
#[no_mangle]
pub extern "C" fn probe_le_bytes(ptr: u32, v: u32, _a2: u32, _a3: u32) -> u32 {
    let b = unsafe {
        [
            core::ptr::read_volatile(ptr as *const u8),
            core::ptr::read_volatile((ptr + 1) as *const u8),
            core::ptr::read_volatile((ptr + 2) as *const u8),
            core::ptr::read_volatile((ptr + 3) as *const u8),
        ]
    };
    let w = u32::from_le_bytes(b).wrapping_add(v);
    let out = w.to_le_bytes();
    out[0] as u32 + ((out[3] as u32) << 8)
}
