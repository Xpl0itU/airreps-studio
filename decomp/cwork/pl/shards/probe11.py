import json
dj = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w3/deletions.json'))
print(type(dj), list(dj)[:4] if isinstance(dj, dict) else len(dj))
print(json.dumps(dj, indent=1)[:1200])
