#!/usr/bin/env python3
import json,resource,subprocess,sys,time
name=sys.argv[1]; out=sys.argv[2]; cmd=sys.argv[3:]
ru0=resource.getrusage(resource.RUSAGE_CHILDREN); t0=time.time()
p=subprocess.run(cmd,capture_output=True,text=True)
wall=time.time()-t0; ru1=resource.getrusage(resource.RUSAGE_CHILDREN)
row={"name":name,"cmd":cmd,"wall_s":round(wall,3),"child_user_s":round(ru1.ru_utime-ru0.ru_utime,3),"child_sys_s":round(ru1.ru_stime-ru0.ru_stime,3),"rc":p.returncode,"stdout_tail":p.stdout.strip().splitlines()[-3:],"stderr_tail":p.stderr.strip().splitlines()[-5:]}
json.dump(row,open(out,'w'),indent=1); print(json.dumps(row,indent=1))
