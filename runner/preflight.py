"""Bootstrap-owned compile probe, including for older frozen job snapshots."""
from pathlib import Path
import argparse
import os
import runpy
import sys

parser=argparse.ArgumentParser()
for name in ('root','inputs','cache'):
    parser.add_argument('--'+name,type=Path,required=True)
parser.add_argument('--unit',required=True)
args=parser.parse_args()
os.chdir(args.root)
# Use the delivered project's compiler configuration and relinker, while keeping
# the bootstrap probe available when its frozen snapshot predates this helper.
sys.path.insert(0,str(args.root))
protocol=runpy.run_path('/opt/factory/harness/runner_protocol.py')
protocol['provision'](args.root,args.inputs,args.cache)
protocol['compiler_probe'](args.root,args.unit)
print('Pinned compiler produced a valid object; matching may start.',flush=True)
