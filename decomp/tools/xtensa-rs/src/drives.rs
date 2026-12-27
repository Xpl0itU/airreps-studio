//! Firmware drives for the audio optimisation loop — port of
//! dsp-emu/audio-loop/drive.ts (the pinned recipes of Tasks
//! DH/DJ/DK, unchanged). Every number produced here is
//! ASSUMPTION-TRACK data when assumptions are on: valid for
//! relative benchmarking only, never audit evidence.
//!
//! The TS drive.ts hardcodes the assumption track ON with the
//! defaults; this port takes the assumption set as a parameter so
//! the parity gate can run the identical recipe with the track
//! OFF and with non-default variants. With Some(defaults) the
//! recipe is drive.ts exactly.

use crate::assumptions::Assumptions;
use crate::xtensa::{Core, RunOptions};

#[derive(Clone, Debug)]
pub struct DriveOutcome {
    pub status: String,
    pub return_value: Option<u32>,
    pub instructions: u64,
    pub cycles: u64,
    pub fault_pc: Option<u32>,
    pub fault_addr: Option<u32>,
    pub fault_mnemonic: Option<String>,
}

#[derive(Clone, Debug)]
pub struct StreamInitOutcome {
    pub base: DriveOutcome,
    pub work_buffer_guard: u32,
}

pub struct FirmwareDrives {
    pub boot: DriveOutcome,
    pub anc_init: DriveOutcome,
    pub stream_init: StreamInitOutcome,
    pub peq_handler: DriveOutcome,
    pub anc_gain_handler: DriveOutcome,
    pub process_entry: DriveOutcome,
    /// Per-core full-state digests (see digest.rs): core A
    /// (stream path) and core B (handler path), taken at the end
    /// of each path, after the counts were accumulated.
    pub digest_a: String,
    pub digest_b: String,
    /// Assumption execution counts summed over both cores
    /// (drive.ts's addCounts accumulation).
    pub assumption_exec_counts: crate::xtensa::AssumptionExecCounts,
}

/// Count call-log records in `slice` by target:
/// [total, non-stubbed]. Used for the prof windows' call slices.
fn count_calls(slice: &[crate::xtensa::CallRecord]) -> std::collections::BTreeMap<u32, [u64; 2]> {
    let mut m = std::collections::BTreeMap::new();
    for r in slice {
        let e = m.entry(r.target).or_insert([0, 0]);
        e[0] += 1;
        if !r.stubbed {
            e[1] += 1;
        }
    }
    m
}

fn drive(core: &mut Core, label: &str, entry: u32, args: &[u32], max_instructions: u64) -> DriveOutcome {
    let ins0 = core.instructions;
    let cyc0 = core.cycles;
    let cl0 = core.call_log.len();
    core.prof_begin();
    let opts = RunOptions { max_instructions: Some(max_instructions), ..Default::default() };
    let r = core.call_live(entry, args, &opts);
    core.prof_end(label);
    if core.prof_hist.is_some() {
        let counts = count_calls(&core.call_log[cl0..]);
        core.prof_window_calls.push((label.to_string(), counts));
    }
    let (fp, fa, fm) = if r.status == "fault" {
        match &core.last_fault {
            Some(f) => (Some(f.pc), f.addr, f.mnemonic.clone()),
            None => (None, None, None),
        }
    } else {
        (None, None, None)
    };
    DriveOutcome {
        status: r.status,
        return_value: r.return_value,
        instructions: core.instructions - ins0,
        cycles: core.cycles - cyc0,
        fault_pc: fp,
        fault_addr: fa,
        fault_mnemonic: fm,
    }
}

fn boot_outcome(core: &mut Core) -> DriveOutcome {
    core.prof_begin();
    let r = core.boot(3_000_000);
    core.prof_end("boot");
    if core.prof_hist.is_some() {
        let counts = count_calls(&core.call_log.clone());
        core.prof_window_calls.push(("boot".to_string(), counts));
    }
    let (fp, fa, fm) = if r.status == "fault" {
        match &core.last_fault {
            Some(f) => (Some(f.pc), f.addr, f.mnemonic.clone()),
            None => (None, None, None),
        }
    } else {
        (None, None, None)
    };
    DriveOutcome {
        status: r.status,
        return_value: r.return_value,
        instructions: r.instructions,
        cycles: r.cycles,
        fault_pc: fp,
        fault_addr: fa,
        fault_mnemonic: fm,
    }
}

