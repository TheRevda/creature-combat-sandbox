"""Bundle Unreal's completed Windows staging output with provenance and a hash.

Run after BuildCookRun and the packaged smoke check. No third-party packages.
"""
import hashlib
import json
import re
from pathlib import Path
import subprocess
import zipfile

root = Path(__file__).resolve().parents[1]
version = re.search(r'^ProjectVersion=(\d+\.\d+\.\d+)$', (root / 'Config' / 'DefaultGame.ini').read_text(), re.MULTILINE).group(1)
stage = root / "Saved" / "StagedBuilds" / "Windows"
if not (stage / "CreatureSandbox.exe").is_file():
    raise SystemExit("No Windows staging output; package the project first")
if subprocess.check_output(["git", "status", "--porcelain"], cwd=root, text=True).strip():
    raise SystemExit("Commit source changes before creating release provenance")
revision = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=root, text=True).strip()
destination = root / "Releases" / f"CreatureCombatSandbox-{version}-Windows.zip"
destination.parent.mkdir(exist_ok=True)
with zipfile.ZipFile(destination, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as archive:
    count = 0
    for path in sorted(stage.rglob("*")):
        relative = path.relative_to(stage)
        if not path.is_file() or path.is_symlink() or path.suffix.lower() == ".pdb" or "Saved" in relative.parts:
            continue
        archive.write(path, (Path("Windows") / relative).as_posix())
        count += 1
    archive.writestr("README-Windows.txt", (root / "docs" / f"release-v{version}.md").read_text(encoding="utf-8"))
    archive.writestr("build-info.json", json.dumps({
        "source_commit": revision, "engine": "5.7.4", "configuration": "Development",
        "platform": "Windows x64 / DirectX 11", "debug_symbols": False,
        "source": "https://github.com/TheRevda/creature-combat-sandbox",
    }, indent=2) + "\n")
with zipfile.ZipFile(destination) as archive:
    corrupt = archive.testzip()
    if corrupt:
        raise SystemExit(f"Archive integrity failure: {corrupt}")
with destination.open("rb") as stream:
    digest = hashlib.file_digest(stream, "sha256").hexdigest()
destination.with_suffix(".zip.sha256").write_text(f"{digest}  {destination.name}\n", encoding="ascii")
print(f"Release: {destination.name}, {count} staged files, {destination.stat().st_size:,} bytes")
print(f"Source: {revision}")
print(f"SHA256: {digest}")
