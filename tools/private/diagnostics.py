#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
import argparse
import json
import os
from pathlib import Path
import re
import stat

TARGET = re.compile(r"(Player|Studio)-[0-9]{8}T[0-9]{6}Z-[0-9]+\.log\Z")
STATUS = re.compile(rb"(?<!\w)TUXBLOX_(?:REAL_)?EXIT_CODE=(-?[0-9]{1,11})(?=[ \r\n]|$)")
TAIL_SIZE = 128 * 1024


def session_status(log_dir: Path) -> list[dict]:
    if not log_dir.is_dir():
        return []
    dir_fd = os.open(log_dir, os.O_DIRECTORY | os.O_NOFOLLOW)
    try:
        entries = [(path, TARGET.fullmatch(path)) for path in sorted(os.listdir(dir_fd), reverse=True)]
        sessions = []
        for path, match in [(path, match) for path, match in entries if match][:20]:
            try:
                fd = os.open(path, os.O_RDONLY | os.O_NOFOLLOW | os.O_NONBLOCK, dir_fd=dir_fd)
                with os.fdopen(fd, "rb") as log:
                    info = os.fstat(log.fileno())
                    if not stat.S_ISREG(info.st_mode) or info.st_uid != os.getuid():
                        continue
                    log.seek(max(0, info.st_size - TAIL_SIZE))
                    codes = STATUS.findall(log.read(TAIL_SIZE))
            except OSError:
                continue
            sessions.append({
                "application": match[1],
                "exit_code": int(codes[-1]) if codes else None,
            })
        return sessions
    finally:
        os.close(dir_fd)


def main() -> None:
    parser = argparse.ArgumentParser(description="Print local session status without including raw logs.")
    parser.add_argument("install_dir", type=Path)
    args = parser.parse_args()
    print(json.dumps({"sessions": session_status(args.install_dir / "logs")}, indent=2))


if __name__ == "__main__":
    main()
