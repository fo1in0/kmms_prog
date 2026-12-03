#!/usr/bin/env python3
"""
Генератор спрайтов (пиксель-арт) для Qt-версии игры.

Один символ = один пиксель. Размеры спрайтов привязаны к сетке модели:
    1 клетка модели = 4 x 8 пикселей (консольный символ ~ 1:2).
    Марио 3x3 клетки  -> 12x24 px
    Враги/монета 3x2  -> 12x16 px
    Блок 5x3 клетки   -> 20x24 px
    Земля/вода: плитка 8x8 px (2x1 клетки), повторяется (tile).

Запуск:  python3 generate_sprites.py   (нужен Pillow)
Свои картинки можно просто положить поверх PNG с теми же именами и размерами.
"""
from PIL import Image
import os

PAL = {
    '.': (0, 0, 0, 0),
    'K': (24, 20, 20, 255),       # контур
    'R': (216, 40, 0, 255),       # красный
    'r': (150, 20, 0, 255),       # тёмно-красный
    'S': (252, 188, 120, 255),    # кожа
    'B': (0, 88, 248, 255),       # синий
    'b': (0, 56, 168, 255),       # тёмно-синий
    'N': (136, 76, 16, 255),      # коричневый
    'n': (88, 44, 8, 255),        # тёмно-коричневый
    'Y': (252, 200, 40, 255),     # жёлтый
    'y': (200, 140, 0, 255),      # тёмно-жёлтый
    'W': (252, 252, 252, 255),    # белый
    'G': (0, 168, 0, 255),        # зелёный
    'g': (0, 100, 0, 255),        # тёмно-зелёный
    'L': (120, 220, 80, 255),     # светло-зелёный
    'O': (232, 120, 24, 255),     # оранжевый
    'D': (188, 108, 52, 255),     # кирпич
    'd': (120, 60, 24, 255),      # тёмный кирпич
    'M': (252, 220, 168, 255),    # светлый
    'C': (60, 188, 252, 255),     # вода светлая
    'c': (0, 112, 236, 255),      # вода
    'P': (160, 80, 200, 255),     # фиолетовый
    'p': (100, 40, 140, 255),
    'E': (170, 170, 170, 255),    # серый
    'e': (110, 110, 110, 255),
}

SPRITES = {}

# ---------------------------------------------------------------- Марио 12x24
SPRITES['mario'] = """
...KKKKKK...
..KRRRRRRK..
.KRRRRRRRRK.
.KRRRRRRRRK.
.KnnnSSnSK..
KnSnSSSnSSK.
KnSnnSSSnSSK
KnnSSSSnnnn.
..KSSSSSSSK.
...KSSSSSK..
..KRRBRRRK..
.KRRRBRRBRRK
KRRRRBBBBRRR
KSSRBYBBYBRS
KSSBBBBBBBSS
KSSBBBBBBBSS
.KKBBBBBBBKK
..KBBBBBBBK.
..KBBKKBBBK.
.KNNNK.KNNNK
KNNNNK.KNNNK
KNNNNK.KNNNK
KNNNNKKKNNNK
.KKKK...KKK.
""".strip('\n').split('\n')

# -------------------------------------------------------------- враг 12x16
SPRITES['enemy'] = """
....KKKK....
..KKNNNNKK..
.KNNNNNNNNK.
KNNNNNNNNNNK
KNWWNNNNWWNK
KNWKNNNNKWNK
KNNKNNNNKNNK
.KNNNNNNNNK.
..KKMMMMKK..
..KMMMMMMK..
..KMMKKMMK..
.KMMMMMMMMK.
.KKMMMMMMKK.
KnnKKMMKKnnK
KnnnK..KnnnK
.KKK....KKK.
""".strip('\n').split('\n')

# ------------------------------------------------------ летающий враг 12x16
SPRITES['flying_enemy'] = """
WW........WW
WWW......WWW
.WWW.KK.WWW.
..WKKRRKKW..
..KRRRRRRK..
.KRWWRRWWRK.
.KRWKRRKWRK.
.KRRRRRRRRK.
..KRRYYRRK..
..KRYYYYRK..
...KYYYYK...
..KYYYYYYK..
..KYKYYKYK..
.KYYKYYKYYK.
.KKK.KK.KKK.
............
""".strip('\n').split('\n')

# ------------------------------------------------------ прыгающий враг 12x16
SPRITES['jumping_enemy'] = """
.K..K..K..K.
KPK.KPPK.KPK
KPPKPPPPKPPK
.KPPPPPPPPK.
KPPPPPPPPPPK
KPWWPPPPWWPK
KPWKPPPPKWPK
KPPPPPPPPPPK
.KPPKKKKPPK.
.KPKWWWWKPK.
.KPPKKKKPPK.
.KPPPPPPPPK.
KppPPPPPPppK
KppKKppKKppK
.KKK.KK.KKK.
............
""".strip('\n').split('\n')

# ---------------------------------------------------------------- монета 12x16
SPRITES['money'] = """
....KKKK....
...KYYYYK...
..KYYWWYYK..
.KYYWYYYYyK.
.KYWYYKYYyK.
KYYWYYKYYYyK
KYYWYYKYYYyK
KYYWYYKYYYyK
KYYWYYKYYYyK
KYYWYYKYYYyK
KYYYYYKYYYyK
.KYYYYKYYyK.
.KYYYYYYyyK.
..KYYYyyyK..
...KKyyKK...
....KKKK....
""".strip('\n').split('\n')

