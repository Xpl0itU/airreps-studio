// MW-SPIKE3: query every sample function of the current program
// against an H2 BSim file DB; write JSONL of all matches.
// Args: <bsim db file path> <sample addrs file (hex, one per line)>
//       <out jsonl path>
//@category MW3
import java.io.*;
import java.net.URL;
import java.nio.file.*;
import java.util.*;

import ghidra.app.script.GhidraScript;
import ghidra.features.bsim.query.*;
import ghidra.features.bsim.query.description.*;
import ghidra.features.bsim.query.protocol.*;
import ghidra.program.model.listing.Function;

public class QueryBSim extends GhidraScript {

	private static String esc(String s) {
		return s.replace("\\", "\\\\").replace("\"", "\\\"");
	}

	@Override
	protected void run() throws Exception {
		String[] args = getScriptArgs();
		List<String> sampleLines = Files.readAllLines(Paths.get(args[1]));
		URL url = BSimClientFactory.deriveBSimURL("file:" + args[0]);
		try (FunctionDatabase database = BSimClientFactory.buildClient(url, false);
				PrintWriter out = new PrintWriter(new FileWriter(args[2]))) {
			if (!database.initialize()) {
				println("MW3QERR " + database.getLastError().message);
				return;
			}
			GenSignatures gensig = new GenSignatures(false);
			try {
				gensig.setVectorFactory(database.getLSHVectorFactory());
				gensig.openProgram(currentProgram, null, null, null, null, null);
				DescriptionManager manager = gensig.getDescriptionManager();
				for (String s : sampleLines) {
					s = s.trim();
					if (s.isEmpty()) continue;
					long addr = Long.parseLong(s.replace("0x", ""), 16);
					Function func = getFunctionAt(toAddr(addr));
					StringBuilder sb = new StringBuilder();
					sb.append("{\"sample\":\"").append(s).append("\"");
					if (func == null) {
						sb.append(",\"error\":\"no function\"}");
						out.println(sb.toString());
						continue;
					}
					manager.clear();
					gensig.scanFunction(func);
					QueryNearest query = new QueryNearest();
					query.manage = manager;
					query.max = 10;
					query.thresh = 0.0;
					query.signifthresh = 0.0;
					ResponseNearest response = query.execute(database);
					sb.append(",\"matches\":[");
					boolean first = true;
					if (response != null) {
						for (SimilarityResult sim : response.result) {
							for (Iterator<SimilarityNote> it = sim.iterator();
									it.hasNext();) {
								SimilarityNote note = it.next();
								FunctionDescription fd =
									note.getFunctionDescription();
								if (!first) sb.append(",");
								first = false;
								sb.append("{\"exe\":\"")
									.append(esc(fd.getExecutableRecord()
										.getNameExec()))
									.append("\",\"name\":\"")
									.append(esc(fd.getFunctionName()))
									.append("\",\"addr\":\"")
									.append(String.format("%08x",
										fd.getAddress()))
									.append("\",\"sim\":")
									.append(note.getSimilarity())
									.append(",\"signif\":")
									.append(note.getSignificance())
									.append("}");
							}
						}
					}
					sb.append("]}");
					out.println(sb.toString());
					out.flush();
				}
			} finally {
				gensig.dispose();
			}
		}
		println("MW3QDONE");
	}
}
