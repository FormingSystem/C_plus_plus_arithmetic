"""运行接口目录内自带的 C++20 实验。不把某个实现的容量阈值当作通用答案。"""
import argparse
import os
import shutil
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def run(source, compiler, cache):
    msvc = Path(compiler).stem.lower() == "cl"
    with tempfile.TemporaryDirectory(dir=cache, prefix="stl-") as temp:
        exe = Path(temp) / ("check.exe" if os.name == "nt" else "check")
        flags = (["/std:c++20", "/EHsc", "/utf-8", "/O2", "/nologo", "/Fe:" + str(exe)]
                 if msvc else ["-std=c++20", "-O2", "-Wall", "-Wextra", "-o", str(exe)])
        env = dict(os.environ, TEMP=temp, TMP=temp, TMPDIR=temp)
        log = []
        for cmd, timeout in (([compiler, *flags, str(source)], 90), ([str(exe)], 10)):
            try:
                result = subprocess.run(cmd, cwd=temp, env=env, stdin=subprocess.DEVNULL,
                                        stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                        timeout=timeout)
            except (OSError, subprocess.TimeoutExpired) as err:
                return False, str(err)
            output = result.stdout.decode("utf-8", errors="replace").replace("\r\n", "\n").strip()
            if result.returncode:
                return False, f"退出码 {result.returncode}\n{output}"
            if not msvc or cmd[0] == str(exe):
                log.append(output)
        return bool(output), "\n".join(log).strip()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("course", nargs="?", default="ALL", help="ALL 或接口目录名，如 P01_string、deque")
    parser.add_argument("--compiler", default="g++", help="C++20 编译器，可在 VS 开发者终端中指定 cl")
    args = parser.parse_args()
    compiler = shutil.which(args.compiler)
    if not compiler:
        parser.error("找不到编译器，请先配置相应的工具链终端")
    files = sorted(p for unit in ROOT.glob("P[0-9][0-9]_*") for p in unit.rglob("接口实验.cpp")
                   if args.course == "ALL" or p.parent.name == args.course)
    if not files or (args.course == "ALL" and len(files) != 23):
        parser.error("请核对接口目录名和 23 个接口实验文件")
    cache = ROOT / ".cache"
    cache.mkdir(exist_ok=True)
    with ThreadPoolExecutor(max_workers=4) as pool:
        results = list(pool.map(lambda p: run(p, compiler, cache), files))
    for file, (ok, output) in zip(files, results):
        print(f"\n[{file.parent.relative_to(ROOT)}] {'通过' if ok else '失败'}")
        print(output)
    count = sum(ok for ok, _ in results)
    print(f"\n接口实验通过 {count}/{len(files)}")
    return int(count != len(files))


if __name__ == "__main__":
    raise SystemExit(main())
