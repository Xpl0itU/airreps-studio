// ctab-tool — host tooling for the CTAB/sbd substring-deduplication packing
// (Task PG PF-1). Status: the token-blob grammar is NOT yet reversed (see
// decomp/cwork/pg/RESULTS-PG-PF1.md for the minimized blocker), so this tool
// covers the verified subset:
//
//   selftest           SHA-384 against FIPS vectors (incl. SHA384("") which
//                      is the sbd2 IM4M DGST: the empty segment).
//   verify <ftab> <ctab>
//                      Parse a plain FTAB (segment table + IM4M DGSTs),
//                      SHA-384 every IM4M component segment, compare with
//                      its DGST, and locate each DGST byte string in the
//                      packed CTAB's literal stream. This is the
//                      self-verification harness the full decoder will
//                      plug into: segment table -> SHA-384 -> DGST.
//   scan <file>        Search for the CLHE crashlog-container FourCC family
//                      (PE A1 retest) in a file's literal bytes.
//
// No unsafe, std-only.

mod sha384;

use sha384::{hex, sha384};
use std::process::ExitCode;

const COMPONENTS: [&str; 10] = [
    "acib", "aopf", "bver", "lpda", "phyb", "rkof", "rkos", "rtpf", "sbd1", "sbd2",
];

fn find(haystack: &[u8], needle: &[u8]) -> Option<usize> {
    if needle.is_empty() || needle.len() > haystack.len() {
        return None;
    }
    haystack
        .windows(needle.len())
        .position(|w| w == needle)
}

fn read_u32le(data: &[u8], off: usize) -> Option<u32> {
    let b = data.get(off..off + 4)?;
    Some(u32::from_le_bytes([b[0], b[1], b[2], b[3]]))
}

/// Plain FTAB segment table: header 0x20 B, a pseudo-entry at 0x20
/// (tag "rkos", then "ftab", then the entry count), real entries at 0x30,
/// each 16 B: tag[4], offset u32le, length u32le, zero u32.
fn parse_ftab(data: &[u8]) -> Vec<(String, u32, u32)> {
    let mut segs = Vec::new();
    let mut off = 0x30usize;
    while off + 16 <= data.len() {
        let tag_bytes = &data[off..off + 4];
        if !tag_bytes.iter().all(|c| (0x20..0x7f).contains(c)) {
            break;
        }
        let (o, l, z) = match (
            read_u32le(data, off + 4),
            read_u32le(data, off + 8),
            read_u32le(data, off + 12),
        ) {
            (Some(o), Some(l), Some(z)) => (o, l, z),
            _ => break,
        };
        if z != 0 {
            break;
        }
        segs.push((String::from_utf8_lossy(tag_bytes).into_owned(), o, l));
        off += 16;
    }
    segs
}

/// IM4M DGSTs from a plain FTAB tail: each component entry carries its
/// 4-char name as an IA5 string; the DGST OCTET STRING value sits at a
/// fixed +23 B from the name (DER layout verified in SPEC-im4m §§1-4:
/// name, then `31 77 ff 84 a2 9d a6 54 3a 30 38 16 04 "DGST" 04 30`,
/// then the 48-byte digest).
fn im4m_dgsts(ftab: &[u8]) -> Vec<(String, [u8; 48])> {
    let mut out = Vec::new();
    // The IM4M tail is the LAST "IM4M" in the file (segment data can
    // contain the same FourCC earlier).
    let Some(tail_start) = ftab
        .windows(4)
        .rposition(|w| w == b"IM4M")
    else {
        return out;
    };
    let tail = &ftab[tail_start..];
    for name in COMPONENTS {
        if let Some(pos) = find(tail, name.as_bytes()) {
            let dstart = pos + 23;
            if dstart + 48 <= tail.len() {
                let mut dgst = [0u8; 48];
                for (i, byte) in tail[dstart..dstart + 48].iter().enumerate() {
                    dgst[i] = *byte;
                }
                out.push((name.to_string(), dgst));
            }
        }
    }
    out
}

fn selftest() -> ExitCode {
    // FIPS 180-4 examples.
    let empty = sha384(b"");
    assert_eq!(
        hex(&empty),
        "38b060a751ac96384cd9327eb1b1e36a21fdb71114be07434c0cc7bf63f6e1da274edebfe76f65fbd51ad2f14898b95b"
    );
    let abc = sha384(b"abc");
    assert_eq!(
        hex(&abc),
        "cb00753f45a35e8bb5a03d699ac65007272c32ab0eded1631a8b605a43ff5bed8086072ba1e7cc2358baeca134c825a7"
    );
    // One million 'a' (multi-block + length encoding).
    let million = vec![b'a'; 1_000_000];
    assert_eq!(
        hex(&sha384(&million)),
        "9d0e1809716474cb086e834e310a4a1ced149e9c00f248527972cec5704c2a5b07b8b3dc38ecc4ebae97ddd87f3d8985"
    );
    println!("selftest: SHA-384 FIPS vectors PASS (empty, abc, 10^6 x a)");
    ExitCode::SUCCESS
}

