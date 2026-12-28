#!/usr/bin/env python3
"""IJ8 style metrics: IJ7's symbol-aware span finder + IJ's metric
definitions, over the IJ8 keeps (before/ snapshots vs staged tree)."""
import json, re, sys, importlib.util
spec = importlib.util.spec_from_file_location('ijm', 'decomp/cwork/ij/ij_metrics.py')
ijm = importlib.util.module_from_spec(spec); spec.loader.exec_module(ijm)

def span_of_sym(text, sym):
    m = re.search(r"\b" + re.escape(sym) + r"\s*\(", text)
    if not m: return None
    start = text.rfind("\n", 0, m.start()) + 1
    i = text.index("{", m.end()); depth = 0; j = i
    while j < len(text):
        if text[j] == "{": depth += 1
        elif text[j] == "}":
            depth -= 1
            if depth == 0: return text[start:j + 1]
        j += 1
    return None

def metrics_sym(text, sym):
    span = span_of_sym(text, sym)
    assert span is not None, sym
    locals_ = set()
    for t in ijm.IDENT_RE.findall(span):
        if t in ijm.KEYWORDS or t in ijm.TYPES or t == sym: continue
        if t.startswith(("ext_", "sh_", "DAT_")) or t.isupper(): continue
        locals_.add(t)
    temp = [t for t in locals_ if ijm.TEMP_RE.match(t)]
    return {"lines": span.count("\n") + 1,
            "gotos": len(re.findall(r"\bgoto\b", span)),
            "casts": len(ijm.CAST_RE.findall(span)),
            "n_locals": len(locals_), "n_temp": len(temp)}

if __name__ == "__main__":
    att = {r['address']: r for r in json.load(open('decomp/cwork/ij8/attempt.json'))}
    keeps = json.load(open('decomp/cwork/ij8/keeps.json'))
    def agg(pairs):
        tot = {'files': 0, 'lines': 0, 'gotos': 0, 'casts': 0, 'n_locals': 0, 'n_temp': 0}
        for path, a in pairs:
            sym = att[a]['symbol'] or f"fn_{a[2:]}"
            m = metrics_sym(open(path, errors='replace').read(), sym)
            tot['files'] += 1
            for k in ('lines', 'gotos', 'casts', 'n_locals', 'n_temp'): tot[k] += m[k]
        return tot
    before = agg([(f'decomp/cwork/ij8/before/{k["address"]}.c', k['address']) for k in keeps])
    after = agg([('decomp/' + att[k['address']]['src'], k['address']) for k in keeps])
    print('before:', before); print('after:', after)
    json.dump({'before': before, 'after': after}, open('decomp/cwork/ij8/style-metrics.json', 'w'), indent=1)