# ------------------------------------------------------- блоки 20x24
def brick_block():
    rows = []
    for y in range(24):
        row = ''
        for x in range(20):
            if x in (0, 19) or y in (0, 23):
                c = 'K'
            elif y in (1,) or x == 1:
                c = 'M'
            elif y == 22 or x == 18:
                c = 'd'
            elif y % 8 == 4 or (y // 8 == 0 and x == 10) or \
                 (y // 8 == 1 and x in (5, 15)) or (y // 8 == 2 and x == 10):
                c = 'd'
            else:
                c = 'D'
            row += c
        rows.append(row)
    return rows

def question_block(active=True):
    rows = []
    q = [
        "....KKKKKKKK....",
        "...KYYYYYYYYK...",
    ]
    for y in range(24):
        row = ''
        for x in range(20):
            if x in (0, 19) or y in (0, 23):
                c = 'K'
            elif y == 1 or x == 1:
                c = 'M' if active else 'E'
            elif y == 22 or x == 18:
                c = 'y' if active else 'e'
            elif (x, y) in ((3, 3), (16, 3), (3, 20), (16, 20)):
                c = 'K'
            else:
                c = 'Y' if active else 'E'
            row += c
        rows.append(list(row))
    if active:
        # знак вопроса 8x11 по центру блока
        mark = [
            ".nnnnnn.",
            "nnn..nnn",
            "nn....nn",
            ".....nnn",
            "....nnn.",
            "...nnn..",
            "...nn...",
            "........",
            "...nn...",
            "...nn...",
        ]
        for j, line in enumerate(mark):
            for i, ch in enumerate(line):
                if ch != '.':
                    rows[7 + j][6 + i] = ch
    return [''.join(r) for r in rows]

SPRITES['block_brick'] = brick_block()
SPRITES['block_question'] = question_block(True)
SPRITES['block_empty'] = question_block(False)

# ------------------------------------------------------- земля/вода 8x8
SPRITES['ground_top'] = """
LLLLLLLL
GGLGGGLG
gGGgGGGg
DDDDDDDD
DDdDDDDD
DDDDDDdD
dDDDDDDD
DDDdDDDD
""".strip('\n').split('\n')

SPRITES['ground_fill'] = """
DDDDDDDD
DDdDDDDD
DDDDDDdD
dDDDDDDD
DDDDdDDD
DDDDDDDD
DDdDDDDD
DDDDDDdD
""".strip('\n').split('\n')

SPRITES['water_top'] = """
CCcCCCcC
ccCccCcc
cccccccc
cccccccc
cccccccc
cccccccc
cccccccc
cccccccc
""".strip('\n').split('\n')

SPRITES['water_fill'] = """
cccccccc
cccccccc
ccCcccCc
cccccccc
cccccccc
cCcccccc
cccccccc
cccccccc
""".strip('\n').split('\n')

# --------------------------------------------------- плавающая платформа 16x16
SPRITES['platform'] = """
KKKKKKKKKKKKKKKK
KMMMMMMMMMMMMMMK
KMNNNNNNNNNNNNMK
KMNnnnnnnnnnnNMK
KMNnNNNNNNNNnNMK
KMNnNKKKKNNnnNMK
KNNnNKyyKNNNnNNK
KNNnNKyyKNNNnNNK
KNNnNKKKKNNNnNNK
KMNnNNNNNNNNnNMK
KMNnnnnnnnnnnNMK
KMNNNNNNNNNNNNMK
KMMMMMMMMMMMMMMK
KKKKKKKKKKKKKKKK
................
................
""".strip('\n').split('\n')

# ---------------------------------------------------- бонус: звезда 12x16
SPRITES['star'] = """
.....KK.....
....KYYK....
....KYYK....
...KYWYYK...
KKKKYYYYKKKK
KYYYKYYKYYYK
.KYYKYYKYYK.
..KYYYYYYK..
...KYYYYK...
...KYYYYK...
..KYYYYYYK..
..KYYKKYYK..
.KYYK..KYYK.
.KYK....KYK.
KKK......KKK
............
""".strip('\n').split('\n')

# -------------------------------- бонус: хождение по воде (капля) 12x16
SPRITES['water_walk'] = """
.....KK.....
....KCCK....
....KCCK....
...KCCCCK...
...KCWCCK...
..KCCWCCCK..
..KCWCCCCK..
.KCCWCCCCcK.
.KCCCCCCCcK.
.KCCCCCCCcK.
.KcCCCCCccK.
..KcCCCccK..
...KccccK...
....KKKK....
............
............
""".strip('\n').split('\n')

# --------------------------------------------------------------------------
def save(name, rows):
    h = len(rows)
    w = len(rows[0])
    assert all(len(r) == w for r in rows), (name, [len(r) for r in rows])
    img = Image.new('RGBA', (w, h))
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            img.putpixel((x, y), PAL[ch])
    img.save(os.path.join(os.path.dirname(os.path.abspath(__file__)), name + '.png'))
    print(f'{name}.png {w}x{h}')

if __name__ == '__main__':
    for n, r in SPRITES.items():
        save(n, r)
