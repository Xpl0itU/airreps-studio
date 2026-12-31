# ULTRA 1.7.0: known vs not known

Written 2026-12-31 for the v7 difference dossier. The left side is what the
programme's own records establish about ULTRA 1.7.0 as a build. The right
side is what those records do not establish about the maintainer's own
pair, which he reported on 2026-12-31 now runs ULTRA 1.7.0. Every known
fact cites its source. Nothing on the right side is filled in by guessing.

## Known about ULTRA 1.7.0

Identity and package. ULTRA 1.7.0 is upstream Studio v1.11.0's recommended
Pro 3 V7 TB build, for S865 only at that release. The shipped package is
revision 5: whole-file SHA-256
`a850748433a7964193827d4a6d7c744f2268cc19f2bb91d478219970c91ad252`,
1,615,360 bytes. Its header tag (TLV 0x0013) reads
`V310.1.865.10.ULTRA.v1.7.0` and its target-chip TLV reads
`AB1571AM_Earbuds`. Identity was taken from the package itself, with the
header SHA-256 and every per-segment SHA-256 verified after decryption.
Source: docs/ultra-delta-catalogue.md section 14. A copy of that exact
package sits in the firmware corpus as
`V310.1.865.10_ultra_v170_fota.bin`; its SHA-256 was recomputed on
2026-12-31 and matches the catalogue value byte for byte, so a verified
restore package for this build exists in hand.

Base and segments. The build sits on stock V310.1.865.10, the same base
as our v7 candidate. DSP0 is byte-identical to stock. The mover table is
identical to v1.5.0 and stock. Source: catalogue sections 14 and 14.1.

What changed against stock. The CM4 delta against stock is the v1.5.0
delta plus a new hook layer: the Apple-mode gate unlock (a constant-true
stub over the NVKEY 0xFC04 gate getter), the popup default-ON fallbacks
when NVKEY 0xFB03 is absent, the directional volume-swipe re-route with
its added Slide_Up prompt, the default name "AirPods Pro" in the CM4
rodata, and the MagicPairing module. Those sites are byte-identical to
v1.5.0's. On top of that, 1.7.0 recompiles part of the MagicPairing cave
and adds six new hooks. Source: catalogue sections 3, 4, 14.1 and 14.2.

The new hooks. The characterised one is a link-key record counter and
checksum: records in the stock GAP link-key table gain a use counter and
a rolling checksum byte, the hooked record-read increments the counter
after a successful read, and the hooked getter only returns a record's
value when its checksum matches. The other new hooks are an AACP-area
capability predicate, a replacement first callee in the settings and
identity init function, two extra link-key table entries, and one
dispatcher case whose stock NVKEY-record routine is replaced by a
constant-true stub. Which failure the link-key mechanism fixes is not
stated in the release text. Source: catalogue sections 14.2 and 14.4.

Settings defaults. Against stock, exactly 4 of the 320 NVDM records
change: the three name records (3901, F202, F203) carry "AirPods Pro"
instead of "cc ultimate", and FC06 carries the build's version tag.
Against v1.5.0, the only NVDM change is the FC06 version digit. No other
default changed in 1.7.0. Source: catalogue sections 5 and 14.1.

Chimes. Revision 5's ROFS is a new encode set against v1.5.0: 23 of the
35 contents differ, described in the release text as quieter chimes. The
last step, revision 4 to revision 5, changed exactly three contents:
Connect, Disconnect and Transparency gained natural-decay tails. The
revision 4 step changed only the four Slide prompt contents. No playback
code changed in either step; CM4, NVDM and DSP0 are byte-identical
across revisions 1, 4 and 5. Source: catalogue section 14.5.

What 1.7.0 does not have. The iOS case-sounds surface that upstream's
v1.6.0 added is absent again: both of its hook sites hold stock bytes in
1.7.0, matching the release text's stated limit of "no Case Sounds".
Source: catalogue section 14.6. The v1.6.0 MagicPairing session rewrite
is also gone: the cave span carrying the session dispatcher is
byte-identical to v1.5.0's, so 1.7.0 runs the v1.5.0 wire protocol.
Source: catalogue section 14.3(a).

Two release claims the binary does not settle. Mac-start pairing is
claimed in the release text, but its mechanism could not be identified
from the binary: the v1.6.0 accumulation code is not present, and the
handlers sit inside the recompiled cave span, whose behaviour a byte
diff cannot read. A working Forget This Device is also claimed; whether
a full delete regenerates the IRK and encryption key and rotates the
BLE identity is likewise not proven from the binary. Both are recorded
as leads for the MagicPairing track, with a Unicorn harness run against
the 1.7.0 cave named as the settling observation. Source: catalogue
sections 14.3(b) and 14.3(c).

How v7 stands against it. v7 is built from stock .10 plus our source
only; ULTRA 1.7.0 is a behavioural reference, never a build input
(catalogue section 14.7). The JV4 package audit (RESULTS-PACKAGE-JV4.md)
shows the overlap concretely: v7's NVDM payload-changed records are
exactly the same four records, with FC06 reading
`V310.1.865.10.CUSTOM.v7`; of v7's 34 ROFS files, 26 are byte-equal to
ULTRA 1.7.0's adopted set, 7 are stock, and 1 (Slide_Up) is our own
synthesis; DSP0 is identical on both. The six new 1.7.0 hooks have no
record of being in v7.

## Not known about the maintainer's unit

Whether his installed build byte-matches the catalogued package. The
maintainer reported the pair runs ULTRA 1.7.0. No read-back from his
pair has been taken since that report: no FC06 or header tag read, no
hash, nothing that separates revision 5 from revision 1 or 4, or from
the earlier internal test build the catalogue notes carries the same
version string with a different CM4 (section 14). The trial protocol
closes part of this gap before flashing: its baseline step records the
version string FlyEQ shows and stops if it is not
V310.1.865.10.ULTRA.v1.7.0. The revision itself stays indistinguishable
by version string alone, since CM4 and NVDM are byte-identical across
revisions and only ROFS contents differ.

How it got onto the pair. The install route is not recorded: which
flasher or app build wrote it, when, and from which package file. That
matters for one standing warning: a vendor app update removes the popup
and the serial menu, so the route decides which of those behaviours the
pair should still have. Nothing in the programme's records says which
route was used.

His settings state on top of the build. The catalogue describes the
package's shipped defaults. It says nothing about this pair's current
name, EQ slots, toggle values, pairing records or link-key state after
his own use. Those values exist only on the buds until the trial
protocol's baseline step writes them down.

Whether the pair shows the behaviours the catalogue could not settle.
No capture or observation from his pair covers Mac-start pairing,
Forget This Device, or the single-bud drop scenario on ULTRA 1.7.0. The
only single-bud capture on record was taken on stock .8 on 2026-12-29.
The link-key counter and checksum mechanism has also never been
observed running on any hardware in this programme; it is known from
the binary only.

Whether the chimes on his pair are the revision 5 set. Revisions differ
only in ROFS, and nobody has listened to or hashed his pair's prompt
set. If his install predates revision 5, the Connect, Disconnect and
Transparency tails the dossier credits to 1.7.0 may not be what his
buds play today.
