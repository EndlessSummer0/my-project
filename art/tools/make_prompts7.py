# Writes art/MOVESETS_BOSSES.md and art/ART_PROMPTS_7.md for the 5 boss sheets in art/source/bosses/.
import sys
SRC = "art/source/bosses/"
B = [
 dict(key="demon_king", es="Rey Demonio", role="Jefe final", folder="01_Rey_Demonio/",
  files=["01_Rey_Demonio_Espera.png","02_Rey_Demonio_Ataque_v2.png","03_Rey_Demonio_Corona.png","04_Rey_Demonio_Herido.png","05_Rey_Demonio_Derrotado.png"],
  desc="the Demon King: a purple-skinned demon king with tall curved purple horns, a gold crown with a ruby, dark plum armor with angular gold trim and ruby gems, a crimson and magenta cape with gold edges, and a long greatsword with a red glowing blade",
  idle="stands tall with both hands resting on the hilt of the greatsword planted point-down, cape moving slightly",
  atk=("Tajo del Abismo", "Golpe fuerte anunciado (Heavy): daño físico alto, se puede cortar aturdiéndolo",
       "raises the greatsword high over his head with both hands (this is the warning pose), then brings it down in a huge downward slash"),
  sp=("Corona de Ruina", "Fuego (Fire): daño mágico y Quemadura breve si conecta",
      "plants the greatsword point-down into the ground with both hands; a ring of crimson-magenta dark fire bursts up around him",
      "a ring of crimson-magenta dark fire bursting up from the ground, seen from the side, wide and flat"),
  extra=[("Aviso del tajo (espada en alto)", "warning", "Una pose quieta que se muestra el turno antes del Tajo, para que el jugador sepa que viene y se defienda.",
          "holds the greatsword raised high over his head with both hands, ready to strike, eyes glowing red, cape blowing back")]),
 dict(key="vampire_lord", es="Señor Vampiro", role="Mini jefe", folder="02_Senor_Vampiro/",
  files=["01_Senor_Vampiro_Espera.png","02_Senor_Vampiro_Ataque_v2.png","03_Vampiro_Festin.png","04_Senor_Vampiro_Herido.png","05_Senor_Vampiro_Derrotado.png"],
  desc="the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier",
  idle="stands upright and elegant, rapier held low in one hand, the other hand at his chest",
  atk=("Estocada Carmesí", "Ataque normal (Attack): daño físico. Estela recta alineada con la punta, nunca un arco",
       "pulls the rapier back, then lunges forward in a long straight thrust, body low and stretched"),
  sp=("Festín de Sangre", "Robo de vida (Drain): cura lo que quita de verdad. Al resolverse activa Sombra del Filo y, contra el Pícaro, la Maldición",
      "reaches out with his free open hand; a stream of red blood droplets flows from the enemy into his palm",
      "a curved stream of red blood droplets flowing from left to right, ending in a small swirl on the right"),
  extra=[("Sombra del Filo activa", "shadow", "Su pose quieta mientras esquiva los críticos (3 turnos). Ayuda a que el jugador vea el efecto.",
          "stands in his idle pose wrapped in a thin dark purple shadow aura, his outline doubled by a faint shadow silhouette, eyes glowing red"),
         ("Crítico esquivado", "dodge", "Se usa en lugar de la pose de herido cuando esquiva un crítico (la ficha pide no usar herido).",
          "sidesteps to the RIGHT with a smirk, body turning into dark mist at the edges, cape swirling, rapier still in hand")]),
 dict(key="goblin_elder", es="Gran Chamán Goblin", role="Mini jefe", folder="03_Chaman_Goblin/",
  files=["01_Chaman_Goblin_Espera.png","02_Chaman_Goblin_Ataque_v2.png","03_Chaman_Mal_de_Ojo.png","04_Chaman_Goblin_Herido.png","05_Chaman_Goblin_Derrotado.png"],
  desc="the Great Goblin Shaman: a green goblin wearing a bone skull mask and a headdress of huge dark purple feathers and bones, a ragged cloak of teal, orange and red feathers and leaves, and a tall bone totem staff with a green eye gem",
  idle="stands hunched holding the tall totem staff upright beside him, feathers moving slightly",
  atk=("Golpe de Tótem", "Ataque normal (Attack): un golpe físico, sin aturdir",
       "swings the totem staff overhead and smashes its head down toward the ground in front of him"),
  sp=("Tótem del Mal de Ojo", "Maldición (Curse): Debilidad temporal. No hace daño, no invoca, no se acumula",
      "raises the totem staff high; the green eye gem on top opens and glows, casting a green evil-eye light",
      "a glowing green evil eye symbol with thin rays, floating, round"),
  extra=[]),
 dict(key="mimic_king", es="Rey Mímico", role="Mini jefe", folder="04_Rey_Mimico/",
  files=["01_Rey_Mimico_Espera.png","02_Rey_Mimico_Ataque_v2.png","03_Mimico_Caparazon.png","04_Rey_Mimico_Herido.png","05_Rey_Mimico_Derrotado.png"],
  desc="the Mimic King: a large dark wooden treasure chest monster with a stepped gold-trimmed lid, an orange diamond gem on top, a violet lock plate, sharp teeth, a purple tongue, yellow eyes glowing inside, and four stubby clawed legs",
  idle="crouches on its four legs, lid slightly open showing teeth and yellow eyes",
  atk=("Mordida del Cofre", "Ataque normal (Attack): tapa abierta como aviso, se cierra al contacto. Sin robar oro",
       "opens the lid very wide as a warning, lunges forward, and snaps the lid shut on contact"),
  sp=("Caparazón Dorado", "Escudo (Shield): gana defensa física unos turnos. No ataca ni bloquea magia",
      "slams the lid shut and locks it; its gold trim glows and a golden shell of light covers the chest",
      "a golden dome-shaped shell of light with small sparkles, empty inside"),
  extra=[("Caparazón activo", "shell", "Su pose quieta mientras dura el Caparazón, para que se vea que está protegido.",
          "crouches with the lid locked shut, gold trim glowing softly, a faint golden shine over the chest")]),
 dict(key="dragon_magma", es="Dragón Rojo · Fase Magma", role="Segunda forma del Dragón (al 50% de vida)", face="RIGHT", folder="05_Dragon_Magma/",
  files=["01_Dragon_Rojo_Fase_Magma.png","02_Dragon_Barrenazo.png","03_Dragon_Aliento.png","04_Dragon_Magma_Herido.png","05_Dragon_Magma_Derrotado.png"],
  desc="the Red Dragon in its Magma phase: a red dragon covered in dark volcanic armor plates with glowing orange lava cracks, gold horns and spikes, a cream belly and big red wings",
  idle="stands on four legs with wings half open, lava cracks pulsing",
  atk=("Barrenazo de Escoria", "Baja defensa (Sunder): barre con la cola y reduce la defensa si conecta",
       "coils its body and whips its heavy tail in a wide sweep along the ground, throwing hot slag"),
  sp=("Aliento de Magma", "Fuego (Fire): inhala y lanza fuego desde el hocico. Quemadura si conecta",
      "rears back and inhales, chest glowing, then breathes a stream of molten magma fire forward",
      "a long stream of molten magma fire, orange and red with black slag bits, wide at the end"),
  extra=[("Transformación (de forma normal a Magma)", "transform", "Un cuadro para el momento del 50% de vida, entre la forma vieja y la nueva.",
          "roars with wings spread wide as its red scales crack open and glowing lava bursts through, dark volcanic plates forming on its body")]),
]

