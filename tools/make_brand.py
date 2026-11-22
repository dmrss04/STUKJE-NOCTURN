"""Generates the NOCTURN brand assets (app icon, README logo, installer artwork) in the accent colour.
Run: python tools/make_brand.py"""
import os
from PIL import Image, ImageDraw, ImageFont, ImageFilter

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
F = lambda n, s: ImageFont.truetype(os.path.join(root, 'Resources', 'Fonts', n), s)
ACCENT = (160, 102, 255)
ACCENT_DEEP = (62, 28, 120)
BG = (6, 6, 9)
TXT = (220, 220, 228)
DIM = (124, 124, 138)


def mark(size):
    """Rounded-square mark with transparent corners: N + accent bar."""
    ss = 4; S = size * ss
    im = Image.new('RGBA', (S, S), (0, 0, 0, 0))
    shape = Image.new('L', (S, S), 0)
    ImageDraw.Draw(shape).rounded_rectangle((0, 0, S - 1, S - 1), radius=S // 5, fill=255)
    im.paste(Image.new('RGBA', (S, S), (13, 13, 18, 255)), (0, 0), shape)
    g = Image.new('RGBA', (S, S), (0, 0, 0, 0))
    ImageDraw.Draw(g).text((S * 0.47, S * 0.52), 'N', font=F('Inter-SemiBold.ttf', int(S * 0.62)), fill=ACCENT + (150,), anchor='mm')
    g = g.filter(ImageFilter.GaussianBlur(S // 24))
    g.putalpha(Image.composite(g.getchannel('A'), Image.new('L', (S, S), 0), shape))
    im.alpha_composite(g)
    d = ImageDraw.Draw(im)
    d.text((S * 0.47, S * 0.52), 'N', font=F('Inter-SemiBold.ttf', int(S * 0.62)), fill=TXT + (255,), anchor='mm')
    d.rectangle((S * 0.74, S * 0.26, S * 0.79, S * 0.76), fill=ACCENT + (255,))
    return im.resize((size, size), Image.LANCZOS)


big = mark(512)
big.save(os.path.join(root, 'Resources', 'icon.png'))
big.save(os.path.join(root, 'Resources', 'Installer', 'nocturn.ico'), sizes=[(16, 16), (32, 32), (48, 48), (64, 64), (128, 128), (256, 256)])
mark(256).save(os.path.join(root, 'docs', 'images', 'logo.png'))

# installer side image (2x of 164x314)
W, H = 328, 628
img = Image.new('RGBA', (W, H), BG + (255,))
g = Image.new('RGBA', (W, H), (0, 0, 0, 0))
ImageDraw.Draw(g).ellipse((-200, -160, 320, 360), fill=ACCENT_DEEP + (130,))
img.alpha_composite(g.filter(ImageFilter.GaussianBlur(70)))
d = ImageDraw.Draw(img)
for i in range(9):
    y = 380 + i * 22
    d.line((40, y, W - 40, y + (i % 3 - 1) * 6), fill=(36, 36, 46), width=1)
d.text((40, 70), 'S T U K J E', font=F('Inter-Medium.ttf', 18), fill=DIM)
v = Image.new('RGBA', (520, 120), (0, 0, 0, 0))
ImageDraw.Draw(v).text((0, 0), 'NOCTURN', font=F('Inter-SemiBold.ttf', 92), fill=TXT)
vg = Image.new('RGBA', v.size, (0, 0, 0, 0))
ImageDraw.Draw(vg).text((0, 0), 'NOCTURN', font=F('Inter-SemiBold.ttf', 92), fill=ACCENT + (170,))
vg = vg.filter(ImageFilter.GaussianBlur(9))
for layer in (vg, v):
    r = layer.rotate(90, expand=True)
    img.alpha_composite(r, (W - r.width - 36, H - r.height - 60))
d.rectangle((40, 104, 46, 170), fill=ACCENT)
for k, t in enumerate(('SEMI-MODULAR', 'SYNTHESIZER', 'MODEL N-01')):
    d.text((56, 108 + k * 22), t, font=F('Inter-Regular.ttf', 15), fill=DIM)
img.convert('RGB').save(os.path.join(root, 'Resources', 'Installer', 'wizard.bmp'))
small = Image.new('RGBA', (110, 110), (13, 13, 18, 255)); small.alpha_composite(mark(110))
small.convert('RGB').save(os.path.join(root, 'Resources', 'Installer', 'small.bmp'))
print('brand assets written')
