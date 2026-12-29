// MW-SPIKE3: create functions at census addresses with census-exact
// bodies (Polypyus rule: census boundaries are ground truth; Ghidra
// function-start analysis is not used). Auto-analysis must be OFF
// (analyzeHeadless -noanalysis); this script disassembles each body
// itself, restricted to the census body set.
// Args: <tsv path>  rows: addr_hex \t size \t name_or_empty
//@category MW3
import java.io.*;
import java.math.BigInteger;
import java.nio.file.*;
import java.util.*;

import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class CreateCensusFunctions extends GhidraScript {

	@Override
	protected void run() throws Exception {
		String[] args = getScriptArgs();
		List<String> lines = Files.readAllLines(Paths.get(args[0]));
		// Thumb-2 throughout: force TMode=1 over all memory blocks.
		Register tmode = currentProgram.getProgramContext().getRegister("TMode");
		if (tmode != null) {
			for (ghidra.program.model.mem.MemoryBlock b :
					currentProgram.getMemory().getBlocks()) {
				if (b.isInitialized()) {
					currentProgram.getProgramContext().setValue(tmode,
						b.getStart(), b.getEnd(), BigInteger.ONE);
				}
			}
		}
		FunctionManager fm = currentProgram.getFunctionManager();
		int created = 0, named = 0, failed = 0;
		List<String> failures = new ArrayList<>();
		for (String line : lines) {
			if (line.isBlank()) continue;
			String[] p = line.split("\t", -1);
			Address entry = toAddr(Long.parseLong(p[0], 16));
			long size = Long.parseLong(p[1]);
			String name = p.length > 2 ? p[2].trim() : "";
			AddressSet body = new AddressSet(entry,
				entry.add(size - 1));
			try {
				Function f = fm.getFunctionAt(entry);
				if (f == null) {
					try {
						f = fm.createFunction(name.isEmpty() ? null : name,
							entry, body, SourceType.USER_DEFINED);
					} catch (Exception nameErr) {
						// duplicate name etc: keep the function, unnamed
						f = fm.createFunction(null, entry, body,
							SourceType.USER_DEFINED);
						name = "";
						println("MW3NAMEFAIL " + p[0] + ": " +
							nameErr.getMessage());
					}
					created++;
				}
				if (!name.isEmpty() && !name.equals(f.getName())) {
					try {
						f.setName(name, SourceType.USER_DEFINED);
					} catch (Exception nameErr) {
						println("MW3NAMEFAIL " + p[0] + ": " +
							nameErr.getMessage());
						name = "";
					}
				}
				if (!name.isEmpty()) named++;
				new DisassembleCommand(body,
					new AddressSet(entry, entry), true)
					.applyTo(currentProgram, monitor);
			} catch (Exception e) {
				failed++;
				if (failures.size() < 50) {
					failures.add(p[0] + ": " + e.getMessage());
				}
			}
		}
		println("MW3STATS created=" + created + " named=" + named +
			" failed=" + failed + " total=" + lines.size());
		for (String s : failures) println("MW3FAIL " + s);
	}
}
