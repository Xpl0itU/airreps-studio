/**
 * Functional peripheral models for the AB1571AM CM4 machine (machine.ts).
 *
 * Every model here exists because a stock-boot wall traced back to it, and
 * each one cites the firmware code that defines the contract. Anything not
 * modelled stays store-and-return in the machine's generic MMIO (with the
 * first-touch log keeping unmodelled side effects visible). Grades follow
 * docs/timing-model.md: FIRMWARE-PROVEN (the code's own branches define the
 * behaviour), MODELLED (a chosen value inside the range the code tolerates),
 * UNKNOWN (stated, not guessed).
 *
 * 1) GPT free-running counters, block bases 0xA2130200 and
 *    0xA2130400, counter at +0x18 (0xA2130218 / 0xA2130418).
 *    FIRMWARE-PROVEN as free-running time sources: a getter in
 *    the RAM segment (flash 0x08343214) is `ldr r0,[r0,#24];
 *    bx lr` with r0 = 0xA2130200, and wait loops read it through
 *    that getter and compare (now - start) against durations
 *    (e.g. the register-wait at flash 0x081D0BFC, whose timeout
 *    only advances when this counter does). The host stack
 *    runs one wait service per block (sysram 0x040009BC for
 *    block 0, 0x04000988 for block 1, which first programs its
 *    block via the helper at sysram 0x04000A4E: control 0x301
 *    at +0x00, a period value at +0x08) over a shared delay
 *    loop (sysram 0x04000A66) that spins until
 *    (counter - start) exceeds the requested ticks — a
 *    zero-tick delay still needs the counter to advance once,
 *    which is what parked the boot at the second block before
 *    it was modelled (Task AZ). The counters' unit domain is
 *    FIRMWARE-PROVEN to be 32.768 kHz: block 1's service
 *    converts its millisecond argument to ticks with the
 *    helper at sysram 0x040009F0 (arg × 32768 / 1000, in
 *    float), the same 32768/1000 scaling as block 0's
 *    conversion helper (flash 0x08343218). The counters are
 *    therefore modelled AT that proven rate (Task CH):
 *    ticks = core cycles × 32768 / core clock Hz. The model
 *    previously ran them as microseconds at the core clock
 *    (≈30.5× fast at 208 MHz); that approximation was safe on
 *    the boot path — no boot wait is rate-gated: the
 *    register-waits exit on their success polls and the
 *    delays exit on elapsed ticks at any rate — but it
 *    compressed every firmware delay the wait services
 *    mediate by 30.5×, which would corrupt any timed
 *    lifecycle measurement (the Phase-3 phenomenon under
 *    reproduction is itself a ~1 s timed disconnect), so
 *    the rate is now implemented and the boot pins re-pinned
 *    (see docs/timing-model.md §4 and the Task CH notes in
 *    docs/fault-model.md). The DSP endpoint's model of this
 *    same register (xtensa.ts) applies the same rate against
 *    its own core clock. Monotonic advance is the property
 *    the firmware's timeouts depend on. Task CM's triage
 *    generalised the counter overlay to every channel page
 *    the setup helper can address (0xA2130000 + ch*0x100 +
 *    0x18, ch 0..4; the helper at sysram 0x04000AC4 computes
 *    exactly that base) and modelled the common status page
 *    0xA2130C00: +0x20/+0x24 are hardware-owned status words
 *    the setup helper polls until the channel bit reads clear
 *    and never writes, so they read 0 (no expiry source is
 *    modelled yet) and firmware writes cannot latch them;
 *    +0x04/+0x14 ack/mask words stay store-and-return.
 *
 * 2) Engine block at 0xA21E0000, status/control register at +0x38.
 *    FIRMWARE-PROVEN contract for bit 0 of +0x38: the block's driver (RAM
 *    segment, TBB-dispatched, flash 0x0834451C) configures the block
 *    (writes to +0x00/+0x04/+0x0C/+0x10/+0x20/+0x24/+0x28/+0x48/+0x50 and
 *    byte writes at +0x15/+0x16/+0x30/+0x31/+0x34) and finishes by
 *    writing 1 to +0x38 (write observed at RAM pc 0x04001D4C in the boot
 *    trace); the shared register-wait (flash 0x081D0BFC, called with
 *    selector 2 = this register) then polls bit 0 until it reads 0,
 *    returning 0 on success and -1 on timeout. So bit 0 is a
 *    software-set busy bit that hardware clears when the operation
 *    completes. The completion latency is MODELLED at 10 µs of modelled
 *    time: any latency far below the wait's timeout takes the same
 *    success path the hardware takes, and if a future busy bit is left
 *    unmodelled the wait now degrades to the firmware's own timeout
 *    path (via model 1) instead of spinning forever. All other offsets
 *    of the block, and all other bits of +0x38, stay store-and-return.
 *    The block's identity is not asserted: the code evidence shows a
 *    multi-channel engine with a start/busy register and a register
 *    dump routine (flash 0x081D0C84 reads +0x00..+0x90 for logging);
 *    no name is guessed.
 *
 * 3) Engine command/status register at +0x0C (0xA21E000C), the other
 *    half of the block in model 2. FIRMWARE-PROVEN contract, from a
 *    full census of the stock boot's accesses (Task AH4): the ONLY
 *    writer in the whole trajectory is the channel dispatcher
 *    (RAM 0x04001CF4, op 1), which writes the command word 0x00010101
 *    once per type-2 channel send, before setting the +0x38 busy bit
 *    (op 2); the register-wait (model 2) then polls the busy bit.
 *    The ONLY readers are the dispatcher's op 3 (a plain read whose
 *    value is kept as a diagnostic), the register dump (logging),
 *    and the flash credit check at 0x081D08B4, which defines the
 *    status semantics exactly: bit 8 set -> -3, bit 16 set -> -2,
 *    value == 1 -> 0 (success), anything else -> -4. No firmware
 *    code ever writes 1 (or any value other than the command) to
 *    +0x0C, so the success value is posted by the engine itself when
 *    the operation completes: +0x0C is a command/status pair — a
 *    write is the command, and a read after completion is the
 *    status. MODELLED: the same completion event that clears the
 *    +0x38 busy bit (model 2's latency) sets the +0x0C read value
 *    to 1. Before any command the register reads 0 (the credit
 *    check's honest "no credit" answer). A new command write
 *    replaces the status with the command word until the next
 *    completion. Without this half of the contract the type-2 send
 *    can never succeed in the model (the credit check reads back
 *    the stale command 0x00010101, whose bit 8 yields -3), which is
 *    what pinned the boot at BT-stack bring-up in Task AH3.
 *
 * 4) CKSYS clock-switch busy bits at 0xA2020250 (block base
 *    0xA2020000). FIRMWARE-PROVEN contract from the four sibling
 *    clock-switch functions in the sysram module (flash source
 *    0x083435AE / 0x0834360A / 0x08343660 / 0x083436B2, one per mux
 *    field of the +0x230 register: bits [2:0], [10:8], [18:16],
 *    [26:24]). Each function: if the field already equals the
 *    target, return; set the domain's mirror bit in +0x270 (bits
 *    0/8/16/24), write the field, then set the domain's busy bit
 *    in +0x250 (same bit position) and poll +0x250 until that bit
 *    reads 0, then poll the same-position status bit in +0x260
 *    until it reads 0, then clear the +0x270 mirror bit. So the
 *    +0x250 bits {0, 8, 16, 24} are switch-in-progress bits that
 *    hardware clears when the switch completes. A full-boot census
 *    (Task AH4) shows exactly one +0x250 write before the wall
 *    (bit 0, value 1) followed by an unbounded poll — the boot's
 *    first post-bring-up clock switch — and zero +0x260 accesses
 *    (+0x260's stored 0 already satisfies the second poll once the
 *    busy bit clears, so +0x260 itself needs no model). MODELLED:
 *    a word write that raises one of the four busy bits starts its
 *    timer; the bit reads back set until CLOCK_SWITCH_MICROS have
 *    elapsed, then clears. All other +0x250 bits are stored
 *    verbatim. The latency value is MODELLED (no firmware constant
 *    specifies it; mux switches are µs-class, and no code path
 *    measures the duration — it only polls for completion).
 *
 * 5) Subsystem block family at 0xA0040000 / 0xA0050000 /
 *    0xA0060000 — three identical blocks whose bases sit in a flash
 *    table (0x0830C24C), selected by an index 0..2 with per-index
 *    state bytes in RAM2 (0x14209056). FIRMWARE-PROVEN contract: a
 *    generic commit helper (flash 0x081CC1CA, reached through the
 *    dispatcher at 0x081CB774) polls the block's status register
 *    +0x28 bit 5 until it reads 1, then writes the caller's value
 *    to the block's +0x04 register. The block is configured through
 *    plain register writes (+0x08..+0x60; a reset helper at flash
 *    0x081CC35A zeroes that span first — conspicuously NOT +0x28 or
 *    +0x04). A full census of the boot (Task AH4) shows +0x28 is
 *    never written by any firmware code: it is a hardware-owned
 *    ready status, and bit 5 is the "ready to commit" flag the
 *    helper waits for after configuration. MODELLED: any write to
 *    a block's register span (+0x00..+0xFF) marks the block
 *    not-ready and restarts its settle timer; bit 5 of +0x28 reads
 *    1 once BLOCK_READY_MICROS have elapsed since the last write,
 *    and 0 before the block has ever been written (the only
 *    observed reader polls after configuring, so the pre-config
 *    value is unobserved; not-ready is the conservative choice).
 *    All other +0x28 bits read 0 (never observed set). The latency
 *    is MODELLED, same discipline as models 2 and 4. The block's
 *    identity is not asserted (no name is guessed); only index 0
 *    is exercised by the boot so far, but the model covers all
 *    three table entries since the helper and contract are shared.
 *
 * 5b) The same blocks' completion register +0x20 (Task CW,
 *    settling the wait Task CU pinned). FIRMWARE-PROVEN contract,
 *    read off the module that owns the block table (flash
 *    0x0830C24C; the whole family lives at flash
 *    0x081CB310–0x081CC3C0 plus its callers): a per-index state
 *    byte in RAM2 (0x1420904F) records which operation kind is
 *    pending for the block — three profile functions set it,
 *    each after programming the block, gated on the sibling
 *    gate byte (0x14209056) being nonzero: 0x081CBA94 programs
 *    the profile at 0x081CC1E6 (+0x24 = b | a<<8, +0x48 =
 *    c | 0x100 — the 0x100 bit is ORed in unconditionally —
 *    byte +0x18 = 3, byte +0x0E |= 1) and sets the state to 1;
 *    0x081CBA58 programs the profile at 0x081CC1D4 (+0x48 = 0,
 *    byte +0x20 = 1, byte +0x19 = 3, byte +0x0F = 3) and sets
 *    the state to 2; 0x081CBAD0 programs the profile at
 *    0x081CC200 (+0x24 = 0, +0x48 = 0, byte +0x20 = 0) and
 *    clears the state to 0. The completion waiter at
 *    0x081CBC74 (entered from the reconfigure function
 *    0x081CBCDC before it touches the block) polls +0x20 with
 *    no timeout: state 1 waits for bit 16, state 2 for bit 0
 *    (the shift counts in the loop are 15 and 31 — Task CU's
 *    addendum says "bit 31" for state 2; the encoding
 *    0x07D2 is LSL #31, which tests bit 0), and +0x28 bit 6
 *    is an abort exit (a standalone reader at 0x081CC39C
 *    extracts the same bit; nothing in any trajectory posts
 *    it, so it is not modelled — it reads 0, as under model
 *    5). A diagnostic reader (flash 0x081E31F4) tests the
 *    same two +0x20 bits (16 and 0) as "operation complete"
 *    and acknowledges through a byte write to +0x23
 *    (0x081CC3B0). No firmware writes the completion bits:
 *    the only +0x20 writes in the image are the reset helper's
 *    span zeroing (0x081CC358, word 0), the two profile byte
 *    writes above (byte 0: 1 arms kind 2, 0 disarms) and the
 *    diagnostic byte-3 acknowledge — the register's write
 *    side is control, its read side is the block's posted
 *    status, the same split as model 7's +0x44. MODELLED:
 *    a word write to +0x48 with bit 8 set arms kind 1; a
 *    write covering +0x20 byte 0 arms kind 2 when the byte's
 *    bit 0 is 1 and disarms (clearing any posted completion)
 *    when it is 0; arming clears the previous latch. While a
 *    kind is armed, the completion bit posts once
 *    SUBSYS_DONE_MICROS have elapsed since the last write to
 *    the block's span (model 5's settle timestamp) and then
 *    latches until a disarm or a new arm. The read of +0x20
 *    returns the stored control bits with the two
 *    hardware-owned positions (bits 16 and 0) masked out,
 *    overlaid with the posted completion. The latency is
 *    MODELLED, same discipline as model 5. In the genuine
 *    boot, kind 1 is armed during bring-up (the +0x48 write
 *    of 0x177 at instruction ~3.06M) and the byte stream the
 *    dispatcher commits through +0x04 (6,819 calls) is the
 *    operation's traffic; the wait at instruction
 *    207,570,885 is the reconfigure function waiting for that
 *    operation's completion.
 *
 * 6) Upload/control block at 0xA2110000. FIRMWARE-PROVEN behaviour:
 *    a boot function (flash 0x081E1A40..0x081E1B30) programs this
 *    block by writing configuration registers (+0x338..+0x3C0),
 *    then uploads a program through an address port (+0x330,
 *    values 0x01010000+i) and a data port (+0x334 — the words are
 *    ARM opcodes read from a flash source named in +0x320 with a
 *    word count in +0x324), issues command words to +0x318
 *    (0x0B160010, 0x0B160000, finally 0x0B160002) with a parameter
 *    at +0x31C (0x0B169C49), and then polls the status register
 *    +0x9E4 bit 9 until it reads 1 before continuing the
 *    programming. A full census (Task AH4) shows +0x9E4 is read
 *    ONLY by that poll and never written by firmware: bit 9 is
 *    the block's own completion status for the issued command.
 *    MODELLED with the same settle mechanism as model 5: any
 *    write to the block's span (+0x00..+0xFFF) restarts the
 *    timer; bit 9 reads 1 once UPLOAD_DONE_MICROS have elapsed
 *    since the last write, 0 before any write; other bits read 0.
 *    What the uploaded program is, and what core executes it, is
 *    not asserted — only the completion contract is modelled.
 *
 * 7) Operation block at 0xA0070000, register +0x44: a request/
 *    acknowledge handshake in one word, plus two further status
 *    bits the same start sequence waits for. FIRMWARE-PROVEN
 *    contract from the RAM host stack's engine helpers (sysram
 *    copies: "start" at 0x0400168C, "stop" at 0x040016CC; twins
 *    in RAM2 at 0x142012EA / 0x142014B2 / 0x1420103C): start
 *    reads +0x44, sets the request field bits [25:24]
 *    (ORR 0x03000000), writes it back, then polls +0x44 until
 *    bits [28:27] both read 1 (AND 0x18000000, compare equal);
 *    stop clears [25:24] (BIC 0x03000000) and polls until
 *    [28:27] both read 0. Before committing its result to
 *    +0x00, start waits for two more status bits: +0x44 bit 13
 *    and +0x08 bit 8 (both shift tests). A full census of every
 *    image — the block's base literal sits in 46 literal pools
 *    across the bootloader, the flash app, sysram and RAM2, and
 *    every referencing function was classified — shows the
 *    ONLY writes to +0x44 anywhere are start's/stop's [25:24]
 *    read-modify-writes and one flash config function
 *    (0x081CF2B6) that ORs bits [20:18]; no firmware writes
 *    bits [28:27] or bit 13, so they are the block's own posted
 *    status. The ONLY writes to +0x08 are the bootloader's (a
 *    bit-4 read-modify-write at 0x08006E36 and a parameter-
 *    record store at 0x08007078, both before the app runs); no
 *    app-side code writes +0x08, and nothing anywhere sets or
 *    clears its bit 8, which start polls as a pure status
 *    input. MODELLED: the firmware-owned bits of both
 *    registers are stored (the hardware-owned positions are
 *    masked out of the stored word, so a firmware read-modify-
 *    write cannot latch them); when a write sets the request
 *    field the block posts [28:27], bit 13 and +0x08 bit 8
 *    after OP_POST_MICROS of modelled time, and when a write
 *    clears the request field [28:27] clear after the same
 *    latency. Bit 13 and +0x08 bit 8 are not polled after a
 *    stop by any code, so their post-stop state is unobserved;
 *    the model leaves them latched once posted.
 *    The same census proves a second status bit in +0x00
 *    (Task AZ, the wall immediately behind the +0x44 poll):
 *    the finalise helper (sysram 0x04001714, called by the
 *    stop wrapper after every operation) writes +0x00 with
 *    bits 2 and 3 set (ORR 0xC, plus bit 28 when its argument
 *    is 1), then polls +0x00 bit 1 until it reads 1, then bit
 *    0 until it reads 0; stop's first action is a +0x00 write
 *    clearing bits 28/2/4, after which it polls +0x00 bit 1
 *    until it reads 0, then clears bit 3 and polls it back.
 *    No firmware anywhere sets +0x00 bit 1 or bit 0 (every
 *    app-side +0x00 write is a read-modify-write that
 *    preserves them; the only full-word store is the
 *    bootloader's parameter-record programming, before the
 *    app runs), so bit 1 is the block's "result posted"
 *    status: it follows the commit state of +0x00 with the
 *    same latency — posted while the operation is committed,
 *    cleared once stop's release write lands. Stop's poll
 *    order (bit 1 must clear BEFORE bit 3 is cleared) proves
 *    bit 3 alone cannot be the trigger; the model keys the
 *    posting on bit 2 of the last +0x00 write, the one bit
 *    whose set/clear transitions separate the two polls in
 *    every observed flow (bits 2 and 3 are written together
 *    by the finalise helper, so keying on the pair is
 *    indistinguishable — stated, not hidden). Bit 0 is never
 *    observed set in any image or trajectory and its only
 *    poll is satisfied by 0, so it is not posted (the same
 *    disposition as model 4's +0x260). Bits 0 and 1 are
 *    masked out of the stored +0x00 word, like +0x44's
 *    status positions.
 *    +0x04 bit 0 is a status input start reads (it conditions
 *    one bit of the +0x00 value it commits); the bootloader
 *    manages that flag, it reads 0 in the app trajectory, and
 *    the conditional is therefore not taken — stated, not
 *    modelled. The block's identity is not asserted (no name
 *    is guessed from the register shape alone).
 *
 *    The block's data path (Task BK): the window at +0x800 and
 *    the length registers +0x10/+0x14 are the transfer
 *    contract of the RAM2 flash layer's transfer function
 *    (RAM2 0x14200F2C, reached from every flash-command helper
 *    in that module): it copies a transmit stream into the
 *    window, writes the transmit length to +0x10 and the
 *    receive length to +0x14, runs start/finalise/stop (above),
 *    then copies the receive bytes out of the window at
 *    +0x800+txLen. So an operation on this block is a bus
 *    exchange with the SPI flash behind it: the transmit stream
 *    is clocked out and the device clocks the response into
 *    the window behind it. MODELLED as such (the window is
 *    byte-accurate in the model; +0x10/+0x14 are stored and
 *    observed): when the finalise commit posts its result
 *    bit, the response to the window's transmit stream is deposited
 *    at +0x800+txLen, where the transfer function's copy-out
 *    reads it after stop. The modelled flash answers the
 *    JEDEC RDID command (0x9F, the only data-bearing command
 *    the characterised boot flows issue — the storage probe's
 *    two transfers, at insns 1,423,768 and 1,427,823 of the
 *    mapped boot) with the modelled chip's ID, repeated
 *    cyclically; every other opcode is answered with 0xFF
 *    bytes (the device drives no data). The modelled chip is
 *    the 8 MiB part the corpus device carries (the package
 *    layout and the boot registry both span 8 MiB): the
 *    firmware's own chip table (flash 0x0830C6C0) holds three
 *    8 MiB entries — JEDEC EF 60 17, C8 60 17, 20 41 17 —
 *    whose geometry records and entry data are identical
 *    apart from the ID bytes themselves, so every state the
 *    firmware derives (the geometry copy, the limit
 *    0x800000, the matched index's record) is the same for
 *    any of them; the model uses the table's first 8 MiB
 *    entry, EF 60 17, and the manufacturer byte is observable
 *    only in the firmware's ID cell (RAM2 0x142094BC), which
 *    no boot-path code consumes. The probe's first transfer
 *    (opcode 0xAF, an ID pre-check the firmware validates
 *    against the same table and falls back to RDID on any
 *    mismatch) is answered 0xFF like any unmodelled opcode:
 *    what the real chip answers 0xAF is not determined by the
 *    corpus, and the fallback makes the choice unobservable
 *    in derived state — the RDID response decides the probe
 *    either way. +0x04/+0x28 stay store-and-return.
 *
 *    The data path's write side (Task BM): the boot's NVDM
 *    initialisation issues, through the same transfer
 *    contract, a WREN (0x06) and then a Page Program (0x02)
 *    whose transmit stream is the command word (opcode +
 *    24-bit address 0x7F0000) followed by the 4 payload bytes
 *    — observed verbatim in the mapped boot's window writes
 *    (insns 2,766,111 and 2,768,878–2,768,892). The driver
 *    then verifies by data-polling: it reads the last byte
 *    back through the XIP window and fails the operation
 *    unless it equals the last byte programmed. MODELLED:
 *    a completed transfer now also applies its command's
 *    effect to the modelled flash array (through the
 *    OpFlashDevice the machine binds): WREN/WRDI set/clear
 *    the write-enable latch; Page Program, gated on the
 *    latch, stores its data bytes with NOR semantics (a
 *    program can only clear bits) and the 256-byte page
 *    wrap the chip-table parts implement, then clears the
 *    latch. The erase commands of the same command set
 *    (Sector Erase 0x20, Block Erase 0xD8, Chip Erase 0xC7)
 *    are modelled the same way — that half is the chip-table
 *    parts' published command set, NOT yet observed in a
 *    trajectory, and is recorded as the weaker grade here.
 *    Effects apply at the finalise commit posting, with the
 *    response deposit — the commit, not the +0x44 start, is
 *    the execution point: the boot's window log shows the
 *    transfer function staging every stream after its start
 *    request (this sequence's WREN included), which only
 *    the commit-execution reading explains. Status reads are
 *    modelled to the same completion contract: RDSR (0x05)
 *    answers the modelled SR1 — WIP (bit 0) always 0, since a
 *    modelled transfer has completed before any response can
 *    be observed, and WEL (bit 1) following the latch — and
 *    RDSR2 (0x35) answers 0x00, no modelled state setting any
 *    SR2 bit. Those are exactly the bits the driver's
 *    program-status function gates on (masks 0x01 for SR1 and
 *    0x80 for SR2, read from its chip-info struct in the mapped
 *    boot, Task BM); every other read-class opcode still
 *    answers 0xFF.
 *
 *    The read side's second data-bearing command (Task BN):
 *    host-init's factory-config readers issue Read Security
 *    Register (0x48 — the chip-info record's opcode byte at
 *    +0x15, beside RDSR2 at +0x0F and RDSR at +0x10) through
 *    the storage layer, one byte per exchange: transmit =
 *    opcode + 24-bit address (txLen 4), receive = a dummy
 *    byte plus the register byte (rxLen 2, the driver reads
 *    window + txLen + 1). The address names one of the part's
 *    three 256-byte security registers in bits [15:12] with
 *    the byte offset in [7:0]; the storage layer's own offset
 *    space [0, 0x300) reaches them through a +0x100 bias, so
 *    its offsets [0x000, 0x100) / [0x100, 0x200) /
 *    [0x200, 0x300) are registers 1 / 2 / 3. MODELLED: the
 *    response comes from the bound device's security-register
 *    space (OpFlashDevice.readSecurityRegister), the dummy
 *    byte and any no-register address answering 0xFF like
 *    every undriven byte. The space itself is genuine state
 *    the corpus does not hold: it is factory-programmed with
 *    the module's configuration/calibration data, it is not
 *    part of the main array (not XIP-visible, not in any
 *    package or the boot-region capture), and the firmware
 *    image contains no path that programs it (the checked
 *    dispatch's flag-2 program backend would use the
 *    chip-info opcode 0x42 at +0x14, and has no caller
 *    anywhere in the image), so the modelled part starts
 *    blank (all 0xFF) until a hardware capture of the
 *    registers is supplied. The sibling program/erase
 *    commands (0x42 / 0x44) are characterised from the
 *    chip-info record but NOT modelled: no issuer exists to
 *    observe them against.
 *
 * 8) CCNI inter-core message blocks (Task CG): the CM4-side
 *    block at 0xA2200000 and the DSP0-side block at 0xA2210000,
 *    four words each, the firmware's own CM4<->DSP0 interface
 *    (full census + contract derivation in
 *    docs/ccni-model.md; the send/dispatch machinery is
 *    dsp-emu/docs/dsp-control-parameters.md §9). This model
 *    replaces the SoC's former invented mailbox at the DSP
 *    SYSRAM base. Per-register contract, each from the code
 *    that touches it:
 *    - CM4 +0x00: stored; no CM4-side reader/writer was found
 *      in the image beyond the block's presence — kept stored
 *      so any access round-trips.
 *    - CM4 +0x04 (doorbell): a write rings every channel whose
 *      bit is 1 in the written value. The one writer, the
 *      sysram send body (flash source 0x0833B304), does a
 *      read-modify-write OR of `1<<ch` after copying the
 *      channel's 2-word payload into the TX window
 *      (0x0428FC5C + ch*8, channels 0..7); it never clears a
 *      bit, so the register cannot be a latched state word —
 *      reads return 0 (MODELLED: the write-is-the-event
 *      reading the send body's shape forces; a latched read
 *      value would re-ring every previously rung channel on
 *      every later send). Ringing latches the channel's
 *      payload from the TX window into the model's outbox
 *      (drained by the SoC into the DSP endpoint) and sets
 *      the channel's busy bit.
 *    - CM4 +0x08: stored. The init chain (flash 0x081CFFCC)
 *      writes 0xFFFFFFFF here at startup; the DSP-side
 *      dispatcher helpers also OR bits into the peer block's
 *      +0x08. No reader gates anything on it.
 *    - CM4 +0x0C (busy): hardware-owned. The send body tests
 *      bit ch and fails the send with -3 when it is set; no
 *      CM4 code sets or clears it. The model sets bit ch when
 *      the channel is rung and clears it when the DSP side
 *      consumes the message (the SoC calls
 *      ccniCompleteFromDsp). Writes are ignored.
 *    - DSP +0x00 (in-service/mask): stored, owned by the
 *      CM4-side receive dispatcher (ISR at flash 0x081D0074):
 *      its helper (0x081D003C) ORs bit ch in before invoking
 *      the channel's callback, and the clear helper
 *      (0x081D00FC) clears it after. A write whose value sets
 *      bit ch (0->1 against the stored word) clears pending
 *      bit ch in DSP +0x0C — INFERRED but code-forced: the
 *      dispatcher's channel-8 special case re-reads the
 *      pending word on every loop iteration without an index
 *      guard, so the loop terminates only if setting the
 *      in-service bit retires the pending bit (the channel-8
 *      callback itself touches no CCNI register).
 *    - DSP +0x04: stored (no observed accessor).
 *    - DSP +0x08: stored; init writes 0xFFFFFFFF, the
 *      dispatcher's ack helper (0x081D0004) ORs bits in.
 *    - DSP +0x0C (pending): set by the model when the DSP
 *      side posts a message (ccniPostFromDsp: RX payload
 *      written to 0x0428FC9C + ch*8 for ch < 8, pending bit
 *      set, IRQ 19 pended on the CM4). Read by the dispatcher
 *      on every iteration; cleared per-channel by the
 *      in-service mechanism above. Firmware writes are stored
 *      (no CM4 writer exists; unobservable either way).
 *    Payload windows and the DSP release are NOT in this
 *    class: the windows are ordinary shared RAM (the machine's
 *    RAM2; the SoC also exposes them to the DSP core), and the
 *    release is a ROM step the SoC performs (soc.ts) whose
 *    first CM4-visible signal is the channel-8 DSP-up event
 *    this model delivers (the channel-8 callback at flash
 *    0x081D014C sets the flag byte at 0x14209798).

 *
 * 9) Commit/status block at 0xA2080000, register +0x74 (Task CM).
 *    FIRMWARE-PROVEN contract: every configuration write in the
 *    flash cluster 0x081DE0A4..0x081DF0DC is followed by the
 *    commit helper 0x081DE118, which read-modify-writes bit 0
 *    of +0x74 and then polls bit 8 until it reads clear (wait
 *    helper 0x081DE0A4, bounded retries then a log). The pinned
 *    mapped boot performs 62 such commit triples; bit 8 is
 *    never set by a firmware write that is not a read-back of
 *    the same word, so it is the block's busy status. MODELLED:
 *    a write raising bit 0 posts bit 8 for 10 µs, then clears
 *    it; bit 8 is masked out of the stored word so the commit
 *    helper's read-modify-write cannot latch it. All other
 *    registers/bits are store-and-return (configuration and
 *    read-back; the +0x98 halfword table and +0x04/+0x94 reads
 *    are read-only hardware state reading 0 today — see the
 *    completeness audit §4.2).
 *
 * 10) Interrupt status/set/clear block at 0xA21F0000 (Task CM).
 *    FIRMWARE-PROVEN exact contract from the sysram helpers
 *    0x04000B54 (set) and 0x04000BBC (clear), wrapped by
 *    0x04000C24/0x04000C36 (irq 1 and >63 rejected): status
 *    banks +0x100 (irq 0..31) and +0x110 (irq 32..63); writing
 *    a bit to +0x104/+0x114 sets it in the status bank,
 *    writing it to +0x108/+0x118 clears it; both helpers verify
 *    by reading the status bank back and return -1 on mismatch,
 *    so store-and-return fails every set. MODELLED exactly
 *    (no latency: the verify read follows immediately). The
 *    DSP-side pending banks at +0x200/+0x210 with clear masks
 *    at +0x208/+0x218 (DSP fn file 0xF9C: read pending, write
 *    a ~(1<<ch)-shaped mask, re-read) are modelled as
 *    pending &= written mask; nothing posts pending bits yet,
 *    so they read 0 until interrupt delivery exists.
 *
 * 11) Power handshake registers 0xA2240044 / 0xA224004C
 *    (Task CM). FIRMWARE-PROVEN contract from the power
 *    function 0x081E1200: write 1, poll until the register
 *    reads 0x101; write the saved value back, poll until it
 *    reads 0. Both polls are unbounded, so store-and-return
 *    spins forever on the first arm. MODELLED as a
 *    request/acknowledge pair with the usual 10 µs latency:
 *    writing 1 posts 0x101, writing any other value posts 0.
 *    Which physical domain each register gates is not asserted.
 *
 * 12) Channel block at 0xA00C0000, status +0x80 / result +0x84
 *    (Task CM). FIRMWARE-PROVEN shape from 0x081D7010
 *    (channel <= 7): program +0x04/+0x0C/+0x7C, poll +0x80
 *    until non-zero (unbounded), result is +0x84 >> 3. The
 *    register shape (+0x74/78/7C/80/84) matches the
 *    0xA0010000/0xA00A0000 family. MODELLED with the settle
 *    mechanism of models 5/6: any write in +0x00..+0xFF posts
 *    +0x80 bit 0 after 10 µs; +0x84 stays store-and-return
 *    (reads 0: no result source is provable from the code).
 *
 * 13) Busy-bit block at 0xA0020000, register +0x04 bit 4
 *    (Task CM). FIRMWARE-PROVEN: 0x081DA838 starts an
 *    operation (0x08266730) and polls +0x04 bit 4 clear
 *    (unbounded); the bit is set by firmware (0x0826684C ORs
 *    0x10), so hardware must clear it — store-and-return spins
 *    whenever the setter ran. MODELLED like model 4: a write
 *    raising bit 4 self-clears after 10 µs; other bits stored.
 *    The block's data registers (+0x1040, +0x10C0..+0x10F0,
 *    +0x1200) are read-only hardware state reading 0 today.
 *
 * 14) Interrupt-status bases 0xA0010000 / 0xA00A0000 and the
 *    identity/status registers of 0xA2050000 (Task CM).
 *    FIRMWARE-PROVEN read-only state: the dispatchers
 *    0x081CC8E0/0x081CC874 read the status word at each base
 *    and dispatch per set bit (ack via channel registers /
 *    +0x78); no firmware writes the base word, and with no
 *    interrupt source modelled it reads 0 — now hardware-owned
 *    in the model so a stray write cannot fabricate a pending
 *    interrupt. 0xA2050028/0xA2050038 are identity registers:
 *    RAM2 0x14200124 compares them against 0x0DE517AB /
 *    0x0F1FAA4E, so the expected values are provable from the
 *    code and are modelled as those constants; +0x04 bit 0 is
 *    a status input (RAM2 0x1420015C's ack sequence runs only
 *    when it reads set) and reads 0 until a source exists.
 *
 * 15) CCNI symmetry completion (Task CM): the DSP-side send
 *    function (DSP file 0x17840) proves the mirror contract
 *    model 8 had only modelled from the CM4 side — it tests
 *    the busy/pending word 0xA221000C, stages the payload in
 *    the RX window, and read-modify-writes the doorbell
 *    0xA2210004. A write there now posts the pending bits in
 *    0xA221000C and pends IRQ 19, exactly as ccniPostFromDsp
 *    does, and reads return 0 (write-is-the-event, as on the
 *    CM4 side). Symmetrically, a 0->1 transition in the
 *    CM4-side in-service word 0xA2200000 retires pending bits
 *    in 0xA220000C (the DSP receive scan, DSP file 0x1F35C,
 *    acks through the peer block; INFERRED by symmetry with
 *    the proven DSP-side handshake, labelled as such). In the
 *    integrated SoC the DSP core's whole 0xA0000000 window is
 *    routed to this machine (dspCore.ts), so these registers
 *    are the same cells from both cores — before Task CM the
 *    DSP side rang a private shadow store and DSP-initiated
 *    sends silently vanished.
 */

