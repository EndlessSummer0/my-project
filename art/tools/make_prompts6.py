# Writes art/ART_PROMPTS_6.md: ChatGPT prompts for every character's moves.
import sys
out = []
w = out.append

HEROES = [
 ("swordsman","Espadachín","a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star",
  "Basic attack: a diagonal sword slash forward, shield held at his side.",
  "Power Strike: a heavy overhead sword chop, shield kept at his side, with a bright flash on the blade.",
  "Rally: he raises the sword high and shouts, a warm golden glow of healing around him.",
  "Defend: he crouches behind his raised shield, braced, sword pulled back.", True),
 ("archer","Arquero","a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back",
  "Basic attack: he draws the bow fully and looses one arrow forward.",
  "Volley: he leans back and fires three arrows at once from the bow, arrows fanned out.",
  "Venom Arrow: a slow careful aim with a green, dripping poisoned arrow on the string.",
  "Defend: he steps back, bow held across his body, cape pulled up to cover himself.", True),
 ("berserker","Berserker","a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe",
  "Basic attack: a wide horizontal axe swing.",
  "Frenzy: a furious overhead axe smash with red rage aura and cracks of red energy.",
  "War Cry: he plants the axe, leans forward and roars, red shockwave lines around his mouth.",
  "Defend: he holds the axe haft across his chest with both hands, knees bent, braced.", True),
 ("mage","Maga","a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal",
  "Basic attack (Arcane Bolt): she thrusts the staff forward and a purple orb of light leaves the crystal.",
  "Fireball: both hands on the staff swung forward, a big fireball bursting from the crystal.",
  "Frost Lance: she points the staff forward, an icy blue spear of ice forming in front of it.",
  "Defend: she holds the staff upright in front of her, a faint purple magic circle as a shield.", True),
 ("rogue","Pícaro","a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand",
  "Basic attack (Stab): a quick lunge stabbing forward with the right dagger.",
  "Backstab: a low crouched lunge with both daggers crossing in an X slash.",
  "Smoke Bomb: he throws a small round bomb down, grey smoke puffing up around his legs.",
  "Defend: he crouches low with both daggers crossed in front of his face.", True),
 ("paladin","Paladina","a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace",
  "Basic attack: a forward swing of the mace, shield kept up.",
  "Holy Smite: a heavy overhead mace smash wrapped in golden holy light.",
  "Divine Shield: she raises the sun shield high, a dome of golden light forming around her.",
  "Defend: she kneels slightly behind the raised sun shield, mace pulled back.", True),
 ("samurai","Samurái","a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana",
  "Basic attack (Katana Cut): a fast horizontal katana slash.",
  "Iaijutsu: a lightning-fast draw cut, body low and stretched forward, a white slash trail.",
  "Still Mind (focus pose): he stands calm with the katana sheathed at his hip, eyes closed, hand on the hilt, a soft white aura.",
  "Defend: katana held vertical in front of him with both hands, ready to parry.", False),
 ("lancer","Lancero","a lancer knight in steel armor with a helmet with a green plume, holding a long spear",
  "Basic attack (Thrust): a straight spear thrust forward.",
  "Skewer: a deep lunge with the spear driven forward with both hands, front knee bent.",
  "Sweeping Lance (focus pose): a wide horizontal spear sweep, the spear held far out to the front.",
  "Defend: spear held diagonally across the body, planted, braced.", False),
 ("spellblade","Espada rúnica","a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes",
  "Basic attack (Runic Cut): a diagonal slash with the rune sword.",
  "Arcane Edge: a powerful forward slash with the blade burning with bright blue arcane fire.",
  "Runic Ward (focus pose): the sword held upright before the face, glowing blue runes circling him.",
  "Defend: sword held horizontally above the head, other hand raised, small rune shield.", False),
 ("martial_artist","Artista marcial","a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists",
  "Basic attack (Fist Strike, Tiger stance): a straight forward punch, rear leg extended.",
  "Palm Strike: an open-palm strike pushed forward with a burst of air at the palm.",
  "Flowing Counter (focus pose): a flowing defensive stance, one open hand forward, the other near the chest.",
  "Defend (Crane stance): standing on one leg, the other knee raised, arms spread like wings.", False),
 ("necromancer","Nigromante","a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff",
  "Basic attack (Grave Touch): he points the staff forward, a ghostly green-purple hand of energy reaching out.",
  "Raise Skeleton: he raises the staff high, green light and a few bones rising from the ground in front of him.",
  "Bone Ward (focus pose): bones swirling around him forming a ring, staff held close to the chest.",
  "Defend: robe pulled across the body with one arm, staff held up.", False),
 ("runesmith","Herrero rúnico","a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer",
  "Basic attack (Forge Hammer): an overhead hammer blow downward.",
  "Rune Break: a massive two-handed hammer smash, runes on the hammer glowing orange and breaking into sparks.",
  "Mirror Sigil (focus pose): he draws a glowing round sigil in the air with his free hand, hammer at his side.",
  "Defend: hammer held horizontally in front of him with both hands, braced.", False),
]

