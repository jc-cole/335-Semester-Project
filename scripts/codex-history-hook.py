#!/usr/bin/env python3
"""Archive Codex hook events and raw transcripts; never modify the transcript."""
import datetime
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import uuid


def main():
    event = json.load(sys.stdin)
    cwd = event.get("cwd") or os.getcwd()
    root = Path(subprocess.check_output(
        ["git", "rev-parse", "--show-toplevel"], cwd=cwd, text=True
    ).strip())
    session = re.sub(r"[^a-zA-Z0-9_.-]", "_", str(event.get("session_id") or "unknown"))
    if session in (".", ".."):  # Never allow a session ID to escape the archive.
        session = "unknown"
    folder = root / "docs" / "ai-history" / "sessions" / session
    folder.mkdir(parents=True, exist_ok=True)
    stamp = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S.%fZ")
    record = {"captured_at_utc": stamp, "event": event}
    record_path = folder / f"{stamp}-{uuid.uuid4().hex}.json"
    record_path.write_text(json.dumps(record, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")

    transcript = event.get("transcript_path")
    if transcript:
        # Replace atomically so interruption cannot leave a truncated archive.
        fd, name = tempfile.mkstemp(prefix=".transcript-", dir=folder)
        try:
            with os.fdopen(fd, "wb") as dest, open(transcript, "rb") as source:
                shutil.copyfileobj(source, dest)
            os.replace(name, folder / "transcript.raw")
        finally:
            if os.path.exists(name):
                os.unlink(name)
    elif event.get("hook_event_name") in ("Stop", "SessionEnd", "Interrupt"):
        raise RuntimeError("No transcript path was supplied; archive may be incomplete")
    print("{}")


if __name__ == "__main__":
    try:
        main()
    except Exception as exc:
        print(f"Codex history capture failed: {exc}", file=sys.stderr)
        sys.exit(1)
