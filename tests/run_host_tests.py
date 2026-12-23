"""Requires a host C compiler. Does not emulate LVGL rendering or ESP-IDF."""
import os,pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as work:
 exe=pathlib.Path(work)/"test_demo"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-Wno-unused-parameter","-I",str(root/"tests/stubs"),str(root/"tests/test_demo.c"),"-lm","-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)

# Extract the exact renderer function rather than maintaining a second copy.
# This isolates its precision/label behavior without pretending to render LVGL.
source=(root/"main/tach_ui/screens/ui_Screen1.c").read_text()
start=source.index("void ui_speedo_set_speed(")
end=source.index("\nvoid ui_speedo_set_pressure",start)
with tempfile.TemporaryDirectory() as work:
 work=pathlib.Path(work)
 (work/"speed_setter_under_test.h").write_text(source[start:end])
 exe=work/"test_speed_setter"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-I",str(work),str(root/"tests/test_speed_setter.c"),"-lm","-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)

with tempfile.TemporaryDirectory() as work:
 work=pathlib.Path(work)
 cc=os.environ.get("CC","cc")
 flags=[cc,"-std=c11","-Wall","-Wextra","-Werror","-I",str(root/"main")]
 sources=[str(root/"main/speedo_input.c"),str(root/"main/speedo_preview.c")]
 for name in ("test_input","test_preview_startup"):
  exe=work/name
  subprocess.run(flags+["-I",str(root/"tests/stubs"),str(root/f"tests/{name}.c")]+sources+["-lm","-o",str(exe)],check=True)
  subprocess.run([str(exe)],check=True)
 start=source.index("void ui_speedo_set_preview_state(")
 end=source.index("\n/* Retained for existing legacy tach-task linkage",start)
 (work/"preview_visibility_under_test.h").write_text(source[start:end])
 exe=work/"test_preview_visibility"
 subprocess.run(flags+["-I",str(work),str(root/"tests/test_preview_visibility.c"),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)

with tempfile.TemporaryDirectory() as work:
 exe=pathlib.Path(work)/"test_dash_receiver"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-I",str(root/"tests/stubs"),"-I",str(root/"main"),str(root/"tests/test_dash_receiver.c"),str(root/"main/speedo_input.c"),str(root/"main/speedo_dash.c"),"-lm","-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)

with tempfile.TemporaryDirectory() as work:
 exe=pathlib.Path(work)/"test_can_startup"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-I",str(root/"tests/stubs"),"-I",str(root/"main"),str(root/"tests/test_can_startup.c"),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)

import argparse
parser=argparse.ArgumentParser()
parser.add_argument("--gateway",type=pathlib.Path)
parser.add_argument("--simulator",type=pathlib.Path)
args=parser.parse_args()
if args.gateway and args.simulator:
 gateway=args.gateway.resolve()/"main"
 simulator=args.simulator.resolve()/"main"
 with tempfile.TemporaryDirectory() as work:
  exe=pathlib.Path(work)/"test_dash_integration"
  subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-I",str(root/"main"),"-I",str(gateway),"-I",str(simulator),str(root/"tests/test_dash_integration.c"),str(root/"main/speedo_input.c"),str(root/"main/speedo_dash.c"),str(gateway/"telemetry.c"),str(gateway/"dash_source.c"),"-lm","-o",str(exe)],check=True)
  subprocess.run([str(exe)],check=True)

with tempfile.TemporaryDirectory() as work:
 exe=pathlib.Path(work)/"test_page_control"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-I",str(root/"tests/stubs"),"-I",str(root/"main"),str(root/"tests/test_page_control.c"),str(root/"main/speedo_input.c"),str(root/"main/speedo_dash.c"),"-lm","-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)

with tempfile.TemporaryDirectory() as work:
 exe=pathlib.Path(work)/"test_control_startup"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-DSPEEDO_CAN_CONTROL_BENCH=1","-I",str(root/"tests/stubs"),"-I",str(root/"main"),str(root/"tests/test_can_startup.c"),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
