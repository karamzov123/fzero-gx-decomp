#!/usr/bin/env python3

###
# Downloads various tools from GitHub releases.
#
# Usage:
#   python3 tools/download_tool.py wibo build/tools/wibo --tag 1.0.0
#
# If changes are made, please submit a PR to
# https://github.com/encounter/dtk-template
###

import argparse
import hashlib
import io
import os
import platform
import shutil
import stat
import time
import urllib.request
import zipfile
from typing import Callable, Dict
from pathlib import Path


def binutils_url(tag):
    uname = platform.uname()
    system = uname.system.lower()
    arch = uname.machine.lower()
    if system == "darwin":
        system = "macos"
        arch = "universal"
    elif arch == "amd64":
        arch = "x86_64"

    repo = "https://github.com/encounter/gc-wii-binutils"
    return f"{repo}/releases/download/{tag}/{system}-{arch}.zip"


def compilers_url(tag: str) -> str:
    return f"https://files.decomp.dev/compilers_{tag}.zip"


def dtk_url(tag: str) -> str:
    uname = platform.uname()
    suffix = ""
    system = uname.system.lower()
    if system == "darwin":
        system = "macos"
    elif system == "windows":
        suffix = ".exe"
    arch = uname.machine.lower()
    if arch == "amd64":
        arch = "x86_64"

    repo = "https://github.com/encounter/decomp-toolkit"
    return f"{repo}/releases/download/{tag}/dtk-{system}-{arch}{suffix}"


def objdiff_cli_url(tag: str) -> str:
    uname = platform.uname()
    suffix = ""
    system = uname.system.lower()
    if system == "darwin":
        system = "macos"
    elif system == "windows":
        suffix = ".exe"
    arch = uname.machine.lower()
    if arch == "amd64":
        arch = "x86_64"

    repo = "https://github.com/encounter/objdiff"
    return f"{repo}/releases/download/{tag}/objdiff-cli-{system}-{arch}{suffix}"


def sjiswrap_url(tag: str) -> str:
    repo = "https://github.com/encounter/sjiswrap"
    return f"{repo}/releases/download/{tag}/sjiswrap-windows-x86.exe"


def wibo_url(tag: str) -> str:
    uname = platform.uname()
    arch = uname.machine.lower()
    system = uname.system.lower()
    if system == "darwin":
        arch = "macos"

    repo = "https://github.com/decompals/wibo"
    return f"{repo}/releases/download/{tag}/wibo-{arch}"


# GC/2.0p2 is not in the compilers package. It is a CodeWarrior 2.0 variant that models the side effects of the patched 2.0
# bfbb was built with, compiled from the CC0 recovered MWCC source by doldecomp/mweppc and published as a release asset
# (the Windows zip runs under wibo like the other GC compilers). Only this asset is accepted, by sha256.
# src/dol/lg/lg.c is built with it.
MWEPPC_SHA256 = "2dddf8e5a9475c20d23068a69263143ebd8e6f78623dfffd1e404575924a8af3"


def mweppc_url(tag: str) -> str:
    return f"https://github.com/doldecomp/mweppc/releases/download/{tag}/mweppc-release.zip"


TOOLS: Dict[str, Callable[[str], str]] = {
    "mweppc-2.0p2": mweppc_url,
    "binutils": binutils_url,
    "compilers": compilers_url,
    "dtk": dtk_url,
    "objdiff-cli": objdiff_cli_url,
    "sjiswrap": sjiswrap_url,
    "wibo": wibo_url,
}


def install_mweppc(response, output) -> None:
    data = response.read()
    if hashlib.sha256(data).hexdigest() != MWEPPC_SHA256:
        raise SystemExit("mweppc release sha256 mismatch: refusing to install GC/2.0p2")
    with zipfile.ZipFile(io.BytesIO(data)) as f:
        for info in f.infolist():
            if info.filename.startswith("2.0p2/") and not info.is_dir():
                target = output / info.filename[len("2.0p2/"):]
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_bytes(f.read(info))
                os.chmod(target, 0o755)
    output.touch(mode=0o755)


def download(url, response, output) -> None:
    if "/doldecomp/mweppc/" in url:
        install_mweppc(response, output)
    elif url.endswith(".zip"):
        data = io.BytesIO(response.read())
        with zipfile.ZipFile(data) as f:
            f.extractall(output)
        # Make all files executable
        for root, _, files in os.walk(output):
            for name in files:
                os.chmod(os.path.join(root, name), 0o755)
        output.touch(mode=0o755)  # Update dir modtime
    else:
        tmp = output.with_name(f".{output.name}.tmp.{os.getpid()}")
        with open(tmp, "wb") as f:
            shutil.copyfileobj(response, f)
        st = os.stat(tmp)
        os.chmod(tmp, st.st_mode | stat.S_IEXEC | 0o755)
        os.replace(tmp, output)


def fetch_url(req, context=None, max_retries=5):
    for attempt in range(max_retries):
        try:
            kwargs = {}
            if context is not None:
                kwargs["context"] = context
            return urllib.request.urlopen(req, **kwargs)
        except urllib.error.HTTPError as e:
            if e.code in (429, 500, 502, 503, 504) and attempt < max_retries - 1:
                wait_time = 2 ** attempt
                print(f"HTTP {e.code} received from {req.full_url}, retrying in {wait_time}s (attempt {attempt + 1}/{max_retries})...")
                time.sleep(wait_time)
                continue
            raise
        except (urllib.error.URLError, TimeoutError) as e:
            if attempt < max_retries - 1 and str(e).find("CERTIFICATE_VERIFY_FAILED") == -1:
                wait_time = 2 ** attempt
                print(f"Network error ({e}) downloading {req.full_url}, retrying in {wait_time}s (attempt {attempt + 1}/{max_retries})...")
                time.sleep(wait_time)
                continue
            raise


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("tool", help="Tool name")
    parser.add_argument("output", type=Path, help="output file path")
    parser.add_argument("--tag", help="GitHub tag", required=True)
    args = parser.parse_args()

    url = TOOLS[args.tool](args.tag)
    output = Path(args.output)

    print(f"Downloading {url} to {output}")
    req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
    try:
        with fetch_url(req) as response:
            download(url, response, output)
    except urllib.error.URLError as e:
        if str(e).find("CERTIFICATE_VERIFY_FAILED") == -1:
            raise e
        try:
            import certifi
            import ssl
        except ImportError:
            print(
                '"certifi" module not found. Please install it using "python -m pip install certifi".'
            )
            return

        with fetch_url(
            req, context=ssl.create_default_context(cafile=certifi.where())
        ) as response:
            download(url, response, output)


if __name__ == "__main__":
    main()
