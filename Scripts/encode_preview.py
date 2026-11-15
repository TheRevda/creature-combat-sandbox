"""Encode an existing sequence of captured game-window PNGs; does not capture UI.

Optional documentation dependency: Pillow. Input PNGs and times.json live in
Saved/capture. Timing is preserved to the nearest GIF centisecond.
"""
import json
import argparse
from pathlib import Path
from PIL import Image

root = Path(__file__).resolve().parents[1]
capture = root / "Saved" / "capture"
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--prefix', default='frame')
parser.add_argument('--timing', default='times.json')
args = parser.parse_args()
paths = sorted(capture.glob(f"{args.prefix}-*.png"))
times = json.loads((capture / args.timing).read_text())
if len(paths) != len(times) or not paths:
    raise ValueError("One timestamp is required for every captured frame")
durations = [max(10, round((b - a) / 10) * 10) for a, b in zip(times, times[1:])]
durations.append(durations[-1] if durations else 500)
frames = [Image.open(path).convert("RGB") for path in paths]
output = root / "docs" / "images" / "gameplay.gif"
frames[0].save(output, save_all=True, append_images=frames[1:], duration=durations, loop=0)
print(f"Encoded {len(frames)} actual game-window frames, {sum(durations)/1000:.2f} seconds")
