// MW-SPIKE3: dump every function (entry, body size, name) to a file
// so the inherited project's function set can be diffed against the
// census TSVs (Polypyus verification: entries/bodies must be census).
// Args: <out path>
//@category MW3
import java.io.*;
import java.nio.file.*;
import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;

public class DumpFunctions extends GhidraScript {

	@Override
	protected void run() throws Exception {
		String[] args = getScriptArgs();
		List<String> rows = new ArrayList<>();
		for (Function f : currentProgram.getFunctionManager()
				.getFunctions(true)) {
			rows.add(String.format("%08x\t%d\t%s",
				f.getEntryPoint().getOffset(),
				f.getBody().getNumAddresses(), f.getName()));
		}
		Collections.sort(rows);
		Files.write(Paths.get(args[0]), rows);
		println("MW3DUMP " + currentProgram.getName() + " funcs=" +
			rows.size());
	}
}