MONSTERS = [
 ("slime","Slime","a round green slime with angry eyes","squishes down then lunges forward spitting a splash of acid","it wobbles and shines while its body regrows, green bubbles rising"),
 ("bat","Murciélago","a purple cave bat with big wings","dives forward with open jaws in a flurry of bites","bites and drains blood, red droplets flowing into it"),
 ("skeleton","Esqueleto","a skeleton warrior with a short sword and a round shield","raises the sword and brings down a heavy blow","raises the bone shield, white bone shards forming a barrier"),
 ("lizard","Lagarto","a green lizardman in leather armor with claws","slashes forward with a flurry of claws","lunges with open jaws dripping green venom"),
 ("shaman","Chamán goblin","a goblin shaman in a red hood with a skull staff and purple magic","swings the skull staff forward","raises the skull staff, a purple hex symbol or green healing light glowing above it"),
 ("wraith","Espectro","a hooded dark blue wraith with glowing purple eyes and ghostly claws","reaches forward with ghostly claws draining life (blue wisps)","fades out, half transparent, body turning to mist"),
 ("ogre","Ogro","a big purple ogre with a spiked wooden club and a fur shoulder","swings the club sideways","lifts the club high over the head, ready for a huge smash"),
 ("golem","Gólem de piedra","a grey stone golem with moss and a glowing blue rune on its chest","punches forward with a huge stone fist","slams both fists on the ground, rocks and dust flying (quake)"),
 ("dragon","Dragón rojo","a red dragon with wings and horns","whips its tail in a wide sweep","breathes a big cone of fire from its mouth"),
 ("demon","Demonio","a red winged demon with horns holding pink-purple fire in its hands","throws a bolt of hellfire forward","holds its hands together making a dark pact, a dark purple sigil glowing"),
 ("queen","Reina Demonio","the Demon Queen: a white-haired demon woman with horns, a crown and a dark purple and gold gown","throws dark purple hellfire forward with one hand","spreads her arms, a dark curse sigil and soul wisps flowing to her"),
 ("mimic","Mímico","a treasure chest mimic with teeth, a red gem and a long tongue","lunges forward chomping with its lid open wide","gnaws gold coins, coins spilling out of its mouth"),
]
MINI = [
 ("slime_king","Rey Slime","a big golden slime king wearing a crown","slime","acid splash forward","regrows, golden bubbles"),
 ("bone_lord","Señor de los Huesos","a skeleton lord with a purple crown, a bone club and a big skull shield","skeleton","heavy club blow","raises the skull shield, bone barrier"),
 ("swamp_matriarch","Matriarca del Pantano","a big swamp lizard matriarch with a spiky frill","lizard","claw flurry","venom bite with dripping green poison"),
 ("lich","Liche","a skeletal lich in purple robes with purple fire in both hands","wraith","life-draining purple claw","fades into transparent purple mist"),
 ("ogre_chief","Jefe Ogro","an orange ogre chief with a spiked club, horned helmet and bone necklace","ogre","huge club smash","raises the club for a telegraphed giant smash"),
 ("forge_titan","Titán de la Forja","a bronze forge titan of metal plates with glowing orange furnace cracks and smoking chimney","golem","heavy metal punch","slams the ground, lava sparks (quake)"),
 ("pit_lord","Señor del Abismo","a big red pit lord demon with horns, wings and orange fire whips","demon","throws dark hellfire","raises a ring of dark hellfire"),
]

