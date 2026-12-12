import json, subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parent
FAULTS=("none","mmio","memory","uart","i2c","flash","efuse","dma")
def diagnose(fault="none"):
    if fault not in FAULTS: raise ValueError("Unknown fault")
    p=subprocess.run([str(ROOT/"bringup"),fault],capture_output=True,text=True,timeout=5)
    if p.returncode not in (0,1): raise RuntimeError(p.stderr or "Diagnostic failed")
    result=json.loads(p.stdout)
    if result["passed"] != (p.returncode==0): raise RuntimeError("Exit status mismatch")
    return result
if __name__=="__main__":
    import argparse
    p=argparse.ArgumentParser();p.add_argument("--fault",choices=FAULTS,default="none")
    r=diagnose(p.parse_args().fault);print(json.dumps(r,indent=2));raise SystemExit(not r["passed"])