export const GPT_BLOCK_BASE = 0xa2130200;
export const GPT_COUNTER_ADDR = 0xa2130218;
/**
 * The GPT counters' tick rate (model 1, Task CH): FIRMWARE-PROVEN
 * 32.768 kHz — the wait services convert millisecond arguments
 * with arg × 32768/1000 (see the model-1 header above).
 */
export const GPT_RATE_HZ = 32_768;
/** Counter of the second GPT block (model 1, Task AZ). */
export const GPT2_COUNTER_ADDR = 0xa2130418;
export const ENGINE_BLOCK_BASE = 0xa21e0000;
export const ENGINE_STATUS_ADDR = 0xa21e0038;
export const ENGINE_CMD_STATUS_ADDR = 0xa21e000c;
export const CKSYS_BLOCK_BASE = 0xa2020000;
export const CKSYS_SWITCH_ADDR = 0xa2020250;
/** The four clock-switch busy bits of +0x250 (model 4). */
export const CKSYS_SWITCH_BITS = [0, 8, 16, 24] as const;
/** Modelled engine completion latency: 10 µs of modelled time. */
export const ENGINE_BUSY_MICROS = 10;
/** Modelled clock-switch completion latency: 10 µs of modelled time. */
export const CLOCK_SWITCH_MICROS = 10;
/** Bases of the subsystem block family (model 5), from the flash table. */
export const SUBSYS_BLOCK_BASES = [0xa0040000, 0xa0050000, 0xa0060000] as const;
/** Offset of the family status register within each block (model 5). */
export const SUBSYS_STATUS_OFFSET = 0x28;
/** The ready bit of the family status register (model 5). */
export const SUBSYS_READY_BIT = 5;
/** Modelled block-ready settle latency: 10 µs of modelled time. */
export const BLOCK_READY_MICROS = 10;
/** Offset of the family completion register within each block (model 5b, Task CW). */
export const SUBSYS_DONE_OFFSET = 0x20;
/** Completion bit of +0x20 for a pending kind-1 operation (model 5b). */
export const SUBSYS_KIND1_DONE_BIT = 16;
/** Completion bit of +0x20 for a pending kind-2 operation (model 5b). */
export const SUBSYS_KIND2_DONE_BIT = 0;
/** Hardware-owned bits of +0x20 (never stored from a firmware write; model 5b). */
export const SUBSYS_DONE_HW_MASK = (1 << SUBSYS_KIND1_DONE_BIT) | (1 << SUBSYS_KIND2_DONE_BIT);
/** Offset of the register whose bit 8 arms a kind-1 operation (model 5b). */
export const SUBSYS_ARM_OFFSET = 0x48;
/** The kind-1 arm bit of +0x48: ORed in unconditionally by the profile at 0x081CC1E6. */
export const SUBSYS_KIND1_ARM_BIT = 8;
/** Modelled operation-completion latency: 10 µs of modelled time (model 5b). */
export const SUBSYS_DONE_MICROS = 10;
/** Base of the upload/control block (model 6). */
export const UPLOAD_BLOCK_BASE = 0xa2110000;
/** Offset of the upload block's status register (model 6). */
export const UPLOAD_STATUS_OFFSET = 0x9e4;
/** The completion bit of the upload block's status register. */
export const UPLOAD_DONE_BIT = 9;
/** Modelled upload-command completion latency: 10 µs of modelled time. */
export const UPLOAD_DONE_MICROS = 10;
/** Base of the operation block (model 7). */
export const OP_BLOCK_BASE = 0xa0070000;
/** Offset of the operation block's request/acknowledge register. */
export const OP_CTRL_STATUS_OFFSET = 0x44;
/** The request field of +0x44: bits [25:24], set/cleared by firmware. */
export const OP_REQUEST_MASK = 0x03000000;
/** The acknowledge field of +0x44: bits [28:27], posted by the block. */
export const OP_ACK_MASK = 0x18000000;
/** Bit of +0x44 the start sequence waits for after the acknowledge. */
export const OP_DONE_BIT = 13;
/** Offset of the operation block's second status register (+0x08). */
export const OP_STATUS2_OFFSET = 0x08;
/** Bit of +0x08 the start sequence waits for after the acknowledge. */
export const OP_READY_BIT = 8;
/** Hardware-owned bits of +0x44 (never stored from a firmware write). */
export const OP_HW_BITS_44 = OP_ACK_MASK | (1 << OP_DONE_BIT);
/** Offset of the operation block's control register (+0x00). */
export const OP_CTRL_OFFSET = 0x00;
/** Bit of +0x00 the finalise helper waits for: the posted result. */
export const OP_CTRL_DONE_BIT = 1;
/**
 * Bit of +0x00 whose set/clear transitions drive the done bit's
 * posting (see model 7: stop's poll order refutes bit 3 alone).
 */