RULES_H = ("Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. "
           "Full body, facing RIGHT, three-quarter side view, nothing cut off. "
           "Transparent background, no ground, no shadow, no text, no frame, no numbers.")
RULES_M = ("Same creature, same colours, details and proportions as the attached picture, same pixel-art style. "
           "Full body, facing LEFT, nothing cut off. "
           "Transparent background, no ground, no shadow, no text, no frame, no numbers.")
STRIP = ("Make one wide image: a horizontal strip of {n} frames of the same character, left to right, evenly spaced, "
         "all the same size, feet on the same baseline, with clear empty space between frames so they never touch.")

def block(title, file, attach, text):
    w(f"#### {title}\n")
    w(f"Guardar como `{file}`. Adjuntar: {attach}.\n")
    w("```\n" + text + "\n```\n")

w("# Prompts de ChatGPT: movimientos de todos los personajes\n")
w("Estos prompts siguen la lista de `art/MOVESETS.md`. Cada prompt pide **una tira** (una sola imagen con varios cuadros en fila),")
w("así ChatGPT mantiene el mismo personaje en todos los cuadros. Yo recorto la tira, alineo los cuadros por los pies y los pongo con")
w("los nombres que usa el juego.\n")
w("## Cómo usarlos\n")
w("- **Un prompt por mensaje.** Guarda cada respuesta como PNG con el nombre indicado.")
w("- **Adjunta siempre las imágenes que dice cada prompt** (están en `art/game/`). Son la referencia de estilo y tamaño.")
w("- Las imágenes que me mandes a mitad de una respuesta mía no se guardan: mándalas en un mensaje nuevo.")
w("- Si un cuadro sale mal (doble escudo, arma rota, cara distinta), pide: *\"Fix frame 3 only, keep the others exactly the same.\"*")
w("- Si ChatGPT pone fondo blanco o cuadros de colores, pide: *\"Same image with a transparent background.\"*\n")
w("**Qué es cada tira de héroe (5 cuadros):** los cuadros 1 a 4 son el camino desde la pose quieta hasta la pose clave")
w("(20%, 40%, 65% y 85% del movimiento); el cuadro 5 es la pose clave. Así reemplazan los cuadros que hoy genera el juego")
w("y que tienen errores. No hace falta cambiar código.\n")
w("**Orden recomendado:** primero ataque, habilidad y herido de cada héroe (lo que más se ve); luego concentración y defensa;")
w("luego caminar; al final los monstruos.\n")

w("## Héroes\n")
for key, es, desc, atk, sk1, sk2, guard, missing in HEROES:
    idle = f"`hero_{key}_idle.png`"
    w(f"### {es} (`{key}`)\n")
    w(f"Descripción para todos sus prompts: *{desc}*.\n")
    def hero_strip(title, file, keypic, action, new_key=False):
        attach = idle + (f" y `{keypic}`" if keypic else "")
        lead = (f"The first attached picture is the character standing idle"
                + (f"; the second is the final pose of this move." if keypic else "."))
        last = ("Frame 5 is the final pose: match the second attached picture exactly." if keypic and not new_key
                else "Frame 5 is the final, strongest pose of the move.")
        text = (f"{STRIP.format(n=5)}\nCharacter: {desc}.\n{lead}\nMove: {action}\n"
                f"Frames 1-4 show the motion going from the idle stance toward the final pose: "
                f"frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. "
                f"Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.\n"
                f"{last}\n{RULES_H}")
        block(title, file, attach, text)
    hero_strip("Ataque básico", f"{key}_attack_strip.png", f"hero_{key}_attack.png", atk)
    hero_strip("Habilidad", f"{key}_skill_strip.png", f"hero_{key}_skill.png", sk1)
    focus_pic = None if missing else f"hero_{key}_focus.png"
    guard_pic = None if missing else f"hero_{key}_guard.png"
    hero_strip("Concentración (habilidad de apoyo)" + (" — pose nueva" if missing else ""), f"{key}_focus_strip.png", focus_pic, sk2, missing)
    hero_strip("Defensa" + (" — pose nueva" if missing else ""), f"{key}_guard_strip.png", guard_pic, guard, missing)
    hero_strip("Herido", f"{key}_hurt_strip.png", f"hero_{key}_hurt.png",
               "Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.")
    walk_attach = idle + " y los 6 `walk_" + key + "_0..5.png`"
    block("Caminar (ciclo de 12 cuadros)", f"{key}_walk_strip.png", walk_attach,
          f"{STRIP.format(n=12)}\nCharacter: {desc}.\n"
          "Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. "
          "The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. "
          "Weapon carried the same way in every frame, one weapon only.\n" + RULES_H)
    block("Derrotado (opcional, solo si rediseñas al personaje)", f"{key}_defeated.png", f"{idle} y `hero_{key}_defeated.png`",
          f"Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.\nCharacter: {desc}.\n" + RULES_H.replace("facing RIGHT, three-quarter side view, ", ""))

