"""Adds the painted attack effects from art/source/revision_visual/ (the
"efecto_solo" and "special_fx" pictures) as mon_<kind>_fx pictures.
They load per battle with the monster poses; the game places and sizes them
(see FOE_FX in src/battle.hpp), so the anchor is simply the middle.
Safe to run again: it replaces only its own manifest lines.
Asset preparation only; the game is all C++.

Run from the project folder: python3 art/tools/add_attack_fx.py
"""
import os
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, '..', 'source', 'revision_visual') + '/'
OUT = os.path.join(HERE, '..', 'game') + '/'
MAN = OUT + 'manifest.txt'
MAX_PX = 168   # longest side; shown at about this size on a 1080p screen

M1 = 'Dungeon_Monstruos_Revision_Visual/Monstruos/'
B1 = 'Dungeon_Minijefes_y_Jefes_Revisados_1_de_3/Jefes_del_juego_y_guardianes/'
B2 = 'Dungeon_Minijefes_y_Jefes_Revisados_2_de_3/'
B3 = 'Dungeon_Minijefes_y_Jefes_Revisados_3_de_3/03_Nuevos_jefes_y_Magma/'
FX = {
    'slime': M1 + 'Lote_1/Monstruos_A_1/png/slime_efecto_solo.png',
    'bat': M1 + 'Lote_1/Monstruos_A_1/png/bat_efecto_solo.png',
    'skeleton': M1 + 'Lote_1/Monstruos_A_2/png/skeleton_efecto_solo.png',
    'lizard': M1 + 'Lote_1/Monstruos_A_2/png/lizard_efecto_solo.png',
    'shaman': M1 + 'Lote_1/Monstruos_B_1/png/shaman_efecto_solo.png',
    'wraith': M1 + 'Lote_1/Monstruos_B_1/png/wraith_efecto_solo.png',
    'ogre': M1 + 'Lote_2/A/Poses_1/ogre/mon_ogre_special_fx.png',
    'golem': M1 + 'Lote_2/A/Poses_1/golem/mon_golem_special_fx.png',
    'dragon': B1 + 'Lote_2/A/Poses_2/dragon/mon_dragon_special_fx.png',
    'demon': M1 + 'Lote_2/B/Poses_1/demon/mon_demon_special_fx.png',
    'queen': B1 + 'Lote_2/B/Poses_1/queen/mon_queen_special_fx.png',
    'mimic': M1 + 'Lote_2/B/Poses_2/mimic/mon_mimic_special_fx.png',
    'slime_king': B1 + 'Lote_1/Monstruos_B_2/png/slime_king_efecto_solo.png',
    'bone_lord': B1 + 'Lote_1/Monstruos_B_2/png/bone_lord_efecto_solo.png',
    'swamp_matriarch': B1 + 'Lote_1/Guardianes_C/png/swamp_matriarch_efecto_solo.png',
    'lich': B1 + 'Lote_1/Guardianes_C/png/lich_efecto_solo.png',
    'ogre_chief': B2 + 'Jefes_del_juego_y_guardianes/Lote_2/C/Poses_1/ogre_chief/mon_ogre_chief_special_fx.png',
    'forge_titan': B2 + 'Jefes_del_juego_y_guardianes/Lote_2/C/Poses_1/forge_titan/mon_forge_titan_special_fx.png',
    'pit_lord': B2 + 'Jefes_del_juego_y_guardianes/Lote_2/C/Poses_2/pit_lord/mon_pit_lord_special_fx.png',
    'vampire_lord': B3 + 'Senor_Vampiro/Arte/PNG/vampire_lord_special_fx.png',
    'goblin_elder': B2 + '03_Nuevos_jefes_y_Magma/Gran_Chaman/Arte/Cuadros/special_fx.png',
    'mimic_king': B3 + 'Rey_Mimico/Arte/Cuadros/special_fx.png',
    'demon_king': B3 + 'Rey_Demonio/Arte/PNG/demon_king_special_fx.png',
    'dragon_magma': B2 + '03_Nuevos_jefes_y_Magma/Dragon_Magma/Arte/Cuadros/special_fx.png',
}

lines = {}
for kind, path in FX.items():
    im = Image.open(SRC + path).convert('RGBA')
    im = im.crop(im.getchannel('A').point(lambda a: 255 if a > 8 else 0).getbbox())
    s = MAX_PX / max(im.size)
    if s < 1:
        im = im.convert('RGBa').resize((max(1, round(im.width * s)), max(1, round(im.height * s))),
                                       Image.Resampling.LANCZOS).convert('RGBA')
    pad = Image.new('RGBA', (im.width + 4, im.height + 4))
    pad.paste(im, (2, 2))
    name = f'mon_{kind}_fx'
    pad.quantize(256, method=Image.FASTOCTREE, dither=Image.NONE).save(OUT + name + '.png', optimize=True)
    lines[name] = f'{name} {pad.width / 2:.1f} {pad.height / 2:.1f} 1.00000 0.0'

keep = [l for l in open(MAN).read().splitlines() if l.split(' ')[0] not in lines]
open(MAN, 'w').write('\n'.join(keep + list(lines.values())) + '\n')
print('added', len(lines), 'effects')