export const OP_CTRL_COMMIT_BIT = 2;
/** Hardware-owned bits of +0x00 (never stored from a firmware write). */
export const OP_HW_BITS_00 = (1 << OP_CTRL_DONE_BIT) | 1;
/** Modelled status-posting latency: 10 µs of modelled time. */
export const OP_POST_MICROS = 10;
/** Offset of the operation block's transmit-length register (model 7, Task BK). */
export const OP_TXLEN_OFFSET = 0x10;
/** Offset of the operation block's receive-length register (model 7, Task BK). */
export const OP_RXLEN_OFFSET = 0x14;
/** Offset of the operation block's data window (model 7, Task BK). */
export const OP_WINDOW_OFFSET = 0x800;
/** Modelled extent of the data window (+0x800..+0x1000). */
export const OP_WINDOW_SIZE = 0x800;
/** The JEDEC RDID opcode: the one data-bearing command the characterised flows issue. */
export const SPI_RDID_OPCODE = 0x9f;
/** Read Status Register 1 (model 7, Task BM): the program-status function's first read. */
export const SPI_RDSR_OPCODE = 0x05;
/** Read Status Register 2 (model 7, Task BM): the program-status function's second read. */
export const SPI_RDSR2_OPCODE = 0x35;
/** Write Enable (model 7 write side, Task BM): observed in the boot trajectory. */
export const SPI_WREN_OPCODE = 0x06;
/** Write Disable (model 7 write side, Task BM): same command set as WREN. */
export const SPI_WRDI_OPCODE = 0x04;
/** Page Program (model 7 write side, Task BM): observed in the boot trajectory. */
export const SPI_PP_OPCODE = 0x02;
/** Sector Erase, 4 KiB (model 7 write side, Task BM): chip-table command set, not yet observed. */
export const SPI_SE_OPCODE = 0x20;
/** Block Erase, 64 KiB (model 7 write side, Task BM): chip-table command set, not yet observed. */
export const SPI_BE_OPCODE = 0xd8;
/** Chip Erase (model 7 write side, Task BM): chip-table command set, not yet observed. */
export const SPI_CE_OPCODE = 0xc7;
/**
 * Read Security Register (model 7 read side, Task BN): the
 * opcode the firmware's chip-info table assigns at +0x15 (the
 * program-status function's RDSR/RDSR2 bytes sit at +0x10/+0x0F
 * of the same record); observed verbatim in the mapped boot's
 * window log — host-init's factory-config reads issue it
 * through the storage layer's checked-read path.
 */
