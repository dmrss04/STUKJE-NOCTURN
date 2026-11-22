"""Builds docs/images/banner.png from docs/images/screenshot.png (run: python tools/make_banner.py)."""
import os
from PIL import Image, ImageDraw, ImageFont, ImageFilter, ImageChops

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
F = lambda n, s: ImageFont.truetype(os.path.join(root, 'Resources', 'Fonts', n), s)
main = Image.open(os.path.join(root, 'docs', 'images', 'screenshot.png')).convert('RGBA')

W, H = 1600, 520
b = Image.new('RGBA', (W, H), (6, 6, 9, 255))
g = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(g)
d.ellipse((-260, -300, 760, 620), fill=(62, 28, 120, 130)); d.ellipse((1100, 200, 1900, 900), fill=(11, 90, 102, 90))
b.alpha_composite(g.filter(ImageFilter.GaussianBlur(110)))

ui = main.resize((900, int(900 * main.height / main.width)), Image.LANCZOS)
mask = Image.new('L', ui.size, 0); md = ImageDraw.Draw(mask)
for x in range(ui.width):
    md.line((x, 0, x, ui.height), fill=int(255 * min(1, max(0, (x - 40) / 260))))
fade = Image.new('L', ui.size, 0); fd = ImageDraw.Draw(fade)
for y in range(ui.height):
    fd.line((0, y, ui.width, y), fill=int(255 * min(1, max(0, (ui.height - 60 - y) / 200))))
ui.putalpha(ImageChops.multiply(ImageChops.multiply(mask, fade), Image.new('L', ui.size, 215)))
b.alpha_composite(ui, (W - ui.width + 40, 40))

d = ImageDraw.Draw(b)
d.text((96, 150), 'S T U K J E', font=F('Inter-Medium.ttf', 22), fill=(124, 124, 138))
t = Image.new('RGBA', (W, H), (0, 0, 0, 0))
ImageDraw.Draw(t).text((90, 180), 'NOCTURN', font=F('Inter-SemiBold.ttf', 120), fill=(160, 102, 255, 160))
b.alpha_composite(t.filter(ImageFilter.GaussianBlur(14)))
d.text((90, 180), 'NOCTURN', font=F('Inter-SemiBold.ttf', 120), fill=(222, 222, 230))
d.rectangle((96, 340, 101, 400), fill=(160, 102, 255))
d.text((118, 342), 'Semi-modular synthesizer  ·  Model N-01', font=F('Inter-Regular.ttf', 26), fill=(200, 200, 210))
d.text((118, 378), 'VST3  ·  Standalone  ·  Windows x64', font=F('Inter-Regular.ttf', 20), fill=(124, 124, 138))
b.convert('RGB').save(os.path.join(root, 'docs', 'images', 'banner.png'), optimize=True)
print('banner written')
