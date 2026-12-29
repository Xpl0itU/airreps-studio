// MW-SPIKE3 cleanup: remove every function whose entry point is NOT
// listed in the given census TSV. CreateCensusFunctions' disassembly
// flow-follow created Ghidra FUN_* functions at call targets inside
// the S865 segment (4,067 in cm4_s865.bin); the pre-registered DB
// composition is named census functions only, so the auto-created
// functions are removed before BSim signature generation.
// Args: <tsv path>  rows: addr_hex \t size \t name_or_empty
//@category MW3
import java.nio.file.*;
import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;

public class RemoveAutoFunctions extends GhidraScript {

	@Override
	protected void run() throws Exception {
		String[] args = getScriptArgs();
		Set<Long> keep = new HashSet<>();
		for (String line : Files.readAllLines(Paths.get(args[0]))) {
			if (line.isBlank()) continue;
			keep.add(Long.parseLong(line.split("\t")[0], 16));
		}
		FunctionManager fm = currentProgram.getFunctionManager();
		List<Function> drop = new ArrayList<>();
		for (Function f : fm.getFunctions(true)) {
			if (!keep.contains(f.getEntryPoint().getOffset())) {
				drop.add(f);
			}
		}
		for (Function f : drop) {
			fm.removeFunction(f.getEntryPoint());
		}
		println("MW3CLEAN " + currentProgram.getName() + " removed=" +
			drop.size() + " remaining=" + fm.getFunctionCount());
	}
}