export const SPI_READ_SECURITY_OPCODE = 0x48;
/** Base of the CM4-side CCNI register block (model 8, Task CG). */
export const CCNI_CM4_BASE = 0xa2200000;
/** Base of the DSP0-side CCNI register block (model 8, Task CG). */
export const CCNI_DSP_BASE = 0xa2210000;
/** CCNI TX payload window: 8 channels × 2 words (model 8). */
export const CCNI_TX_BASE = 0x0428fc5c;
/** CCNI RX payload window: 8 channels × 2 words (model 8). */
export const CCNI_RX_BASE = 0x0428fc9c;
/**
 * Two-module state table (model 8; censused in full by
 * Task CY — see the Task CY addendum in
 * emulator/docs/fault-model.md): one word per module at
 * 0x0428FCDC + module*4, read as a signed byte by the state
 * query (sysram 0x040019F8). Word 1 is the CCNI channel-1
 * slot: the CM4 registration function (flash 0x081D053C)
 * writes 1 (registered), and the send funnel waits for it
 * to read 2 or 3 — values no code in either image writes:
 * the DSP-side driver advances that word in this shared
 * window as the link comes up (see soc.ts). Word 0 is a
 * different thing entirely: the CM4 host stack's own
 * init-stage byte (1 = platform init, 4 = host-init
 * complete, written only by CM4 setter 0x081D0528), gated
 * on by the state-checked transfer wrappers — never a
 * CCNI or DSP concern.
 */
export const CCNI_REG_BASE = 0x0428fcdc;
/** The CM4 interrupt the CCNI receive dispatcher is registered on (model 8). */
export const CCNI_IRQ = 19;
/** GPT channel-page base (model 1, Task CM): channel ch page = base + ch*0x100. */
export const GPT_CHANNEL_BASE = 0xa2130000;
/** GPT common status page (model 1, Task CM): +0x20/+0x24 hardware-owned. */
export const GPT_STATUS_PAGE = 0xa2130c00;
/** Commit/status register of the 0xA2080000 block (model 9, Task CM). */
export const A208_COMMIT_ADDR = 0xa2080074;
/** Modelled A208 busy latency: 10 µs of modelled time. */
export const A208_BUSY_MICROS = 10;
/** Interrupt status/set/clear block (model 10, Task CM). */
export const A21F_BLOCK_BASE = 0xa21f0000;
/** Power handshake registers (model 11, Task CM). */
export const A224_HANDSHAKE_ADDRS = [0xa2240044, 0xa224004c] as const;
/** Modelled A224 handshake latency: 10 µs of modelled time. */
export const A224_POST_MICROS = 10;
/** Channel block with settle status +0x80 (model 12, Task CM). */
export const A00C_BLOCK_BASE = 0xa00c0000;
/** Busy-bit register of the 0xA0020000 block (model 13, Task CM). */
export const A002_BUSY_ADDR = 0xa0020004;
/** Interrupt-status bases, hardware-owned zero (model 14, Task CM). */
export const IRQ_STATUS_BASES = [0xa0010000, 0xa00a0000] as const;
/** Identity registers of 0xA2050000 and their code-proven values (model 14). */
export const A205_ID_ADDRS = [0xa2050028, 0xa2050038] as const;
export const A205_ID_VALUES = [0x0de517ab, 0x0f1faa4e] as const;

/**
 * The machine-side services the CCNI model needs (model 8):
 * bound by the machine to its RAM2 (the payload windows are
 * ordinary shared RAM) and its NVIC (a DSP post pends IRQ 19).
 * Null in standalone peripheral tests: doorbells then latch
 * zero payloads and posts pend nothing.
 */
export interface CcniLink {
  /** Read channel ch's 2-word payload from the TX window. */
  readTxPayload(channel: number): [number, number];
  /** Write channel ch's 2-word payload into the RX window. */
  writeRxPayload(channel: number, word0: number, word1: number): void;
  /** Pend the CCNI receive interrupt (IRQ 19) on the CM4. */
  pendIrq(): void;
}