w("## Monstruos\n")
w("Hoy el juego usa **una** pose por acción (`attack`, `special`, `hurt`, `defeated`). Las tiras de 3 cuadros")
w("(preparación, golpe, recuperación) necesitan un cambio pequeño en el código, que hago cuando lleguen y tú lo apruebes.")
w("Si prefieres no tocar código, pide solo el cuadro del medio de cada tira.\n")
def monster(key, es, desc, attack, special, base=None):
    pic = f"`mon_{key}.png`"
    attach = pic + (f" (y `mon_{base}_attack.png` como guía de movimiento)" if base else "")
    w(f"### {es} (`{key}`)\n")
    w(f"Descripción: *{desc}*.\n")
    block("Ataque", f"{key}_attack_strip.png", attach,
          f"{STRIP.format(n=3)}\nCreature: {desc}.\nMove: it {attack}.\n"
          "Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. "
          "Frame 3: recovery, coming back to its normal stance.\n" + RULES_M)
    block("Especial", f"{key}_special_strip.png", attach,
          f"{STRIP.format(n=3)}\nCreature: {desc}.\nMove: it {special}.\n"
          "Frame 1: charging up. Frame 2: releasing the power at full strength. "
          "Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.\n" + RULES_M)
    block("Herido", f"{key}_hurt.png", pic,
          f"Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.\nCreature: {desc}.\n" + RULES_M)
    block("Derrotado", f"{key}_defeated_strip.png", pic,
          f"{STRIP.format(n=3)}\nCreature: {desc}.\nFrame 1: staggering, about to fall. Frame 2: falling. "
          "Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).\n" + RULES_M)
for m in MONSTERS: monster(*m)
w("### Segundas formas (una imagen cada una)\n")
for key, es, desc, form in [("wraith","Espectro","a hooded dark blue wraith","phased out: half transparent, made of mist, eyes glowing brighter"),
                            ("golem","Gólem","a grey stone golem","hardened: covered in blue crystal armor, rune glowing bright"),
                            ("dragon","Dragón","a red dragon","flying: wings spread wide, in the air, legs tucked"),
                            ("queen","Reina Demonio","the Demon Queen","enraged: red fiery aura, eyes glowing red, hair flowing up")]:
    block(f"{es}: segunda forma", f"{key}_form2.png", f"`mon_{key}.png`",
          f"Make one image of the same creature in its second form, {form}.\nCreature: {desc}.\n" + RULES_M)

w("## Mini jefes\n")
w("Hoy solo tienen la imagen quieta y usan las poses de su monstruo base. Estos prompts les dan sus propias poses.\n")
for key, es, desc, base, attack, special in MINI: monster(key, es, desc, attack, special, base)

w("## Rey Demonio y jefes nuevos\n")
w("Ya están en `art/ART_PROMPTS_5.md` (Rey Demonio, Señor Vampiro, Brujo goblin y Rey Mímico).\n")
open(sys.argv[1], "w").write("\n".join(out))