fn seg_core(segment: &[u8], assumptions: Option<Assumptions>, prof: bool) -> Core {
    let mut core = Core::new(416_000_000, assumptions);
    if prof {
        core.prof_hist = Some(std::collections::HashMap::new());
    }
    core.load_segment(segment);
    core
}

/// Core A: boot, anc_init, the PISPLIT load completion, stream_init.
pub fn stream_path(
    segment: &[u8],
    assumptions: Option<Assumptions>,
    prof: bool,
) -> (DriveOutcome, DriveOutcome, StreamInitOutcome, Core) {
    let mut core = seg_core(segment, assumptions, prof);
    let boot = boot_outcome(&mut core);
    let anc_init = drive(&mut core, "anc_init", 0x0806_5130, &[], 2_000_000);
    drive(&mut core, "preloader", 0x0803_fd50, &[], 20_000_000); // preloader module-table init
    drive(&mut core, "region_reg", 0x0805_9574, &[], 20_000_000); // region registration
    let snap_ar = core.ar_phys;
    let snap_fr = core.fr;
    let snap_br = core.br;
    let snap_sr = core.sr;
    let snap_ur = core.ur;
    let snap_pc = core.pc;
    let snap_loop_armed = core.loop_armed;
    let snap_loop_fall = core.loop_fall_next;
    drive(&mut core, "library_load", 0x0806_7ae0, &[], 100_000_000); // library_load: ends on the cust0 fault, as pinned
    let h = core.mem_read(0x0456_dc80 + 8, 4).expect("drive: H read");
    let qb = 0x0454_5f60u32;
    for i in 0..3u32 {
        let b = qb + i * 0x20;
        let src = core.mem_read(b, 4).expect("drive: QB src");
        let dst = core.mem_read(b + 4, 4).expect("drive: QB dst");
        let len = core.mem_read(b + 8, 4).expect("drive: QB len") & 0x00ff_ffff;
        let mut o = 0u32;
        while o < len {
            let v = core.mem_read(src.wrapping_add(o), 4).expect("drive: copy read");
            core.mem_write(dst.wrapping_add(o), 4, v).expect("drive: copy write");
            o += 4;
        }
    }
    for _ in 0..3 {
        core.call_live(0x0427_c190, &[0x0454_5f40], &RunOptions {
            max_instructions: Some(20_000_000),
            ..Default::default()
        });
    }
    assert!(
        core.mem_read(h.wrapping_add(0x64), 4).expect("drive: status read") == 7,
        "drive: PISPLIT load did not reach status 7"
    );
    core.ar_phys = snap_ar;
    core.fr = snap_fr;
    core.br = snap_br;
    core.sr = snap_sr;
    core.ur = snap_ur;
    core.pc = snap_pc;
    core.loop_armed = snap_loop_armed;
    core.loop_fall_next = snap_loop_fall;
    let si = drive(&mut core, "stream_init", 0x0806_7368, &[], 20_000_000);
    let guard = core.mem_read(0x0456_c9dc, 4).expect("drive: guard read");
    (boot, anc_init, StreamInitOutcome { base: si, work_buffer_guard: guard }, core)
}

/// Core B: boot, anc_init, then the handler/process drives.
pub fn handler_path(
    segment: &[u8],
    assumptions: Option<Assumptions>,
    prof: bool,
) -> (DriveOutcome, DriveOutcome, DriveOutcome, Core) {
    let mut core = seg_core(segment, assumptions, prof);
    boot_outcome(&mut core);
    drive(&mut core, "anc_init", 0x0806_5130, &[], 2_000_000);

    // PEQ handler via its registered thunk, constructed descriptor.
    let desc = 0x0456_2000u32;
    for i in (0..64).step_by(4) {
        core.mem_write(desc + i, 4, 0).expect("drive: DESC clear");
    }
    core.mem_write(desc, 4, 0x0457_3000).expect("drive: DESC+0");
    core.mem_write(desc + 4, 2, 0xe401).expect("drive: DESC+4");
    core.mem_write(desc + 6, 1, 3).expect("drive: DESC+6");
    core.mem_write(desc + 7, 1, 0).expect("drive: DESC+7");
    core.mem_write(desc + 12, 1, 1).expect("drive: DESC+12");
    core.mem_write(desc + 13, 1, 2).expect("drive: DESC+13");
    let peq_handler = drive(&mut core, "peq_handler", 0x0804_4068, &[desc], 5_000_000);

    // ANC gain handler, harness-constructed frame and gain block.
    let gainblk = 0x0457_3000u32;
    for i in (0..12).step_by(4) {
        core.mem_write(gainblk + i, 4, 0).expect("drive: GAINBLK clear");
    }
    let anc_gain_handler = drive(
        &mut core,
        "anc_gain_handler",
        0x0805_d18c,
        &[(0x0d33 << 16) | 0x063f, gainblk],
        2_000_000,
    );

    // Process entry, the pinned labelled constructed ctx.
    let ctx = 0x0456_2800u32;
    for i in (0..256).step_by(4) {
        core.mem_write(ctx + i, 4, 0).expect("drive: CTX clear");
    }
    core.mem_write(ctx + 76, 4, 0x0457_0000).expect("drive: CTX+76");
    core.mem_write(ctx + 80, 4, 0x0457_1000).expect("drive: CTX+80");
    core.mem_write(ctx + 84, 4, 0x0457_2000).expect("drive: CTX+84");
    core.mem_write(ctx + 126, 2, 0).expect("drive: CTX+126");
    let process_entry = drive(&mut core, "process_entry", 0x0806_7608, &[ctx], 5_000_000);

    (peq_handler, anc_gain_handler, process_entry, core)
}

