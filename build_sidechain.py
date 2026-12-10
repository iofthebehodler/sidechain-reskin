#!/usr/bin/env python3
import argparse, importlib.util, json, os, shutil, sys, tempfile
from pathlib import Path
root=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location("original_build",root/"build.py")
b=importlib.util.module_from_spec(spec);spec.loader.exec_module(b)
p=argparse.ArgumentParser();p.add_argument("--open-field",default="../../open-field");p.add_argument("--open-xy");a=p.parse_args()
sdk=Path(a.open_field).expanduser().resolve(); out=sdk/"out";out.mkdir(exist_ok=True)
logpath=out/"sidechain-build.log"
try:
 with tempfile.TemporaryDirectory(prefix="sidechain-build-") as tmp:
  work=Path(tmp);(work/"build").mkdir()
  named=json.loads((root/"open-field.json").read_text())
  b.taken_from_open_field(str(sdk),named,str(work))
  b.put_toolchain(a.open_xy or str(sdk/"open-xy"),str(work))
  shutil.copytree(root/"sidechain",work/"sidechain")
  with logpath.open("w") as log:
   (work/"sidechain/build_r4c_sidechain_pictures.s").unlink()
   b.run(str(work),["tools/pack_build.py","pictures","--recipe","sidechain/recipe.json","--out","sidechain/build_r4c_sidechain_pictures.s"],log)
   b.run(str(work),["tools/table_build.py","--profile","sidechain/profile.json","--check"],log)
   b.run(str(work),["tools/pack_build.py","build3","--recipe","sidechain/recipe.json","--profile","sidechain/profile.json","--out-dir","built"],log)
  data=(work/"built/sidechain.pack").read_bytes()
  version=b.version_reader(str(work))(data)
  if version!=22:raise b.Problem(f"Expected v22, got {version}")
  dest=out/"sidechain.pack"; temp=out/".sidechain.pack.tmp";temp.write_bytes(data);os.replace(temp,dest)
  print(f"Verified Sidechain v{version}: {dest}")
except (b.Problem,OSError,ValueError,KeyError) as e:
 print(f"Build failed: {e}",file=sys.stderr)
 if logpath.exists():print("\n".join(logpath.read_text(errors="replace").splitlines()[-20:]),file=sys.stderr)
 sys.exit(2)