/** One doorbell delivery latched by the CCNI model (model 8). */
export interface CcniDoorbell {
  channel: number;
  word0: number;
  word1: number;
}

/**
 * The modelled SPI flash array behind the operation block
 * (model 7 write side, Task BM): the machine binds this to its
 * XIP flash store, so a programmed byte is exactly what later
 * XIP reads — including the driver's data-polling verify —
 * observe. Addresses are physical flash offsets.
 */
export interface OpFlashDevice {
  /** Modelled part size in bytes (the probe-matched geometry: 8 MiB). */
  readonly size: number;
  /** Program one byte: NOR semantics, bits can only clear (new = old & data). */
  program(phys: number, data: number): void;
  /** Erase [phys, phys+len) back to 0xFF. */
  erase(phys: number, len: number): void;
  /**
   * One byte of the part's security registers (model 7,
   * Task BN): three 256-byte pages (reg 0..2, offset 0..255)
   * that the Read Security Register command (0x48) addresses —
   * a space separate from the main array: not XIP-visible,
   * not part of any firmware package, and on real hardware
   * factory-programmed with the module's configuration and
   * calibration data. Absent = the registers read as erased
   * (0xFF), a blank part.
   */
  readSecurityRegister?(reg: number, offset: number): number;
}

/** A flash-mutating effect of a completed transfer (model 7, Task BM). */
type OpPendingAction =
  | { kind: "wel"; value: boolean }
  | { kind: "program"; addr: number; data: Uint8Array }
  | { kind: "erase"; addr: number; len: number };
/**
 * The modelled SPI flash's JEDEC ID: the firmware chip table's
 * first 8 MiB entry (see model 7's data-path note — the three
 * 8 MiB entries differ only in these bytes).
 */
export const FLASH_JEDEC_ID = [0xef, 0x60, 0x17] as const;

/** Splice a sub-word write into a stored word (model 8's merged writes). */
function spliceWord(word: number, addr: number, size: 1 | 2 | 4, value: number): number {
  const shift = 8 * (addr & 3);
  const mask = ((size === 1 ? 0xff : 0xffff) << shift) >>> 0;
  return ((word & ~mask) | ((value << shift) & mask)) >>> 0;
}

/**
 * A "settle status" model (models 5 and 6 share the mechanism): a
 * hardware-owned status register whose single ready/done bit is
 * posted by the block once a modelled latency has elapsed since
 * the last write to the block's register span. The bit reads 0
 * before the block has ever been written.
 */
interface SettleModel {
  base: number;
  span: number;
  statusAddr: number;
  bit: number;
  micros: number;
  lastWrite: number;
}

export class Cm4Peripherals {
  /** Cycle at which the engine's busy bit was set, or -1 when idle. */
  private engineBusySinceCycle = -1;
  /** Stored value of +0x38 (bit 0 is overlaid by the busy model). */
  private engineStatusStored = 0;
  /**
   * Current read value of the +0x0C command/status register (model 3):
   * the last command written, replaced by the completion status (1)
   * when the operation completes. 0 before any command.
   */
  private engineCmdStatus = 0;
  /** Stored value of CKSYS +0x250 (busy bits overlaid by model 4). */
  private cksysSwitchStored = 0;
  /** Per-switch-bit busy start cycles (model 4); -1 when idle. */
  private readonly cksysBusySince: Record<number, number> = { 0: -1, 8: -1, 16: -1, 24: -1 };
  /** Firmware-owned bits of the operation block's +0x44 (model 7). */
  private opStored44 = 0;
  /** Firmware-owned bits of the operation block's +0x08 (model 7). */
  private opStored08 = 0;
  /** Current request state of +0x44 bits [25:24] (model 7). */
  private opRequested = false;
  /** Currently visible acknowledge state of +0x44 bits [28:27]. */
  private opAckPosted = false;
  /** Acknowledge state after the pending transition (model 7). */
  private opAckTarget = false;
  /** Cycle at which the pending acknowledge transition applies; -1 = none. */
  private opAckChangeAt = -1;
  /**
   * +0x44 bit 13 and +0x08 bit 8, posted with the first acknowledge
   * and latched (no code polls them after a stop; see model 7).
   */
  private opDoneLatched = false;
  /** Firmware-owned bits of the operation block's +0x00 (model 7). */
  private opStored00 = 0;
  /** Commit state (bit 2) of the last +0x00 write (model 7). */
  private opCtrlCommit = false;
  /** Currently visible posted state of +0x00 bit 1 (model 7). */
  private opCtrlPosted = false;
  /** Posted state of +0x00 bit 1 after the pending transition. */
  private opCtrlTarget = false;
  /** Cycle at which the pending +0x00 transition applies; -1 = none. */
  private opCtrlChangeAt = -1;
  /** Stored transmit length (+0x10) of the operation block (model 7, Task BK). */
  private opTxLen = 0;
  /** Stored receive length (+0x14) of the operation block (model 7, Task BK). */
  private opRxLen = 0;
  /** The operation block's data window, byte-accurate (model 7, Task BK). */
  private readonly opWindow = new Uint8Array(OP_WINDOW_SIZE);
  /**
   * The modelled SPI flash array (model 7 write side, Task BM):
   * bound by the machine to its XIP flash store; null in
   * standalone peripheral tests that do not bind one (transfers
   * then mutate nothing, as before this model half existed).
   */
  flashDevice: OpFlashDevice | null = null;
  /**
   * Machine services for the CCNI model (model 8, Task CG):
   * bound by the machine to its RAM2 payload windows and its
   * NVIC; null in standalone peripheral tests.
   */
  ccniLink: CcniLink | null = null;
  /** Stored words of the CM4-side CCNI block (model 8); index 1 (doorbell) never stores. */
  private readonly ccniCm4Words = new Uint32Array(4);
  /** Stored words of the DSP-side CCNI block (model 8). */
  private readonly ccniDspWords = new Uint32Array(4);
  /** Doorbell deliveries latched for the SoC to drain (model 8). */
  private ccniOutbox: CcniDoorbell[] = [];
  /** The modelled flash's write-enable latch (model 7, Task BM). */
  private opWel = false;
  /**
   * Flash-mutating effect of the transfer whose acknowledge is
   * posting, planned and applied inside updateOp (model 7,
   * Task BM); never set outside that completion point.
   */
  private opPendingAction: OpPendingAction | null = null;
  /** Stored bits of 0xA2080074 outside hardware-owned bit 8 (model 9). */
  private a208Stored = 0;
  /** Cycle the A208 busy bit was posted, or -1 when idle (model 9). */
  private a208BusySince = -1;
  /** Stored bits of 0xA0020004 outside busy bit 4 (model 13). */
  private a002Stored = 0;
  /** Cycle the A002 busy bit was raised, or -1 when idle (model 13). */
  private a002BusySince = -1;
  /** A21F status banks +0x100/+0x110 (model 10). */
  private readonly a21fStatus = new Uint32Array(2);
  /** A21F DSP-side pending banks +0x200/+0x210 (model 10). */
  private readonly a21fDspPending = new Uint32Array(2);
  /** A224 handshake state per register (model 11). */
  private readonly a224State = new Map<number, { current: number; target: number; changeAt: number }>();
  /** Settle-status models (5, 6 and 12); lastWrite = -1 until first write. */
  private readonly settleModels: SettleModel[] = [
    ...SUBSYS_BLOCK_BASES.map((base) => ({
      base, span: 0x100, statusAddr: (base + SUBSYS_STATUS_OFFSET) >>> 0,
      bit: SUBSYS_READY_BIT, micros: BLOCK_READY_MICROS, lastWrite: -1,
    })),
    {
      base: UPLOAD_BLOCK_BASE, span: 0x1000, statusAddr: (UPLOAD_BLOCK_BASE + UPLOAD_STATUS_OFFSET) >>> 0,
      bit: UPLOAD_DONE_BIT, micros: UPLOAD_DONE_MICROS, lastWrite: -1,
    },
    {
      // Model 12 (Task CM): channel block status +0x80 bit 0.
      base: A00C_BLOCK_BASE, span: 0x100, statusAddr: (A00C_BLOCK_BASE + 0x80) >>> 0,
      bit: 0, micros: BLOCK_READY_MICROS, lastWrite: -1,
    },
  ];
  /** Firmware control bits of each subsystem block's +0x20 (model 5b); the hardware-owned completion positions are masked out at read. */
  private readonly subsysStored20 = new Uint32Array(SUBSYS_BLOCK_BASES.length);
  /** Pending operation kind per subsystem block: 0 = none, 1 or 2 (model 5b). */
  private readonly subsysArmed = new Uint8Array(SUBSYS_BLOCK_BASES.length);
  /** Latched posted completion bits of +0x20 per subsystem block (model 5b). */
  private readonly subsysPosted = new Uint32Array(SUBSYS_BLOCK_BASES.length);

  constructor(private readonly clockHz: () => number) {}

  /**
   * Apply the subsystem completion transition (model 5b): while an
   * operation kind is armed for a block, its +0x20 completion bit
   * posts once SUBSYS_DONE_MICROS have elapsed since the block's
   * last span write (model 5's settle timestamp) and latches until
   * a disarm or a new arm clears it (in write()).
   */
  private updateSubsysDone(idx: number, cycles: number): void {
    if (this.subsysArmed[idx] === 0 || this.subsysPosted[idx] !== 0) return;
    const sm = this.settleModels.find((s) => s.base === SUBSYS_BLOCK_BASES[idx]);
    if (!sm || sm.lastWrite < 0) return;
    const elapsedMicros = (cycles - sm.lastWrite) / Math.max(1, this.clockHz() / 1_000_000);
    if (elapsedMicros >= SUBSYS_DONE_MICROS) {
      this.subsysPosted[idx] = 1 << (this.subsysArmed[idx] === 1 ? SUBSYS_KIND1_DONE_BIT : SUBSYS_KIND2_DONE_BIT);
    }
  }

  /**
   * Free-running GPT counter value for a core cycle count
   * (model 1): ticks at the firmware-proven 32.768 kHz rate
   * (GPT_RATE_HZ) against the core's cycle base — one tick
   * per clockHz/32768 cycles (≈6347.66 cycles at 208 MHz).
   * The cycle base itself is the core's modelled cycle count
   * (cm4.ts: TRM-table cycle costs at the stated clock), so
   * the residual approximation is the cycle model's, not a
   * rate factor. Products stay exact in double precision for
   * any realistic run length (cycles × 32768 « 2^53).
   */
  gptCounter(cycles: number): number {
    const hz = Math.max(1, this.clockHz());
    return Math.floor((cycles * GPT_RATE_HZ) / hz) >>> 0;
  }

  /**
   * Apply the engine completion transition if the modelled latency
   * has elapsed since the busy bit was set: the busy bit clears and
   * the +0x0C command/status register posts its success status (1).
   * One event, both halves of the contract (models 2 and 3).
   */
  private updateEngine(cycles: number): void {
    if (this.engineBusySinceCycle < 0) return;
    const elapsedMicros = (cycles - this.engineBusySinceCycle) / Math.max(1, this.clockHz() / 1_000_000);
    if (elapsedMicros >= ENGINE_BUSY_MICROS) {
      this.engineBusySinceCycle = -1;
      this.engineStatusStored = (this.engineStatusStored & ~1) >>> 0;
      this.engineCmdStatus = 1;
    }
  }

