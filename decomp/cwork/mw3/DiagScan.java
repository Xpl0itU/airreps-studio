// MW-SPIKE3 diagnostic: does GenSignatures.scanFunction actually
// produce a feature vector for a queried function? Prints, via
// reflection, DescriptionManager state after scanning each arg
// address. Args: <addr hex> [<addr hex> ...]
//@category MW3
import java.lang.reflect.*;
import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.features.bsim.query.GenSignatures;
import ghidra.features.bsim.query.description.DescriptionManager;
import ghidra.program.model.listing.Function;

public class DiagScan extends GhidraScript {

	private void dumpManager(String label, DescriptionManager m)
			throws Exception {
		for (Method meth : m.getClass().getMethods()) {
			if (meth.getParameterCount() != 0) continue;
			Class<?> rt = meth.getReturnType();
			if (Collection.class.isAssignableFrom(rt) ||
					Map.class.isAssignableFrom(rt)) {
				Object v = meth.invoke(m);
				int n = (v instanceof Collection) ?
					((Collection<?>) v).size() :
					((Map<?, ?>) v).size();
				println("MW3DIAG " + label + " " + meth.getName() +
					" size=" + n);
				if (v instanceof Collection) {
					for (Object o : (Collection<?>) v) {
						println("MW3DIAG   item=" + o);
						if (o != null) {
							for (Method fm : o.getClass()
									.getMethods()) {
								if (fm.getParameterCount() == 0 &&
										fm.getName().toLowerCase()
											.contains("vector")) {
									Object fv = fm.invoke(o);
									println("MW3DIAG   " +
										fm.getName() + "=" + fv);
								}
							}
						}
					}
				}
			}
		}
	}

	@Override
	protected void run() throws Exception {
		GenSignatures gensig = new GenSignatures(false);
		try {
			gensig.openProgram(currentProgram, null, null, null, null,
				null);
			DescriptionManager manager = gensig.getDescriptionManager();
			for (String s : getScriptArgs()) {
				long addr = Long.parseLong(s.replace("0x", ""), 16);
				Function func = getFunctionAt(toAddr(addr));
				manager.clear();
				try {
					gensig.scanFunction(func);
					println("MW3DIAG scanned " + s + " ok");
				} catch (Exception e) {
					println("MW3DIAG scanned " + s + " EXC " + e);
				}
				dumpManager(s, manager);
			}
		} finally {
			gensig.dispose();
		}
	}
}
