"""Rebuild the Home PNG parts for LVGL Pro from the five source frames. Run with Python and Pillow."""

from pathlib import Path

from PIL import Image, ImageChops


ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "ui/DESKMOO_UI/images/background/home/focus"
OUTPUT = SOURCE / "parts"


def main():
    frames = []
    for number in range(1, 6):
        with Image.open(SOURCE / f"focus_frame{number}.png") as source:
            frames.append(source.convert("RGBA"))

    width, height = frames[0].size
    changed = Image.new("L", (width, height))
    for frame in frames:
        if frame.size != (width, height):
            raise ValueError("All focus frames must use the same canvas")
        delta = ImageChops.difference(frames[0], frame)
        for channel in delta.split():
            changed = ImageChops.lighter(changed, channel)

    bounds = changed.getbbox()
    if bounds is None:
        raise ValueError("The focus frames contain no movement")
    OUTPUT.mkdir(exist_ok=True)
    base = frames[0].copy()
    base.paste((0, 0, 0, 0), bounds)
    base.save(OUTPUT / "base.png")
    for i, frame in enumerate(frames, start=1):
        frame.crop(bounds).save(OUTPUT / f"move{i}.png")
    print(f"worker_motion in home_worker.xml: x={bounds[0]}, y={bounds[1]}")


if __name__ == "__main__":
    main()