  /**
   * Apply any elapsed clock-switch completions (model 4): a busy bit
   * whose modelled latency has passed clears in the stored word.
   */
  private updateCksys(cycles: number): void {
    const perMicro = Math.max(1, this.clockHz() / 1_000_000);
    for (const bit of CKSYS_SWITCH_BITS) {
      const since = this.cksysBusySince[bit];
      if (since >= 0 && (cycles - since) / perMicro >= CLOCK_SWITCH_MICROS) {
        this.cksysBusySince[bit] = -1;
        this.cksysSwitchStored = (this.cksysSwitchStored & ~(1 << bit)) >>> 0;
      }
    }
  }

  /** Elapsed modelled microseconds since `since` (models 9/11/13). */
  private elapsedMicros(since: number, cycles: number): number {
    return (cycles - since) / Math.max(1, this.clockHz() / 1_000_000);
  }

  /**
   * Apply the operation block's pending acknowledge transition if
   * its modelled latency has elapsed (model 7): the visible
   * acknowledge follows the request state OP_POST_MICROS after
   * the request last changed, and the first posting latches the
   * two further status bits (+0x44 bit 13, +0x08 bit 8).
   */
  private updateOp(cycles: number): void {
    if (this.opAckChangeAt >= 0 && cycles >= this.opAckChangeAt) {
      this.opAckChangeAt = -1;
      this.opAckPosted = this.opAckTarget;
      if (this.opAckPosted) {
        this.opDoneLatched = true;
      }
      // A request withdrawn before posting never reaches this
      // branch with a posting: no transfer ran, nothing to drop.
    }
    if (this.opCtrlChangeAt >= 0 && cycles >= this.opCtrlChangeAt) {
      this.opCtrlChangeAt = -1;
      this.opCtrlPosted = this.opCtrlTarget;
      if (this.opCtrlPosted) {
        // The finalise commit posting is the transfer's
        // execution point (model 7, Tasks BK/BM): the device
        // response lands in the window behind the transmit
        // stream — where the transfer function's copy-out
        // reads it after stop — and the transfer's effect on
        // the modelled flash array lands with it. Both are
        // computed from the window and length registers as
        // they stand HERE, not at the +0x44 request: the
        // window log of the mapped boot (Task BM) shows the
        // transfer function staging its stream AFTER the
        // start request in every one of its exchanges (the
        // start handshake engages the block; the commit runs
        // the transfer — the reading AZ's "+0x00 bit 1 is the
        // result-posted status" already implied). Task BK
        // deposited at the acknowledge posting, which the
        // same log refutes: the NVDM program sequence's WREN
        // is staged ~1,000 instructions after its start
        // request, past the acknowledge latency, so an
        // acknowledge-time snapshot executes the previous
        // exchange's stream.
        const resp = this.opComputeResponse();
        if (resp) {
          for (let i = 0; i < resp.bytes.length && resp.offset + i < OP_WINDOW_SIZE; i++) {
            this.opWindow[resp.offset + i] = resp.bytes[i];
          }
        }
        this.opPendingAction = this.opPlanAction();
        this.opApplyAction();
      }
    }
  }

  /**
   * Compute the modelled flash's response to the transfer the
   * window currently describes (model 7, Task BK): the transmit
   * stream at +0x800, its length in +0x10, the receive length
   * in +0x14. RDID answers with the modelled JEDEC ID repeated
   * cyclically; RDSR/RDSR2 answer the modelled status registers
   * (Task BM); Read Security Register answers from the bound
   * device's security-register space (Task BN); any other
   * opcode is answered with 0xFF bytes (no data driven). Null
   * when no receive phase is described.
   */
  private opComputeResponse(): { offset: number; bytes: Uint8Array } | null {
    const txLen = this.opTxLen;
    const rxLen = this.opRxLen;
    if (txLen <= 0 || rxLen <= 0 || txLen >= OP_WINDOW_SIZE) return null;
    const bytes = new Uint8Array(rxLen);
    switch (this.opWindow[0]) {
      case SPI_RDID_OPCODE:
        for (let i = 0; i < rxLen; i++) bytes[i] = FLASH_JEDEC_ID[i % FLASH_JEDEC_ID.length];
        break;
      case SPI_READ_SECURITY_OPCODE: {
        // Read Security Register (Task BN): the 24-bit address
        // behind the opcode selects one of the part's three
        // 256-byte security registers in its [15:12] field
        // (1..3) with the byte offset in [7:0] — the formation
        // the boot's staged command words show verbatim
        // (offset 0x33 → address 0x001033, offset 0x1A3 →
        // 0x0020A3, through the storage layer's +0x100 bias).
        // The first received byte is the command's dummy
        // cycle: the device drives no data, modelled 0xFF like
        // every undriven byte, and the driver discards it (it
        // reads the byte at window + txLen + 1). From the
        // second byte the register streams sequentially,
        // wrapping within its 256 bytes, as the part does. An
        // address naming no register (field 0 or above 3)
        // drives no data at all.
        bytes.fill(0xff);
        if (txLen >= 4) {
          const addr24 = ((this.opWindow[1] << 16) | (this.opWindow[2] << 8) | this.opWindow[3]) >>> 0;
          const reg = ((addr24 >>> 12) & 0xf) - 1;
          if (reg >= 0 && reg <= 2) {
            for (let i = 1; i < rxLen; i++) {
              bytes[i] = this.flashDevice?.readSecurityRegister?.(reg, (addr24 + i - 1) & 0xff) ?? 0xff;
            }
          }
        }
        break;
      }
      case SPI_RDSR_OPCODE:
        // Modelled SR1: WIP (bit 0) is 0 — the transfer has
        // completed by the time a response can be observed —
        // and WEL (bit 1) follows the modelled latch. No
        // modelled state sets any other SR1 bit.
        bytes.fill(this.opWel ? 0x02 : 0x00);
        break;
      case SPI_RDSR2_OPCODE:
        // Modelled SR2: no modelled state sets any bit; in
        // particular the suspend bit (bit 7) the driver's
        // program-status function gates on reads 0.
        bytes.fill(0x00);
        break;
      default:
        bytes.fill(0xff);
        break;
    }
    return { offset: txLen, bytes };
  }

  /**
   * Compute the modelled flash's state effect of the transfer
   * the window currently describes (model 7 write side,
   * Task BM): the command byte at +0x800, for addressed
   * commands the 24-bit address in the three bytes behind it,
   * for Page Program the payload behind those. WREN/WRDI move
   * the write-enable latch; program/erase effects are gated
   * on the latch when applied (opApplyAction), as the part
   * gates them. Anything else has no state effect.
   */
  private opPlanAction(): OpPendingAction | null {
    const txLen = this.opTxLen;
    if (txLen <= 0 || txLen > OP_WINDOW_SIZE) return null;
    const addr24 = txLen >= 4
      ? ((this.opWindow[1] << 16) | (this.opWindow[2] << 8) | this.opWindow[3]) >>> 0
      : 0;
    switch (this.opWindow[0]) {
      case SPI_WREN_OPCODE: return { kind: "wel", value: true };
      case SPI_WRDI_OPCODE: return { kind: "wel", value: false };
      case SPI_PP_OPCODE:
        if (txLen <= 4) return null;
        return { kind: "program", addr: addr24, data: this.opWindow.slice(4, txLen) };
      case SPI_SE_OPCODE: return { kind: "erase", addr: (addr24 & ~0xfff) >>> 0, len: 0x1000 };
      case SPI_BE_OPCODE: return { kind: "erase", addr: (addr24 & ~0xffff) >>> 0, len: 0x10000 };
      case SPI_CE_OPCODE: return { kind: "erase", addr: 0, len: this.flashDevice?.size ?? 0 };
      default: return null;
    }
  }

  /**
   * Apply the pending transfer effect at the finalise commit
   * posting (model 7 write side, Task BM): the latch moves
   * unconditionally; a program/erase runs only with the latch
   * set and a device bound, and completing one clears the
   * latch, as the part does. Page Program wraps its address
   * within the 256-byte page, per the chip-table parts.
   */
  private opApplyAction(): void {
    const a = this.opPendingAction;
    this.opPendingAction = null;
    if (!a) return;
    if (a.kind === "wel") {
      this.opWel = a.value;
      return;
    }
    const dev = this.flashDevice;
    if (!dev || !this.opWel) return;
    if (a.kind === "program") {
      const pageBase = (a.addr & ~0xff) >>> 0;
      for (let i = 0; i < a.data.length; i++) {
        const phys = (pageBase | ((a.addr + i) & 0xff)) >>> 0;
        if (phys < dev.size) dev.program(phys, a.data[i]);
      }
    } else {
      const len = Math.min(a.len, Math.max(0, dev.size - a.addr));
      if (len > 0) dev.erase(a.addr, len);
    }
    this.opWel = false;
  }

