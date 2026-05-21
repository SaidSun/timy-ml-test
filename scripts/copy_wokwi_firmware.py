from pathlib import Path
from shutil import copyfile

Import("env")

def after_build(source, target, env):
    build_dir = Path(env.subst("$BUILD_DIR"))
    out_dir = Path("wokwi/build")
    out_dir.mkdir(parents=True, exist_ok=True)

    for name in ["firmware.bin", "firmware.elf"]:
        src = build_dir / name
        if src.exists():
            dst = out_dir / name
            copyfile(src, dst)
            print(f"Copied {src} -> {dst}")

env.AddPostAction("$BUILD_DIR/firmware.bin", after_build)