RULES0 = ("Same character, same colours, details and proportions as the attached pictures, same pixel-art style. "
         "Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.")
FXRULES = "Only the effect, no character. Same pixel-art style and colours as the attached pictures. Transparent background, no text, no frame."
STRIP = ("Make one wide image: a horizontal strip of {n} frames of the same character, left to right, evenly spaced, "
         "all the same size, feet on the same baseline, with clear empty space between frames so they never touch.")
ONE = "Each frame is one single clean drawing of the character, no ghost copies, no motion blur."

ms, pr = [], []
m, p = ms.append, pr.append

m("# Jefes nuevos: movimientos y cuadros\n")
m("Lista igual a `art/MOVESETS.md`, para los 5 personajes de la ficha V3 (`docs/Jefes_Ficha_V3.pdf`).")
m("Las 5 poses de cada uno ya existen en `art/source/bosses/`. Lo que falta son los cuadros intermedios,")
m("las poses extra que piden sus reglas y los efectos sueltos (la ficha dice que los efectos van en capas aparte).\n")
m("Reglas de entrega: PNG transparente, sin texto ni marco, pies a la misma altura en todos los cuadros. Mirando a la **IZQUIERDA**, menos el Dragón Magma, que se pintó mirando a la derecha: se pide igual y yo lo volteo.\n")
m("## Qué tiene y qué falta, por personaje\n")
for b in B:
    m(f"### {b['es']} — {b['role']}\n")
    m(f"Quieto (texto del prompt): *{b['idle']}*.\n")
    m("| Movimiento | Qué hace en combate | Ya existe | Falta |")
    m("|---|---|---|---|")
    m(f"| Quieto | Respira (lo hace el código) | `{b['files'][0]}` | Ciclo de 4 cuadros (opcional) |")
    m(f"| Ataque: {b['atk'][0]} | {b['atk'][1]} | `{b['files'][1]}` (impacto) | Preparación y recuperación |")
    m(f"| Especial: {b['sp'][0]} | {b['sp'][1]} | `{b['files'][2]}` | Carga, y el efecto solo |")
    m(f"| Herido | Recibe un golpe | `{b['files'][3]}` | — |")
    m(f"| Derrotado | Cae | `{b['files'][4]}` (en el suelo) | Tambaleo y caída |")
    for t, k, why, _ in b["extra"]:
        m(f"| {t} | {why} | — | 1 pose |")
    m("")