  /**
   * Read overlay for the modelled registers. Returns the value to return,
   * or null when the address is not modelled (caller falls back to the
   * generic store-and-return MMIO). `size` is the access size in
   * bytes (default 4, the historical call form): for the
   * operation block's registers and data window, sub-word reads
   * return the addressed slice/bytes (model 7's copy-out is
   * byte-wise, Task BK); other models keep the word form.
   */
  read(addr: number, cycles: number, size: 1 | 2 | 4 = 4): number | null {
    const aligned = (addr & ~3) >>> 0;
    const slice = (word: number): number => {
      if (size === 4) return word >>> 0;
      const shift = 8 * (addr & 3);
      return (word >>> shift) & (size === 1 ? 0xff : 0xffff);
    };
    if (addr >= OP_BLOCK_BASE + OP_WINDOW_OFFSET && addr + size <= OP_BLOCK_BASE + OP_WINDOW_OFFSET + OP_WINDOW_SIZE) {
      // Operation block data window (model 7, Task BK):
      // byte-accurate; the response deposit lands here.
      this.updateOp(cycles);
      const off = addr - (OP_BLOCK_BASE + OP_WINDOW_OFFSET);
      let v = 0;
      for (let i = 0; i < size; i++) v |= this.opWindow[off + i] << (8 * i);
      return v >>> 0;
    }
    if (aligned === (OP_BLOCK_BASE + OP_TXLEN_OFFSET)) return slice(this.opTxLen);
    if (aligned === (OP_BLOCK_BASE + OP_RXLEN_OFFSET)) return slice(this.opRxLen);
    if (aligned === (OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET)) {
      // Operation block +0x44 (model 7): firmware-owned bits from
      // the store, hardware-owned status bits overlaid.
      this.updateOp(cycles);
      let v = this.opStored44;
      if (this.opAckPosted) v |= OP_ACK_MASK;
      if (this.opDoneLatched) v |= 1 << OP_DONE_BIT;
      return slice(v);
    }
    if (aligned === (OP_BLOCK_BASE + OP_STATUS2_OFFSET)) {
      // Operation block +0x08 (model 7): bit 8 is the block's
      // posted status; all other bits are firmware-owned.
      this.updateOp(cycles);
      let v = this.opStored08;
      if (this.opDoneLatched) v |= 1 << OP_READY_BIT;
      return slice(v);
    }
    if (aligned === (OP_BLOCK_BASE + OP_CTRL_OFFSET)) {
      // Operation block +0x00 (model 7): bit 1 is the block's
      // posted result status; bit 0 is never posted (reads 0,
      // the only value any trajectory observes); all other
      // bits are firmware-owned.
      this.updateOp(cycles);
      let v = this.opStored00;
      if (this.opCtrlPosted) v |= 1 << OP_CTRL_DONE_BIT;
      return slice(v);
    }
    if (aligned >= CCNI_CM4_BASE && aligned < CCNI_CM4_BASE + 0x10) {
      // CCNI CM4-side block (model 8): the doorbell word (index
      // 1) reads 0 — writes are events, not state (see header).
      return slice(this.ccniCm4Words[(aligned - CCNI_CM4_BASE) >>> 2]);
    }
    if (aligned >= CCNI_DSP_BASE && aligned < CCNI_DSP_BASE + 0x10) {
      // CCNI DSP-side block (model 8): all four words stored;
      // the pending word (index 3) is overlaid by posts and by
      // the in-service clear mechanism, both in the store.
      return slice(this.ccniDspWords[(aligned - CCNI_DSP_BASE) >>> 2]);
    }
    if (
      aligned >= GPT_CHANNEL_BASE && aligned < GPT_CHANNEL_BASE + 0x500 &&
      (aligned & 0xff) === 0x18
    ) return slice(this.gptCounter(cycles));
    if (aligned === GPT_STATUS_PAGE + 0x20 || aligned === GPT_STATUS_PAGE + 0x24) return 0;
    if (aligned === CKSYS_SWITCH_ADDR) {
      this.updateCksys(cycles);
      let v = this.cksysSwitchStored;
      for (const bit of CKSYS_SWITCH_BITS) if (this.cksysBusySince[bit] >= 0) v |= 1 << bit;
      return slice(v);
    }
    for (let i = 0; i < SUBSYS_BLOCK_BASES.length; i++) {
      if (aligned === (SUBSYS_BLOCK_BASES[i] + SUBSYS_DONE_OFFSET)) {
        // Subsystem completion register +0x20 (model 5b): the
        // stored control bits with the hardware-owned completion
        // positions masked out, overlaid with the posted
        // completion of the armed operation kind.
        this.updateSubsysDone(i, cycles);
        return slice((this.subsysStored20[i] & ~SUBSYS_DONE_HW_MASK) | this.subsysPosted[i]);
      }
    }
    for (const sm of this.settleModels) {
      if (aligned === sm.statusAddr) {
        // Settle status (models 5 and 6): the ready/done bit reads
        // 1 once the modelled latency has elapsed since the block's
        // last write; 0 before the block has ever been written.
        if (sm.lastWrite < 0) return 0;
        const elapsedMicros = (cycles - sm.lastWrite) / Math.max(1, this.clockHz() / 1_000_000);
        return slice(elapsedMicros >= sm.micros ? 1 << sm.bit : 0);
      }
    }
    if (aligned === ENGINE_STATUS_ADDR) {
      this.updateEngine(cycles);
      let v = this.engineStatusStored;
      if (this.engineBusySinceCycle >= 0) v |= 1;
      return slice(v);
    }
    if (aligned === ENGINE_CMD_STATUS_ADDR) {
      this.updateEngine(cycles);
      return slice(this.engineCmdStatus);
    }
    if (aligned === A208_COMMIT_ADDR) {
      // Model 9: bit 8 is the block's busy status, posted for
      // A208_BUSY_MICROS after a commit write raises bit 0.
      let v = this.a208Stored;
      if (this.a208BusySince >= 0 && this.elapsedMicros(this.a208BusySince, cycles) < A208_BUSY_MICROS) v |= 1 << 8;
      return slice(v);
    }
    if (aligned === A002_BUSY_ADDR) {
      // Model 13: bit 4 self-clears after the modelled latency.
      let v = this.a002Stored;
      if (this.a002BusySince >= 0 && this.elapsedMicros(this.a002BusySince, cycles) < ENGINE_BUSY_MICROS) v |= 1 << 4;
      return slice(v);
    }
    if (aligned === A21F_BLOCK_BASE + 0x100) return slice(this.a21fStatus[0]);
    if (aligned === A21F_BLOCK_BASE + 0x110) return slice(this.a21fStatus[1]);
    if (aligned === A21F_BLOCK_BASE + 0x200) return slice(this.a21fDspPending[0]);
    if (aligned === A21F_BLOCK_BASE + 0x210) return slice(this.a21fDspPending[1]);
    if ((A224_HANDSHAKE_ADDRS as readonly number[]).includes(aligned)) {
      // Model 11: the posted value follows the last write after
      // A224_POST_MICROS (1 -> 0x101, anything else -> 0).
      const st = this.a224State.get(aligned);
      if (!st) return 0;
      if (st.changeAt >= 0 && cycles >= st.changeAt) { st.current = st.target; st.changeAt = -1; }
      return slice(st.current);
    }
    if ((IRQ_STATUS_BASES as readonly number[]).includes(aligned)) return 0;
    if (aligned === A205_ID_ADDRS[0]) return slice(A205_ID_VALUES[0]);
    if (aligned === A205_ID_ADDRS[1]) return slice(A205_ID_VALUES[1]);
    if (aligned === 0xa2050004) return 0;
    return null;
  }