pub fn run_firmware_drives(segment: &[u8], assumptions: Option<Assumptions>) -> FirmwareDrives {
    run_drives(segment, assumptions, false).0
}

/// trace-prof (Task ID): per-drive PC histograms + call-target
/// counts from the same recipe, profiling enabled.
pub struct ProfData {
    pub windows_a: Vec<(String, std::collections::HashMap<u32, [u64; 2]>)>,
    pub windows_b: Vec<(String, std::collections::HashMap<u32, [u64; 2]>)>,
    pub window_calls_a: Vec<(String, std::collections::BTreeMap<u32, [u64; 2]>)>,
    pub window_calls_b: Vec<(String, std::collections::BTreeMap<u32, [u64; 2]>)>,
    pub call_targets_a: std::collections::BTreeMap<u32, u64>,
    pub call_targets_b: std::collections::BTreeMap<u32, u64>,
}

pub fn run_drives_prof(segment: &[u8], assumptions: Option<Assumptions>) -> (FirmwareDrives, ProfData) {
    let (drives, core_a, core_b) = run_drives(segment, assumptions, true);
    let mut call_targets_a = std::collections::BTreeMap::new();
    for r in &core_a.call_log {
        *call_targets_a.entry(r.target).or_insert(0) += 1;
    }
    let mut call_targets_b = std::collections::BTreeMap::new();
    for r in &core_b.call_log {
        *call_targets_b.entry(r.target).or_insert(0) += 1;
    }
    (drives, ProfData {
        windows_a: core_a.prof_windows.clone(),
        windows_b: core_b.prof_windows.clone(),
        window_calls_a: core_a.prof_window_calls.clone(),
        window_calls_b: core_b.prof_window_calls.clone(),
        call_targets_a,
        call_targets_b,
    })
}

fn run_drives(segment: &[u8], assumptions: Option<Assumptions>, prof: bool) -> (FirmwareDrives, Core, Core) {
    let (boot, anc_init, stream_init, core_a) = stream_path(segment, assumptions, prof);
    let (peq_handler, anc_gain_handler, process_entry, core_b) = handler_path(segment, assumptions, prof);
    let digest_a = crate::digest::core_digest(&core_a);
    let digest_b = crate::digest::core_digest(&core_b);
    let (x, y) = (core_a.assumption_exec_counts, core_b.assumption_exec_counts);
    let assumption_exec_counts = crate::xtensa::AssumptionExecCounts {
        dens_r8: x.dens_r8 + y.dens_r8,
        dens_r9: x.dens_r9 + y.dens_r9,
        maddn_s: x.maddn_s + y.maddn_s,
        divn_s: x.divn_s + y.divn_s,
        mac_tie_ldinc: x.mac_tie_ldinc + y.mac_tie_ldinc,
        fe_vendor: x.fe_vendor + y.fe_vendor,
        trace_hook: x.trace_hook + y.trace_hook,
    };
    (FirmwareDrives {
        boot,
        anc_init,
        stream_init,
        peq_handler,
        anc_gain_handler,
        process_entry,
        digest_a,
        digest_b,
        assumption_exec_counts,
    }, core_a, core_b)
}