m("## Total por personaje\n")
m("| Personaje | Cuadros que faltan |\n|---|---|")
for b in B:
    m(f"| {b['es']} | {4 + 2 + 2 + 1 + 2 + len(b['extra'])} (4 quieto, 2 ataque, 1 carga + 1 efecto, 2 derrota, {len(b['extra'])} extra) |")
m("\nPara usar la preparación y la recuperación de ataque y especial hay que cambiar un poco el código (hoy los monstruos usan una sola pose por acción). Lo hago cuando lleguen y lo apruebes.\n")

p("# Prompts de ChatGPT: jefes nuevos\n")
p("Mismo método que `art/ART_PROMPTS_6.md`: cada prompt pide **una tira**, una sola imagen con varios cuadros en fila. "
  "Uno por mensaje. Adjunta las imágenes que dice cada prompt (están en `art/source/bosses/`). "
  "Si un cuadro sale mal, pide: *\"Fix frame 2 only, keep the others exactly the same.\"*\n")
p("En las tiras de ataque y especial, el cuadro del medio es la pose que ya tienes: así el personaje no cambia.\n")
def block(title, file, attach, text):
    p(f"#### {title}\n")
    p(f"Guardar como `{file}`. Adjuntar: {attach}.\n")
    p("```\n" + text + "\n```\n")
for b in B:
    RULES = RULES0.replace("LEFT", b.get("face", "LEFT"))
    f = [f"`{b['folder']}{x}`" for x in b["files"]]
    p(f"## {b['es']}\n")
    p(f"Descripción: *{b['desc']}*.\n")
    block("Quieto (ciclo de 4 cuadros)", f"{b['key']}_idle_strip.png", f[0],
          f"{STRIP.format(n=4)}\nCharacter: {b['desc']}.\nMove: a calm breathing loop; the character {b['idle']}. "
          "Frame 1 matches the attached picture exactly; frames 2-4 show tiny changes (chest up, cape or feathers moving, back down) so the 4 frames loop smoothly.\n"
          f"{ONE}\n{RULES}")
    block(f"Ataque: {b['atk'][0]}", f"{b['key']}_attack_strip.png", f"{f[0]} y {f[1]}",
          f"{STRIP.format(n=3)}\nCharacter: {b['desc']}.\nThe first attached picture is the idle stance; the second is the moment of impact.\n"
          f"Move: the character {b['atk'][2]}.\n"
          "Frame 1: wind-up, body pulled back, getting ready. Frame 2: the impact, matching the second attached picture exactly. "
          "Frame 3: recovery, coming back toward the idle stance.\n"
          f"{ONE}\n{RULES}")
    block(f"Especial: {b['sp'][0]}", f"{b['key']}_special_strip.png", f"{f[0]} y {f[2]}",
          f"{STRIP.format(n=3)}\nCharacter: {b['desc']}.\nThe first attached picture is the idle stance; the second is the special move at full power.\n"
          f"Move: the character {b['sp'][2]}.\n"
          "Frame 1: charging up, power starting to gather. Frame 2: full power, matching the second attached picture exactly (without big effects). "
          "Frame 3: recovery, coming back toward the idle stance.\n"
          f"{ONE}\n{RULES}")
    block(f"Efecto solo: {b['sp'][0]}", f"{b['key']}_special_fx.png", f[2],
          f"Make one image of the special effect alone: {b['sp'][3]}.\nThis effect goes with {b['desc']}.\n{FXRULES}")
    block("Derrotado (3 cuadros)", f"{b['key']}_defeated_strip.png", f"{f[3]} y {f[4]}",
          f"{STRIP.format(n=3)}\nCharacter: {b['desc']}.\nThe first attached picture is the hurt pose; the second is lying defeated.\n"
          "Frame 1: staggering after the last hit, about to fall. Frame 2: falling down. "
          "Frame 3: lying defeated on the ground, matching the second attached picture exactly.\n"
          f"{ONE}\n{RULES}")
    for t, k, why, action in b["extra"]:
        block(t, f"{b['key']}_{k}.png", f"{f[0]} y {f[1]}",
              f"Make one image of the same character: the character {action}.\nCharacter: {b['desc']}.\n{RULES}")

open(sys.argv[1], "w").write("\n".join(ms))
open(sys.argv[2], "w").write("\n".join(pr))