  /**
   * Write overlay. Returns true when the write is fully handled by a
   * model; false lets the caller apply its generic store as well.
   */
  write(addr: number, size: 1 | 2 | 4, value: number, cycles: number): boolean {
    const aligned = (addr & ~3) >>> 0;
    if (size < 4) {
      // Sub-word writes to modelled word registers splice into
      // the addressed lane (Task CM): the previous behaviour —
      // not claiming the write, so the machine's generic store
      // clobbered the whole word with the bare sub-word value
      // and the model read shadowed it — silently lost the
      // write and corrupted sibling bytes. Merge against the
      // register's current read value and re-enter as a word
      // write so each model's contract applies uniformly.
      const modelledWord =
        aligned === ENGINE_STATUS_ADDR || aligned === ENGINE_CMD_STATUS_ADDR ||
        aligned === CKSYS_SWITCH_ADDR || aligned === A208_COMMIT_ADDR ||
        aligned === A002_BUSY_ADDR ||
        (A224_HANDSHAKE_ADDRS as readonly number[]).includes(aligned) ||
        aligned === OP_BLOCK_BASE + OP_CTRL_OFFSET ||
        aligned === OP_BLOCK_BASE + OP_STATUS2_OFFSET ||
        aligned === OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET ||
        aligned === OP_BLOCK_BASE + OP_TXLEN_OFFSET ||
        aligned === OP_BLOCK_BASE + OP_RXLEN_OFFSET ||
        (aligned >= A21F_BLOCK_BASE + 0x100 && aligned < A21F_BLOCK_BASE + 0x120) ||
        (aligned >= A21F_BLOCK_BASE + 0x200 && aligned < A21F_BLOCK_BASE + 0x220);
      if (modelledWord) {
        const current = this.read(aligned, cycles, 4) ?? 0;
        return this.write(aligned, 4, spliceWord(current, addr, size, value), cycles);
      }
    }
    if (addr >= OP_BLOCK_BASE + OP_WINDOW_OFFSET && addr + size <= OP_BLOCK_BASE + OP_WINDOW_OFFSET + OP_WINDOW_SIZE) {
      // Operation block data window (model 7, Task BK): the
      // transfer function stages its transmit stream here with
      // byte and word stores; stored byte-accurately.
      const off = addr - (OP_BLOCK_BASE + OP_WINDOW_OFFSET);
      for (let i = 0; i < size; i++) this.opWindow[off + i] = (value >>> (8 * i)) & 0xff;
      return true;
    }
    if (aligned === (OP_BLOCK_BASE + OP_TXLEN_OFFSET) && size === 4) {
      // Operation block +0x10 (model 7, Task BK): the transfer's
      // transmit length, written by the transfer function
      // immediately before every start.
      this.opTxLen = value >>> 0;
      return true;
    }
    if (aligned === (OP_BLOCK_BASE + OP_RXLEN_OFFSET) && size === 4) {
      // Operation block +0x14 (model 7, Task BK): the transfer's
      // receive length, likewise.
      this.opRxLen = value >>> 0;
      return true;
    }
    if (aligned === (OP_BLOCK_BASE + OP_CTRL_STATUS_OFFSET) && size === 4) {
      // Operation block +0x44 (model 7): a write whose request
      // field [25:24] changes state starts the block's posting
      // latency in that direction; the hardware-owned status
      // positions are masked out of the stored word so a
      // firmware read-modify-write cannot latch them.
      const req = (value & OP_REQUEST_MASK) === OP_REQUEST_MASK;
      if (req !== this.opRequested) {
        this.opRequested = req;
        this.opAckTarget = req;
        const perMicro = Math.max(1, this.clockHz() / 1_000_000);
        this.opAckChangeAt = cycles + OP_POST_MICROS * perMicro;
        // A start request engages the block for the transfer
        // the window and the length registers will describe;
        // the transfer itself executes at the finalise commit
        // posting (in updateOp), which is where the response
        // and the flash-array effect are computed (model 7,
        // Tasks BK/BM).
      }
      this.opStored44 = (value & ~OP_HW_BITS_44) >>> 0;
      return true;
    }
    if (aligned === (OP_BLOCK_BASE + OP_STATUS2_OFFSET) && size === 4) {
      // Operation block +0x08 (model 7): bit 8 is hardware-owned
      // and masked out of the stored word; the rest is stored.
      this.opStored08 = (value & ~(1 << OP_READY_BIT)) >>> 0;
      return true;
    }
    if (aligned === (OP_BLOCK_BASE + OP_CTRL_OFFSET) && size === 4) {
      // Operation block +0x00 (model 7): the posted-result bit
      // follows the write's commit bit (bit 2) with the posting
      // latency in both directions — the finalise helper's
      // commit write posts it, stop's release write clears it.
      // Bits 0 and 1 are masked out of the stored word.
      const commit = (value & (1 << OP_CTRL_COMMIT_BIT)) !== 0;
      if (commit !== this.opCtrlCommit) {
        this.opCtrlCommit = commit;
        this.opCtrlTarget = commit;
        const perMicro = Math.max(1, this.clockHz() / 1_000_000);
        this.opCtrlChangeAt = cycles + OP_POST_MICROS * perMicro;
      }
      this.opStored00 = (value & ~OP_HW_BITS_00) >>> 0;
      return true;
    }
    // Settle-status blocks (models 5 and 6): a write anywhere in a
    // block's register span restarts its settle timer. The write
    // itself is NOT claimed — the blocks' config registers keep
    // their values in the caller's generic store, which the
    // firmware reads back (e.g. read-modify-write of +0x0E).
    for (const sm of this.settleModels) {
      if (aligned >= sm.base && aligned < sm.base + sm.span) sm.lastWrite = cycles;
    }
    // Subsystem completion model (5b): the arm/disarm events are
    // writes within the same spans, observed here after the
    // settle timestamps above have taken the write into account.
    for (let i = 0; i < SUBSYS_BLOCK_BASES.length; i++) {
      const base = SUBSYS_BLOCK_BASES[i];
      if (aligned < base || aligned >= base + 0x100) continue;
      if (aligned === base + SUBSYS_DONE_OFFSET) {
        // A write covering the +0x20 word: merge the written
        // lanes into the control store, and read the arm/disarm
        // event off byte 0 when the write covers it — the kind-1
        // profile's byte-3 acknowledge and other lane writes
        // carry no arm event. Claimed: the read side of +0x20
        // is the model's (stored control | posted completion),
        // so the generic store must not shadow it.
        let merged = this.subsysStored20[i];
        for (let b = 0; b < size; b++) {
          const shift = 8 * (addr + b - aligned);
          merged = (merged & ~(0xff << shift)) | (((value >>> (8 * b)) & 0xff) << shift);
        }
        this.subsysStored20[i] = merged >>> 0;
        if (addr <= base + SUBSYS_DONE_OFFSET && base + SUBSYS_DONE_OFFSET < addr + size) {
          const byte0 = (value >>> (8 * (base + SUBSYS_DONE_OFFSET - addr))) & 0xff;
          // A fresh arm or a disarm both retire the previous
          // operation's latched completion.
          this.subsysPosted[i] = 0;
          this.subsysArmed[i] = byte0 & 1 ? 2 : 0;
        }
        return true;
      }
      if (aligned === (base + SUBSYS_ARM_OFFSET) && size === 4 && (value & (1 << SUBSYS_KIND1_ARM_BIT)) !== 0) {
        // The kind-1 profile's +0x48 write: bit 8 is ORed in
        // unconditionally there and set by no other writer.
        this.subsysArmed[i] = 1;
        this.subsysPosted[i] = 0;
      }
    }
    if (aligned === ENGINE_STATUS_ADDR && size === 4) {
      this.engineStatusStored = value >>> 0;
      // A word write setting bit 0 starts the operation (model 2); a
      // write clearing bit 0 leaves the block idle.
      this.engineBusySinceCycle = (value & 1) !== 0 ? cycles : -1;
      return true;
    }
    if (aligned === CKSYS_SWITCH_ADDR && size === 4) {
      // Clock-switch register (model 4): settle elapsed completions
      // first, then a 0->1 transition on a busy bit starts its timer
      // and a written 0 cancels it. Other bits are stored verbatim.
      this.updateCksys(cycles);
      for (const bit of CKSYS_SWITCH_BITS) {
        const was = (this.cksysSwitchStored >>> bit) & 1;
        const is = (value >>> bit) & 1;
        if (is === 1 && was === 0) this.cksysBusySince[bit] = cycles;
        else if (is === 0) this.cksysBusySince[bit] = -1;
      }
      this.cksysSwitchStored = value >>> 0;
      return true;
    }
    if (aligned === ENGINE_CMD_STATUS_ADDR && size === 4) {
      // A command write (model 3): the register reads back as the
      // command until the operation completes and posts its status.
      // (The completion transition itself is applied on reads, as in
      // model 2 — the firmware only ever observes it by reading.)
      this.engineCmdStatus = value >>> 0;
      return true;
    }
    if (aligned >= CCNI_CM4_BASE && aligned < CCNI_CM4_BASE + 0x10) {
      // CCNI CM4-side block (model 8). Firmware accesses are
      // word-wide; sub-word writes are merged into the word so
      // the semantics below apply uniformly.
      const idx = (aligned - CCNI_CM4_BASE) >>> 2;
      const merged = size === 4 ? value >>> 0 : spliceWord(this.ccniCm4Words[idx], addr, size, value);
      if (idx === 1) this.ccniRing(merged);
      else if (idx === 3) { /* busy word: hardware-owned, writes ignored */ }
      else if (idx === 0) {
        // In-service word (model 15, Task CM): a 0->1 transition
        // retires the channel's pending/busy bit, symmetric to
        // the proven DSP-side handshake.
        const newlySet = (merged & ~this.ccniCm4Words[0]) >>> 0;
        this.ccniCm4Words[0] = merged;
        this.ccniCm4Words[3] = (this.ccniCm4Words[3] & ~newlySet) >>> 0;
      } else this.ccniCm4Words[idx] = merged;
      return true;
    }
    if (aligned >= CCNI_DSP_BASE && aligned < CCNI_DSP_BASE + 0x10) {
      // CCNI DSP-side block (model 8).
      const idx = (aligned - CCNI_DSP_BASE) >>> 2;
      const merged = size === 4 ? value >>> 0 : spliceWord(this.ccniDspWords[idx], addr, size, value);
      if (idx === 0) {
        // In-service word: a bit that transitions 0->1 retires
        // the channel's pending bit (model 8, code-forced
        // inference — see the header note).
        const newlySet = (merged & ~this.ccniDspWords[0]) >>> 0;
        this.ccniDspWords[0] = merged;
        this.ccniDspWords[3] = (this.ccniDspWords[3] & ~newlySet) >>> 0;
      } else if (idx === 1) {
        // Doorbell (model 15, Task CM): the DSP send function
        // (DSP file 0x17840) rings here after staging the RX
        // payload; posting the pending bits + IRQ 19 is exactly
        // ccniPostFromDsp's effect. Reads return 0.
        this.ccniDspWords[3] = (this.ccniDspWords[3] | merged) >>> 0;
        this.ccniLink?.pendIrq();
      } else if (idx === 3) {
        // Pending word: hardware-owned (model 15). The DSP send
        // function only reads it as its busy check; a firmware
        // write must not fabricate or retire a pend.
      } else {
        this.ccniDspWords[idx] = merged;
      }
      return true;
    }
    if (
      (aligned >= GPT_CHANNEL_BASE && aligned < GPT_CHANNEL_BASE + 0x500 && (aligned & 0xff) === 0x18) ||
      aligned === GPT_STATUS_PAGE + 0x20 || aligned === GPT_STATUS_PAGE + 0x24 ||
      (IRQ_STATUS_BASES as readonly number[]).includes(aligned) ||
      aligned === A205_ID_ADDRS[0] || aligned === A205_ID_ADDRS[1] || aligned === 0xa2050004
    ) {
      // Hardware-owned read-only registers (models 1/14):
      // writes are claimed and ignored so firmware cannot latch
      // a fabricated counter/status/identity value.
      return true;
    }
    if (aligned === A208_COMMIT_ADDR && size === 4) {
      // Model 9: raising bit 0 starts the commit; bit 8 is
      // hardware-owned and masked out of the stored word.
      this.a208Stored = (value & ~(1 << 8)) >>> 0;
      // Every commit write re-triggers, even though bit 0 stays
      // set in the stored word between commits (the helper
      // read-modify-writes it each time).
      if ((value & 1) !== 0) this.a208BusySince = cycles;
      else if ((value & 1) === 0) this.a208BusySince = -1;
      return true;
    }
    if (aligned === A002_BUSY_ADDR && size === 4) {
      // Model 13: raising bit 4 starts the operation; hardware
      // clears it after the modelled latency.
      const was = (this.a002Stored >>> 4) & 1;
      this.a002Stored = (value & ~(1 << 4)) >>> 0;
      if (((value >>> 4) & 1) !== 0 && was === 0) this.a002BusySince = cycles;
      else if (((value >>> 4) & 1) === 0) this.a002BusySince = -1;
      return true;
    }
    if (aligned >= A21F_BLOCK_BASE + 0x100 && aligned < A21F_BLOCK_BASE + 0x120 && size === 4) {
      // Model 10: status banks are read-only; +0x104/+0x114 set,
      // +0x108/+0x118 clear, verified by the helpers' read-back.
      const bank = aligned >= A21F_BLOCK_BASE + 0x110 ? 1 : 0;
      const off = aligned - (A21F_BLOCK_BASE + bank * 0x10);
      if (off === 0x104) this.a21fStatus[bank] = (this.a21fStatus[bank] | value) >>> 0;
      else if (off === 0x108) this.a21fStatus[bank] = (this.a21fStatus[bank] & ~value) >>> 0;
      return true;
    }
    if (aligned >= A21F_BLOCK_BASE + 0x200 && aligned < A21F_BLOCK_BASE + 0x220 && size === 4) {
      // Model 10, DSP side: pending banks read-only; the clear
      // registers take a keep-mask (pending &= written value).
      const bank = aligned >= A21F_BLOCK_BASE + 0x210 ? 1 : 0;
      const off = aligned - (A21F_BLOCK_BASE + bank * 0x10);
      if (off === 0x208) this.a21fDspPending[bank] = (this.a21fDspPending[bank] & value) >>> 0;
      return true;
    }
    if ((A224_HANDSHAKE_ADDRS as readonly number[]).includes(aligned) && size === 4) {
      // Model 11: write 1 -> posts 0x101; write the saved value
      // back -> posts 0; both after A224_POST_MICROS.
      const perMicro = Math.max(1, this.clockHz() / 1_000_000);
      const prev = this.a224State.get(aligned);
      let current = prev?.current ?? 0;
      if (prev && prev.changeAt >= 0 && cycles >= prev.changeAt) current = prev.target;
      this.a224State.set(aligned, {
        current,
        target: value === 1 ? 0x101 : 0,
        changeAt: cycles + A224_POST_MICROS * perMicro,
      });
      return true;
    }
    return false;
  }

  /**
   * Ring the CCNI doorbell (model 8): every channel whose bit
   * is 1 in the written value delivers. Channels 0..7 carry a
   * 2-word payload latched from the TX window at ring time;
   * channels 8..31 are bare events (the send body's validator
   * copies no payload for them). The channel's busy bit is set;
   * it clears when the DSP side consumes the message.
   */
  private ccniRing(value: number): void {
    for (let ch = 0; ch < 32; ch++) {
      if (((value >>> ch) & 1) === 0) continue;
      let word0 = 0, word1 = 0;
      if (ch < 8 && this.ccniLink) [word0, word1] = this.ccniLink.readTxPayload(ch);
      this.ccniOutbox.push({ channel: ch, word0: word0 >>> 0, word1: word1 >>> 0 });
      this.ccniCm4Words[3] = (this.ccniCm4Words[3] | ((1 << ch) >>> 0)) >>> 0;
    }
  }

  /** Drain the latched doorbell deliveries (model 8; the SoC's service point). */
  takeCcniDoorbells(): CcniDoorbell[] {
    const out = this.ccniOutbox;
    this.ccniOutbox = [];
    return out;
  }

  /** The DSP side consumed channel ch's message: clear its busy bit (model 8). */
  ccniCompleteFromDsp(channel: number): void {
    this.ccniCm4Words[3] = (this.ccniCm4Words[3] & ~((1 << channel) >>> 0)) >>> 0;
  }

  /**
   * Post a DSP->CM4 message (model 8): the payload lands in the
   * RX window (channels 0..7), the pending bit is set in the
   * DSP-side block, and IRQ 19 is pended — the CM4's own
   * dispatcher (flash 0x081D0074) does the rest when the core
   * takes the interrupt.
   */
  ccniPostFromDsp(channel: number, word0: number, word1: number): void {
    if (channel < 8 && this.ccniLink) this.ccniLink.writeRxPayload(channel, word0 >>> 0, word1 >>> 0);
    this.ccniDspWords[3] = (this.ccniDspWords[3] | ((1 << channel) >>> 0)) >>> 0;
    this.ccniLink?.pendIrq();
  }

  /** Test/debug view: the CM4-side busy word (model 8). */
  get ccniBusyWord(): number {
    return this.ccniCm4Words[3] >>> 0;
  }

  /** Test/debug view: the DSP-side pending word (model 8). */
  get ccniPendingWord(): number {
    return this.ccniDspWords[3] >>> 0;
  }

  /** Test/debug view: the DSP-side in-service word (model 8). */
  get ccniInServiceWord(): number {
    return this.ccniDspWords[0] >>> 0;
  }

  /** Test/debug view: is the engine modelled busy right now? */
  get engineBusy(): boolean {
    return this.engineBusySinceCycle >= 0;
  }

  /** Test/debug view: the operation block's request state (model 7). */
  get opRequestedNow(): boolean {
    return this.opRequested;
  }
}
