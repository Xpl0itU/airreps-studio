import json
bj = json.load(open('/home/hatch/workspace/airreps/pl-scratch/w3/blocks.json'))
print(json.dumps(bj['pro3'], indent=1)[:2500])
