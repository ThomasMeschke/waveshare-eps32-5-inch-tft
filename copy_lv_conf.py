Import("env")
import shutil
import os

src = os.path.join(env["PROJECT_DIR"], "lv_conf.h")
dst = os.path.join(env["PROJECT_LIBDEPS_DIR"], env["PIOENV"], "lv_conf.h")

if os.path.exists(src):
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    shutil.copy(src, dst)
    print("lv_conf.h kopiert")