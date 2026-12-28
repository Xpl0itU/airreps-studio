#![no_std]
#[no_mangle]
pub extern "C" fn probe_iter_adapters(pa: u32, pb: u32, n: u32, _a3: u32) -> u32 {
    let a = unsafe { core::slice::from_raw_parts(pa as *const u8, n as usize) };
    let b = unsafe { core::slice::from_raw_parts(pb as *const u8, n as usize) };
    a.iter()
        .zip(b.iter())
        .map(|(x, y)| (*x as u32).wrapping_add(*y as u32))
        .fold(0u32, |acc, v| acc.wrapping_add(v))
}
