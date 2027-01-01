import json
adj = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w3/adjudication.json'))
print(type(adj), list(adj)[:4] if isinstance(adj, dict) else len(adj))
s = json.dumps(adj, indent=1)
print(s[:1800])
