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