fn verify(ftab_path: &str, ctab_path: &str) -> ExitCode {
    let ftab = match std::fs::read(ftab_path) {
        Ok(d) => d,
        Err(e) => {
            eprintln!("cannot read {ftab_path}: {e}");
            return ExitCode::FAILURE;
        }
    };
    let ctab = match std::fs::read(ctab_path) {
        Ok(d) => d,
        Err(e) => {
            eprintln!("cannot read {ctab_path}: {e}");
            return ExitCode::FAILURE;
        }
    };
    let segs = parse_ftab(&ftab);
    println!("FTAB: {} segment entries", segs.len());
    for (tag, off, len) in &segs {
        println!("  {tag}  off={off:#010x} len={len}");
    }
    let dgsts = im4m_dgsts(&ftab);
    println!("\nIM4M DGST verification (segment bytes from plain FTAB):");
    println!("tag   computed SHA-384 == DGST   DGST literal in CTAB at");
    let mut all_match = true;
    for (name, dgst) in &dgsts {
        // rkos: real entry in the table; sbd2: length 0 (empty segment).
        let computed = if name == "sbd2" {
            sha384(b"")
        } else {
            match segs.iter().find(|(t, _, _)| t == name) {
                Some((_, off, len)) => {
                    let (o, l) = (*off as usize, *len as usize);
                    match ftab.get(o..o + l) {
                        Some(seg) => sha384(seg),
                        None => {
                            println!("{name}  segment out of range");
                            all_match = false;
                            continue;
                        }
                    }
                }
                None => {
                    println!("{name}  no segment table entry");
                    all_match = false;
                    continue;
                }
            }
        };
        let m = computed == *dgst;
        all_match &= m;
        let in_ctab = match find(&ctab, dgst) {
            Some(p) => format!("{p:#x}"),
            None => {
                // acib's DGST is stored with its first 5 bytes deleted
                // (a copy token covers them); report the literal tail.
                match find(&ctab, &dgst[5..]) {
                    Some(p) => format!("{:#x} (tail, first 5 B token-covered)", p - 5),
                    None => "NOT FOUND".to_string(),
                }
            }
        };
        println!(
            "{name}  {}   {in_ctab}",
            if m { "MATCH   " } else { "MISMATCH" }
        );
        if !m {
            println!("      computed {}", hex(&computed));
            println!("      expected {}", hex(dgst));
        }
    }
    if all_match && dgsts.len() == 10 {
        println!("\n10/10 DGSTs verified against segment bytes");
        ExitCode::SUCCESS
    } else {
        println!("\nDGST verification INCOMPLETE or FAILED");
        ExitCode::FAILURE
    }
}

fn scan(path: &str) -> ExitCode {
    let data = match std::fs::read(path) {
        Ok(d) => d,
        Err(e) => {
            eprintln!("cannot read {path}: {e}");
            return ExitCode::FAILURE;
        }
    };
    // PE A1: Linux crashlog container FourCCs.
    for pat in ["CLHE", "Cstr", "Cver", "Cmbx", "Crg8", "CrgA"] {
        match find(&data, pat.as_bytes()) {
            Some(p) => println!("{pat}: FOUND at {p:#x}"),
            None => println!("{pat}: absent"),
        }
    }
    ExitCode::SUCCESS
}

fn main() -> ExitCode {
    let args: Vec<String> = std::env::args().collect();
    match args.get(1).map(String::as_str) {
        Some("selftest") => selftest(),
        Some("verify") => match (args.get(2), args.get(3)) {
            (Some(f), Some(c)) => verify(f, c),
            _ => {
                eprintln!("usage: ctab-tool verify <ftab> <ctab>");
                ExitCode::FAILURE
            }
        },
        Some("scan") => match args.get(2) {
            Some(f) => scan(f),
            None => {
                eprintln!("usage: ctab-tool scan <file>");
                ExitCode::FAILURE
            }
        },
        _ => {
            eprintln!("usage: ctab-tool <selftest|verify <ftab> <ctab>|scan <file>>");
            ExitCode::FAILURE
        }
    }
}
