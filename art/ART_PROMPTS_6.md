# Prompts de ChatGPT: movimientos de todos los personajes

Estos prompts siguen la lista de `art/MOVESETS.md`. Cada prompt pide **una tira** (una sola imagen con varios cuadros en fila),
así ChatGPT mantiene el mismo personaje en todos los cuadros. Yo recorto la tira, alineo los cuadros por los pies y los pongo con
los nombres que usa el juego.

## Cómo usarlos

- **Un prompt por mensaje.** Guarda cada respuesta como PNG con el nombre indicado.
- **Adjunta siempre las imágenes que dice cada prompt** (están en `art/game/`). Son la referencia de estilo y tamaño.
- Las imágenes que me mandes a mitad de una respuesta mía no se guardan: mándalas en un mensaje nuevo.
- Si un cuadro sale mal (doble escudo, arma rota, cara distinta), pide: *"Fix frame 3 only, keep the others exactly the same."*
- Si ChatGPT pone fondo blanco o cuadros de colores, pide: *"Same image with a transparent background."*

**Qué es cada tira de héroe (5 cuadros):** los cuadros 1 a 4 son el camino desde la pose quieta hasta la pose clave
(20%, 40%, 65% y 85% del movimiento); el cuadro 5 es la pose clave. Así reemplazan los cuadros que hoy genera el juego
y que tienen errores. No hace falta cambiar código.

**Orden recomendado:** primero ataque, habilidad y herido de cada héroe (lo que más se ve); luego concentración y defensa;
luego caminar; al final los monstruos.

## Héroes

### Espadachín (`swordsman`)

Descripción para todos sus prompts: *a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star*.

#### Ataque básico

Guardar como `swordsman_attack_strip.png`. Adjuntar: `hero_swordsman_idle.png` y `hero_swordsman_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack: a diagonal sword slash forward, shield held at his side.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `swordsman_skill_strip.png`. Adjuntar: `hero_swordsman_idle.png` y `hero_swordsman_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Power Strike: a heavy overhead sword chop, shield kept at his side, with a bright flash on the blade.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo) — pose nueva

Guardar como `swordsman_focus_strip.png`. Adjuntar: `hero_swordsman_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star.
The first attached picture is the character standing idle.
Move: Rally: he raises the sword high and shouts, a warm golden glow of healing around him.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa — pose nueva

Guardar como `swordsman_guard_strip.png`. Adjuntar: `hero_swordsman_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star.
The first attached picture is the character standing idle.
Move: Defend: he crouches behind his raised shield, braced, sword pulled back.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `swordsman_hurt_strip.png`. Adjuntar: `hero_swordsman_idle.png` y `hero_swordsman_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `swordsman_walk_strip.png`. Adjuntar: `hero_swordsman_idle.png` y los 6 `walk_swordsman_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `swordsman_defeated.png`. Adjuntar: `hero_swordsman_idle.png` y `hero_swordsman_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a young swordsman with spiky brown hair, a blue scarf and short blue cape, steel plate armor, a longsword in his right hand and a round blue shield with a gold star.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Arquero (`archer`)

Descripción para todos sus prompts: *a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back*.

#### Ataque básico

Guardar como `archer_attack_strip.png`. Adjuntar: `hero_archer_idle.png` y `hero_archer_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack: he draws the bow fully and looses one arrow forward.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `archer_skill_strip.png`. Adjuntar: `hero_archer_idle.png` y `hero_archer_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Volley: he leans back and fires three arrows at once from the bow, arrows fanned out.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo) — pose nueva

Guardar como `archer_focus_strip.png`. Adjuntar: `hero_archer_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back.
The first attached picture is the character standing idle.
Move: Venom Arrow: a slow careful aim with a green, dripping poisoned arrow on the string.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa — pose nueva

Guardar como `archer_guard_strip.png`. Adjuntar: `hero_archer_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back.
The first attached picture is the character standing idle.
Move: Defend: he steps back, bow held across his body, cape pulled up to cover himself.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `archer_hurt_strip.png`. Adjuntar: `hero_archer_idle.png` y `hero_archer_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `archer_walk_strip.png`. Adjuntar: `hero_archer_idle.png` y los 6 `walk_archer_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `archer_defeated.png`. Adjuntar: `hero_archer_idle.png` y `hero_archer_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a young archer with blond hair under a green hood and green cape, brown leather armor, a wooden recurve bow and a quiver of arrows on the back.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Berserker (`berserker`)

Descripción para todos sus prompts: *a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe*.

#### Ataque básico

Guardar como `berserker_attack_strip.png`. Adjuntar: `hero_berserker_idle.png` y `hero_berserker_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack: a wide horizontal axe swing.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `berserker_skill_strip.png`. Adjuntar: `hero_berserker_idle.png` y `hero_berserker_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Frenzy: a furious overhead axe smash with red rage aura and cracks of red energy.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo) — pose nueva

Guardar como `berserker_focus_strip.png`. Adjuntar: `hero_berserker_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe.
The first attached picture is the character standing idle.
Move: War Cry: he plants the axe, leans forward and roars, red shockwave lines around his mouth.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa — pose nueva

Guardar como `berserker_guard_strip.png`. Adjuntar: `hero_berserker_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe.
The first attached picture is the character standing idle.
Move: Defend: he holds the axe haft across his chest with both hands, knees bent, braced.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `berserker_hurt_strip.png`. Adjuntar: `hero_berserker_idle.png` y `hero_berserker_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `berserker_walk_strip.png`. Adjuntar: `hero_berserker_idle.png` y los 6 `walk_berserker_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `berserker_defeated.png`. Adjuntar: `hero_berserker_idle.png` y `hero_berserker_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a stocky berserker with a big red beard, a horned iron helmet, a fur mantle, bare muscular arms, a red kilt and a huge double-bladed battle axe.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Maga (`mage`)

Descripción para todos sus prompts: *a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal*.

#### Ataque básico

Guardar como `mage_attack_strip.png`. Adjuntar: `hero_mage_idle.png` y `hero_mage_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack (Arcane Bolt): she thrusts the staff forward and a purple orb of light leaves the crystal.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `mage_skill_strip.png`. Adjuntar: `hero_mage_idle.png` y `hero_mage_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Fireball: both hands on the staff swung forward, a big fireball bursting from the crystal.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo) — pose nueva

Guardar como `mage_focus_strip.png`. Adjuntar: `hero_mage_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal.
The first attached picture is the character standing idle.
Move: Frost Lance: she points the staff forward, an icy blue spear of ice forming in front of it.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa — pose nueva

Guardar como `mage_guard_strip.png`. Adjuntar: `hero_mage_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal.
The first attached picture is the character standing idle.
Move: Defend: she holds the staff upright in front of her, a faint purple magic circle as a shield.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `mage_hurt_strip.png`. Adjuntar: `hero_mage_idle.png` y `hero_mage_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `mage_walk_strip.png`. Adjuntar: `hero_mage_idle.png` y los 6 `walk_mage_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `mage_defeated.png`. Adjuntar: `hero_mage_idle.png` y `hero_mage_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a young mage girl with long lavender hair, a purple wizard hat and robe with gold trim, and a wooden staff topped with a glowing purple crystal.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Pícaro (`rogue`)

Descripción para todos sus prompts: *a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand*.

#### Ataque básico

Guardar como `rogue_attack_strip.png`. Adjuntar: `hero_rogue_idle.png` y `hero_rogue_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack (Stab): a quick lunge stabbing forward with the right dagger.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `rogue_skill_strip.png`. Adjuntar: `hero_rogue_idle.png` y `hero_rogue_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Backstab: a low crouched lunge with both daggers crossing in an X slash.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo) — pose nueva

Guardar como `rogue_focus_strip.png`. Adjuntar: `hero_rogue_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand.
The first attached picture is the character standing idle.
Move: Smoke Bomb: he throws a small round bomb down, grey smoke puffing up around his legs.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa — pose nueva

Guardar como `rogue_guard_strip.png`. Adjuntar: `hero_rogue_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand.
The first attached picture is the character standing idle.
Move: Defend: he crouches low with both daggers crossed in front of his face.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `rogue_hurt_strip.png`. Adjuntar: `hero_rogue_idle.png` y `hero_rogue_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `rogue_walk_strip.png`. Adjuntar: `hero_rogue_idle.png` y los 6 `walk_rogue_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `rogue_defeated.png`. Adjuntar: `hero_rogue_idle.png` y `hero_rogue_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a rogue with white hair, a black hood, a teal scarf covering the lower face, dark leather and iron armor, and a dagger in each hand.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Paladina (`paladin`)

Descripción para todos sus prompts: *a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace*.

#### Ataque básico

Guardar como `paladin_attack_strip.png`. Adjuntar: `hero_paladin_idle.png` y `hero_paladin_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack: a forward swing of the mace, shield kept up.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `paladin_skill_strip.png`. Adjuntar: `hero_paladin_idle.png` y `hero_paladin_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Holy Smite: a heavy overhead mace smash wrapped in golden holy light.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo) — pose nueva

Guardar como `paladin_focus_strip.png`. Adjuntar: `hero_paladin_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace.
The first attached picture is the character standing idle.
Move: Divine Shield: she raises the sun shield high, a dome of golden light forming around her.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa — pose nueva

Guardar como `paladin_guard_strip.png`. Adjuntar: `hero_paladin_idle.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace.
The first attached picture is the character standing idle.
Move: Defend: she kneels slightly behind the raised sun shield, mace pulled back.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final, strongest pose of the move.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `paladin_hurt_strip.png`. Adjuntar: `hero_paladin_idle.png` y `hero_paladin_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `paladin_walk_strip.png`. Adjuntar: `hero_paladin_idle.png` y los 6 `walk_paladin_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `paladin_defeated.png`. Adjuntar: `hero_paladin_idle.png` y `hero_paladin_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a paladin woman with long blonde hair, a gold winged helmet, white and gold plate armor, a red cape, a round gold sun shield and a spiked morning-star mace.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Samurái (`samurai`)

Descripción para todos sus prompts: *a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana*.

#### Ataque básico

Guardar como `samurai_attack_strip.png`. Adjuntar: `hero_samurai_idle.png` y `hero_samurai_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack (Katana Cut): a fast horizontal katana slash.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `samurai_skill_strip.png`. Adjuntar: `hero_samurai_idle.png` y `hero_samurai_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Iaijutsu: a lightning-fast draw cut, body low and stretched forward, a white slash trail.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo)

Guardar como `samurai_focus_strip.png`. Adjuntar: `hero_samurai_idle.png` y `hero_samurai_focus.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Still Mind (focus pose): he stands calm with the katana sheathed at his hip, eyes closed, hand on the hilt, a soft white aura.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa

Guardar como `samurai_guard_strip.png`. Adjuntar: `hero_samurai_idle.png` y `hero_samurai_guard.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Defend: katana held vertical in front of him with both hands, ready to parry.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `samurai_hurt_strip.png`. Adjuntar: `hero_samurai_idle.png` y `hero_samurai_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `samurai_walk_strip.png`. Adjuntar: `hero_samurai_idle.png` y los 6 `walk_samurai_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `samurai_defeated.png`. Adjuntar: `hero_samurai_idle.png` y `hero_samurai_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a small samurai in red lacquered armor and a kabuto helmet with a gold crest, holding a katana.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Lancero (`lancer`)

Descripción para todos sus prompts: *a lancer knight in steel armor with a helmet with a green plume, holding a long spear*.

#### Ataque básico

Guardar como `lancer_attack_strip.png`. Adjuntar: `hero_lancer_idle.png` y `hero_lancer_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a lancer knight in steel armor with a helmet with a green plume, holding a long spear.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack (Thrust): a straight spear thrust forward.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `lancer_skill_strip.png`. Adjuntar: `hero_lancer_idle.png` y `hero_lancer_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a lancer knight in steel armor with a helmet with a green plume, holding a long spear.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Skewer: a deep lunge with the spear driven forward with both hands, front knee bent.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo)

Guardar como `lancer_focus_strip.png`. Adjuntar: `hero_lancer_idle.png` y `hero_lancer_focus.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a lancer knight in steel armor with a helmet with a green plume, holding a long spear.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Sweeping Lance (focus pose): a wide horizontal spear sweep, the spear held far out to the front.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa

Guardar como `lancer_guard_strip.png`. Adjuntar: `hero_lancer_idle.png` y `hero_lancer_guard.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a lancer knight in steel armor with a helmet with a green plume, holding a long spear.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Defend: spear held diagonally across the body, planted, braced.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `lancer_hurt_strip.png`. Adjuntar: `hero_lancer_idle.png` y `hero_lancer_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a lancer knight in steel armor with a helmet with a green plume, holding a long spear.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `lancer_walk_strip.png`. Adjuntar: `hero_lancer_idle.png` y los 6 `walk_lancer_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a lancer knight in steel armor with a helmet with a green plume, holding a long spear.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `lancer_defeated.png`. Adjuntar: `hero_lancer_idle.png` y `hero_lancer_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a lancer knight in steel armor with a helmet with a green plume, holding a long spear.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Espada rúnica (`spellblade`)

Descripción para todos sus prompts: *a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes*.

#### Ataque básico

Guardar como `spellblade_attack_strip.png`. Adjuntar: `hero_spellblade_idle.png` y `hero_spellblade_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack (Runic Cut): a diagonal slash with the rune sword.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `spellblade_skill_strip.png`. Adjuntar: `hero_spellblade_idle.png` y `hero_spellblade_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Arcane Edge: a powerful forward slash with the blade burning with bright blue arcane fire.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo)

Guardar como `spellblade_focus_strip.png`. Adjuntar: `hero_spellblade_idle.png` y `hero_spellblade_focus.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Runic Ward (focus pose): the sword held upright before the face, glowing blue runes circling him.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa

Guardar como `spellblade_guard_strip.png`. Adjuntar: `hero_spellblade_idle.png` y `hero_spellblade_guard.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Defend: sword held horizontally above the head, other hand raised, small rune shield.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `spellblade_hurt_strip.png`. Adjuntar: `hero_spellblade_idle.png` y `hero_spellblade_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `spellblade_walk_strip.png`. Adjuntar: `hero_spellblade_idle.png` y los 6 `walk_spellblade_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `spellblade_defeated.png`. Adjuntar: `hero_spellblade_idle.png` y `hero_spellblade_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a spellblade in a dark blue hooded cloak, with black hair, holding a sword whose blade glows with blue runes.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Artista marcial (`martial_artist`)

Descripción para todos sus prompts: *a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists*.

#### Ataque básico

Guardar como `martial_artist_attack_strip.png`. Adjuntar: `hero_martial_artist_idle.png` y `hero_martial_artist_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack (Fist Strike, Tiger stance): a straight forward punch, rear leg extended.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `martial_artist_skill_strip.png`. Adjuntar: `hero_martial_artist_idle.png` y `hero_martial_artist_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Palm Strike: an open-palm strike pushed forward with a burst of air at the palm.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo)

Guardar como `martial_artist_focus_strip.png`. Adjuntar: `hero_martial_artist_idle.png` y `hero_martial_artist_focus.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Flowing Counter (focus pose): a flowing defensive stance, one open hand forward, the other near the chest.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa

Guardar como `martial_artist_guard_strip.png`. Adjuntar: `hero_martial_artist_idle.png` y `hero_martial_artist_guard.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Defend (Crane stance): standing on one leg, the other knee raised, arms spread like wings.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `martial_artist_hurt_strip.png`. Adjuntar: `hero_martial_artist_idle.png` y `hero_martial_artist_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `martial_artist_walk_strip.png`. Adjuntar: `hero_martial_artist_idle.png` y los 6 `walk_martial_artist_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `martial_artist_defeated.png`. Adjuntar: `hero_martial_artist_idle.png` y `hero_martial_artist_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a martial artist with dark hair in a bun tied with a green ribbon, an orange-brown gi with a green belt, wrapped hands and bare fists.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Nigromante (`necromancer`)

Descripción para todos sus prompts: *a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff*.

#### Ataque básico

Guardar como `necromancer_attack_strip.png`. Adjuntar: `hero_necromancer_idle.png` y `hero_necromancer_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack (Grave Touch): he points the staff forward, a ghostly green-purple hand of energy reaching out.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `necromancer_skill_strip.png`. Adjuntar: `hero_necromancer_idle.png` y `hero_necromancer_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Raise Skeleton: he raises the staff high, green light and a few bones rising from the ground in front of him.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo)

Guardar como `necromancer_focus_strip.png`. Adjuntar: `hero_necromancer_idle.png` y `hero_necromancer_focus.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Bone Ward (focus pose): bones swirling around him forming a ring, staff held close to the chest.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa

Guardar como `necromancer_guard_strip.png`. Adjuntar: `hero_necromancer_idle.png` y `hero_necromancer_guard.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Defend: robe pulled across the body with one arm, staff held up.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `necromancer_hurt_strip.png`. Adjuntar: `hero_necromancer_idle.png` y `hero_necromancer_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `necromancer_walk_strip.png`. Adjuntar: `hero_necromancer_idle.png` y los 6 `walk_necromancer_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `necromancer_defeated.png`. Adjuntar: `hero_necromancer_idle.png` y `hero_necromancer_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a necromancer with white hair, a pale grey robe with bone ornaments, holding a thin dark staff.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Herrero rúnico (`runesmith`)

Descripción para todos sus prompts: *a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer*.

#### Ataque básico

Guardar como `runesmith_attack_strip.png`. Adjuntar: `hero_runesmith_idle.png` y `hero_runesmith_attack.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Basic attack (Forge Hammer): an overhead hammer blow downward.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Habilidad

Guardar como `runesmith_skill_strip.png`. Adjuntar: `hero_runesmith_idle.png` y `hero_runesmith_skill.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Rune Break: a massive two-handed hammer smash, runes on the hammer glowing orange and breaking into sparks.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Concentración (habilidad de apoyo)

Guardar como `runesmith_focus_strip.png`. Adjuntar: `hero_runesmith_idle.png` y `hero_runesmith_focus.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Mirror Sigil (focus pose): he draws a glowing round sigil in the air with his free hand, hammer at his side.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Defensa

Guardar como `runesmith_guard_strip.png`. Adjuntar: `hero_runesmith_idle.png` y `hero_runesmith_guard.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Defend: hammer held horizontally in front of him with both hands, braced.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `runesmith_hurt_strip.png`. Adjuntar: `hero_runesmith_idle.png` y `hero_runesmith_hurt.png`.

```
Make one wide image: a horizontal strip of 5 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer.
The first attached picture is the character standing idle; the second is the final pose of this move.
Move: Hurt: struck by an enemy on the right, knocked back a step to the LEFT, leaning back, face wincing, weapon lowered.
Frames 1-4 show the motion going from the idle stance toward the final pose: frame 1 just starting (wind-up), frame 2 halfway, frame 3 almost there, frame 4 right before the final pose. Each frame is one single clean drawing of the character, carrying exactly the same weapon (and shield, only if it has one) as in the idle picture, never doubled, no ghost copies, no motion blur.
Frame 5 is the final pose: match the second attached picture exactly.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caminar (ciclo de 12 cuadros)

Guardar como `runesmith_walk_strip.png`. Adjuntar: `hero_runesmith_idle.png` y los 6 `walk_runesmith_0..5.png`.

```
Make one wide image: a horizontal strip of 12 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer.
Move: a smooth walking cycle to the right, 12 frames that loop: contact, down, passing, up, then the same with the other leg. The attached walk frames are frames 1, 3, 5, 7, 9 and 11; draw the missing in-between frames 2, 4, 6, 8, 10 and 12 between them. Weapon carried the same way in every frame, one weapon only.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, three-quarter side view, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado (opcional, solo si rediseñas al personaje)

Guardar como `runesmith_defeated.png`. Adjuntar: `hero_runesmith_idle.png` y `hero_runesmith_defeated.png`.

```
Make one image of the same character, defeated: collapsed on the ground lying on the side, eyes closed, weapon dropped beside the hand, head on the LEFT side of the picture.
Character: a runesmith with curly red hair and beard braids, a leather apron over a brown tunic, holding a heavy rune war hammer.
Same character, same face, colours, outfit, weapon and proportions as the attached pictures, same pixel-art style. Full body, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

## Monstruos

Hoy el juego usa **una** pose por acción (`attack`, `special`, `hurt`, `defeated`). Las tiras de 3 cuadros
(preparación, golpe, recuperación) necesitan un cambio pequeño en el código, que hago cuando lleguen y tú lo apruebes.
Si prefieres no tocar código, pide solo el cuadro del medio de cada tira.

### Slime (`slime`)

Descripción: *a round green slime with angry eyes*.

#### Ataque

Guardar como `slime_attack_strip.png`. Adjuntar: `mon_slime.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a round green slime with angry eyes.
Move: it squishes down then lunges forward spitting a splash of acid.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `slime_special_strip.png`. Adjuntar: `mon_slime.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a round green slime with angry eyes.
Move: it it wobbles and shines while its body regrows, green bubbles rising.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `slime_hurt.png`. Adjuntar: `mon_slime.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a round green slime with angry eyes.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `slime_defeated_strip.png`. Adjuntar: `mon_slime.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a round green slime with angry eyes.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Murciélago (`bat`)

Descripción: *a purple cave bat with big wings*.

#### Ataque

Guardar como `bat_attack_strip.png`. Adjuntar: `mon_bat.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a purple cave bat with big wings.
Move: it dives forward with open jaws in a flurry of bites.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `bat_special_strip.png`. Adjuntar: `mon_bat.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a purple cave bat with big wings.
Move: it bites and drains blood, red droplets flowing into it.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `bat_hurt.png`. Adjuntar: `mon_bat.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a purple cave bat with big wings.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `bat_defeated_strip.png`. Adjuntar: `mon_bat.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a purple cave bat with big wings.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Esqueleto (`skeleton`)

Descripción: *a skeleton warrior with a short sword and a round shield*.

#### Ataque

Guardar como `skeleton_attack_strip.png`. Adjuntar: `mon_skeleton.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeleton warrior with a short sword and a round shield.
Move: it raises the sword and brings down a heavy blow.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `skeleton_special_strip.png`. Adjuntar: `mon_skeleton.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeleton warrior with a short sword and a round shield.
Move: it raises the bone shield, white bone shards forming a barrier.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `skeleton_hurt.png`. Adjuntar: `mon_skeleton.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a skeleton warrior with a short sword and a round shield.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `skeleton_defeated_strip.png`. Adjuntar: `mon_skeleton.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeleton warrior with a short sword and a round shield.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Lagarto (`lizard`)

Descripción: *a green lizardman in leather armor with claws*.

#### Ataque

Guardar como `lizard_attack_strip.png`. Adjuntar: `mon_lizard.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a green lizardman in leather armor with claws.
Move: it slashes forward with a flurry of claws.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `lizard_special_strip.png`. Adjuntar: `mon_lizard.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a green lizardman in leather armor with claws.
Move: it lunges with open jaws dripping green venom.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `lizard_hurt.png`. Adjuntar: `mon_lizard.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a green lizardman in leather armor with claws.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `lizard_defeated_strip.png`. Adjuntar: `mon_lizard.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a green lizardman in leather armor with claws.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Chamán goblin (`shaman`)

Descripción: *a goblin shaman in a red hood with a skull staff and purple magic*.

#### Ataque

Guardar como `shaman_attack_strip.png`. Adjuntar: `mon_shaman.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a goblin shaman in a red hood with a skull staff and purple magic.
Move: it swings the skull staff forward.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `shaman_special_strip.png`. Adjuntar: `mon_shaman.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a goblin shaman in a red hood with a skull staff and purple magic.
Move: it raises the skull staff, a purple hex symbol or green healing light glowing above it.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `shaman_hurt.png`. Adjuntar: `mon_shaman.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a goblin shaman in a red hood with a skull staff and purple magic.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `shaman_defeated_strip.png`. Adjuntar: `mon_shaman.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a goblin shaman in a red hood with a skull staff and purple magic.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Espectro (`wraith`)

Descripción: *a hooded dark blue wraith with glowing purple eyes and ghostly claws*.

#### Ataque

Guardar como `wraith_attack_strip.png`. Adjuntar: `mon_wraith.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a hooded dark blue wraith with glowing purple eyes and ghostly claws.
Move: it reaches forward with ghostly claws draining life (blue wisps).
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `wraith_special_strip.png`. Adjuntar: `mon_wraith.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a hooded dark blue wraith with glowing purple eyes and ghostly claws.
Move: it fades out, half transparent, body turning to mist.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `wraith_hurt.png`. Adjuntar: `mon_wraith.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a hooded dark blue wraith with glowing purple eyes and ghostly claws.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `wraith_defeated_strip.png`. Adjuntar: `mon_wraith.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a hooded dark blue wraith with glowing purple eyes and ghostly claws.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Ogro (`ogre`)

Descripción: *a big purple ogre with a spiked wooden club and a fur shoulder*.

#### Ataque

Guardar como `ogre_attack_strip.png`. Adjuntar: `mon_ogre.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big purple ogre with a spiked wooden club and a fur shoulder.
Move: it swings the club sideways.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `ogre_special_strip.png`. Adjuntar: `mon_ogre.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big purple ogre with a spiked wooden club and a fur shoulder.
Move: it lifts the club high over the head, ready for a huge smash.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `ogre_hurt.png`. Adjuntar: `mon_ogre.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a big purple ogre with a spiked wooden club and a fur shoulder.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `ogre_defeated_strip.png`. Adjuntar: `mon_ogre.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big purple ogre with a spiked wooden club and a fur shoulder.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Gólem de piedra (`golem`)

Descripción: *a grey stone golem with moss and a glowing blue rune on its chest*.

#### Ataque

Guardar como `golem_attack_strip.png`. Adjuntar: `mon_golem.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a grey stone golem with moss and a glowing blue rune on its chest.
Move: it punches forward with a huge stone fist.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `golem_special_strip.png`. Adjuntar: `mon_golem.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a grey stone golem with moss and a glowing blue rune on its chest.
Move: it slams both fists on the ground, rocks and dust flying (quake).
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `golem_hurt.png`. Adjuntar: `mon_golem.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a grey stone golem with moss and a glowing blue rune on its chest.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `golem_defeated_strip.png`. Adjuntar: `mon_golem.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a grey stone golem with moss and a glowing blue rune on its chest.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Dragón rojo (`dragon`)

Descripción: *a red dragon with wings and horns*.

#### Ataque

Guardar como `dragon_attack_strip.png`. Adjuntar: `mon_dragon.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a red dragon with wings and horns.
Move: it whips its tail in a wide sweep.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `dragon_special_strip.png`. Adjuntar: `mon_dragon.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a red dragon with wings and horns.
Move: it breathes a big cone of fire from its mouth.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `dragon_hurt.png`. Adjuntar: `mon_dragon.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a red dragon with wings and horns.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `dragon_defeated_strip.png`. Adjuntar: `mon_dragon.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a red dragon with wings and horns.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Demonio (`demon`)

Descripción: *a red winged demon with horns holding pink-purple fire in its hands*.

#### Ataque

Guardar como `demon_attack_strip.png`. Adjuntar: `mon_demon.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a red winged demon with horns holding pink-purple fire in its hands.
Move: it throws a bolt of hellfire forward.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `demon_special_strip.png`. Adjuntar: `mon_demon.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a red winged demon with horns holding pink-purple fire in its hands.
Move: it holds its hands together making a dark pact, a dark purple sigil glowing.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `demon_hurt.png`. Adjuntar: `mon_demon.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a red winged demon with horns holding pink-purple fire in its hands.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `demon_defeated_strip.png`. Adjuntar: `mon_demon.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a red winged demon with horns holding pink-purple fire in its hands.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Reina Demonio (`queen`)

Descripción: *the Demon Queen: a white-haired demon woman with horns, a crown and a dark purple and gold gown*.

#### Ataque

Guardar como `queen_attack_strip.png`. Adjuntar: `mon_queen.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: the Demon Queen: a white-haired demon woman with horns, a crown and a dark purple and gold gown.
Move: it throws dark purple hellfire forward with one hand.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `queen_special_strip.png`. Adjuntar: `mon_queen.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: the Demon Queen: a white-haired demon woman with horns, a crown and a dark purple and gold gown.
Move: it spreads her arms, a dark curse sigil and soul wisps flowing to her.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `queen_hurt.png`. Adjuntar: `mon_queen.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: the Demon Queen: a white-haired demon woman with horns, a crown and a dark purple and gold gown.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `queen_defeated_strip.png`. Adjuntar: `mon_queen.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: the Demon Queen: a white-haired demon woman with horns, a crown and a dark purple and gold gown.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Mímico (`mimic`)

Descripción: *a treasure chest mimic with teeth, a red gem and a long tongue*.

#### Ataque

Guardar como `mimic_attack_strip.png`. Adjuntar: `mon_mimic.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a treasure chest mimic with teeth, a red gem and a long tongue.
Move: it lunges forward chomping with its lid open wide.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `mimic_special_strip.png`. Adjuntar: `mon_mimic.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a treasure chest mimic with teeth, a red gem and a long tongue.
Move: it gnaws gold coins, coins spilling out of its mouth.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `mimic_hurt.png`. Adjuntar: `mon_mimic.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a treasure chest mimic with teeth, a red gem and a long tongue.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `mimic_defeated_strip.png`. Adjuntar: `mon_mimic.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a treasure chest mimic with teeth, a red gem and a long tongue.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Segundas formas (una imagen cada una)

#### Espectro: segunda forma

Guardar como `wraith_form2.png`. Adjuntar: `mon_wraith.png`.

```
Make one image of the same creature in its second form, phased out: half transparent, made of mist, eyes glowing brighter.
Creature: a hooded dark blue wraith.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Gólem: segunda forma

Guardar como `golem_form2.png`. Adjuntar: `mon_golem.png`.

```
Make one image of the same creature in its second form, hardened: covered in blue crystal armor, rune glowing bright.
Creature: a grey stone golem.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Dragón: segunda forma

Guardar como `dragon_form2.png`. Adjuntar: `mon_dragon.png`.

```
Make one image of the same creature in its second form, flying: wings spread wide, in the air, legs tucked.
Creature: a red dragon.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Reina Demonio: segunda forma

Guardar como `queen_form2.png`. Adjuntar: `mon_queen.png`.

```
Make one image of the same creature in its second form, enraged: red fiery aura, eyes glowing red, hair flowing up.
Creature: the Demon Queen.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

## Mini jefes

Hoy solo tienen la imagen quieta y usan las poses de su monstruo base. Estos prompts les dan sus propias poses.

### Rey Slime (`slime_king`)

Descripción: *a big golden slime king wearing a crown*.

#### Ataque

Guardar como `slime_king_attack_strip.png`. Adjuntar: `mon_slime_king.png` (y `mon_slime_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big golden slime king wearing a crown.
Move: it acid splash forward.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `slime_king_special_strip.png`. Adjuntar: `mon_slime_king.png` (y `mon_slime_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big golden slime king wearing a crown.
Move: it regrows, golden bubbles.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `slime_king_hurt.png`. Adjuntar: `mon_slime_king.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a big golden slime king wearing a crown.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `slime_king_defeated_strip.png`. Adjuntar: `mon_slime_king.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big golden slime king wearing a crown.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Señor de los Huesos (`bone_lord`)

Descripción: *a skeleton lord with a purple crown, a bone club and a big skull shield*.

#### Ataque

Guardar como `bone_lord_attack_strip.png`. Adjuntar: `mon_bone_lord.png` (y `mon_skeleton_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeleton lord with a purple crown, a bone club and a big skull shield.
Move: it heavy club blow.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `bone_lord_special_strip.png`. Adjuntar: `mon_bone_lord.png` (y `mon_skeleton_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeleton lord with a purple crown, a bone club and a big skull shield.
Move: it raises the skull shield, bone barrier.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `bone_lord_hurt.png`. Adjuntar: `mon_bone_lord.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a skeleton lord with a purple crown, a bone club and a big skull shield.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `bone_lord_defeated_strip.png`. Adjuntar: `mon_bone_lord.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeleton lord with a purple crown, a bone club and a big skull shield.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Matriarca del Pantano (`swamp_matriarch`)

Descripción: *a big swamp lizard matriarch with a spiky frill*.

#### Ataque

Guardar como `swamp_matriarch_attack_strip.png`. Adjuntar: `mon_swamp_matriarch.png` (y `mon_lizard_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big swamp lizard matriarch with a spiky frill.
Move: it claw flurry.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `swamp_matriarch_special_strip.png`. Adjuntar: `mon_swamp_matriarch.png` (y `mon_lizard_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big swamp lizard matriarch with a spiky frill.
Move: it venom bite with dripping green poison.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `swamp_matriarch_hurt.png`. Adjuntar: `mon_swamp_matriarch.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a big swamp lizard matriarch with a spiky frill.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `swamp_matriarch_defeated_strip.png`. Adjuntar: `mon_swamp_matriarch.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big swamp lizard matriarch with a spiky frill.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Liche (`lich`)

Descripción: *a skeletal lich in purple robes with purple fire in both hands*.

#### Ataque

Guardar como `lich_attack_strip.png`. Adjuntar: `mon_lich.png` (y `mon_wraith_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeletal lich in purple robes with purple fire in both hands.
Move: it life-draining purple claw.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `lich_special_strip.png`. Adjuntar: `mon_lich.png` (y `mon_wraith_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeletal lich in purple robes with purple fire in both hands.
Move: it fades into transparent purple mist.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `lich_hurt.png`. Adjuntar: `mon_lich.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a skeletal lich in purple robes with purple fire in both hands.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `lich_defeated_strip.png`. Adjuntar: `mon_lich.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a skeletal lich in purple robes with purple fire in both hands.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Jefe Ogro (`ogre_chief`)

Descripción: *an orange ogre chief with a spiked club, horned helmet and bone necklace*.

#### Ataque

Guardar como `ogre_chief_attack_strip.png`. Adjuntar: `mon_ogre_chief.png` (y `mon_ogre_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: an orange ogre chief with a spiked club, horned helmet and bone necklace.
Move: it huge club smash.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `ogre_chief_special_strip.png`. Adjuntar: `mon_ogre_chief.png` (y `mon_ogre_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: an orange ogre chief with a spiked club, horned helmet and bone necklace.
Move: it raises the club for a telegraphed giant smash.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `ogre_chief_hurt.png`. Adjuntar: `mon_ogre_chief.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: an orange ogre chief with a spiked club, horned helmet and bone necklace.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `ogre_chief_defeated_strip.png`. Adjuntar: `mon_ogre_chief.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: an orange ogre chief with a spiked club, horned helmet and bone necklace.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Titán de la Forja (`forge_titan`)

Descripción: *a bronze forge titan of metal plates with glowing orange furnace cracks and smoking chimney*.

#### Ataque

Guardar como `forge_titan_attack_strip.png`. Adjuntar: `mon_forge_titan.png` (y `mon_golem_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a bronze forge titan of metal plates with glowing orange furnace cracks and smoking chimney.
Move: it heavy metal punch.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `forge_titan_special_strip.png`. Adjuntar: `mon_forge_titan.png` (y `mon_golem_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a bronze forge titan of metal plates with glowing orange furnace cracks and smoking chimney.
Move: it slams the ground, lava sparks (quake).
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `forge_titan_hurt.png`. Adjuntar: `mon_forge_titan.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a bronze forge titan of metal plates with glowing orange furnace cracks and smoking chimney.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `forge_titan_defeated_strip.png`. Adjuntar: `mon_forge_titan.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a bronze forge titan of metal plates with glowing orange furnace cracks and smoking chimney.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

### Señor del Abismo (`pit_lord`)

Descripción: *a big red pit lord demon with horns, wings and orange fire whips*.

#### Ataque

Guardar como `pit_lord_attack_strip.png`. Adjuntar: `mon_pit_lord.png` (y `mon_demon_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big red pit lord demon with horns, wings and orange fire whips.
Move: it throws dark hellfire.
Frame 1: wind-up, body pulled back. Frame 2: the hit, body stretched toward the left at full power. Frame 3: recovery, coming back to its normal stance.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial

Guardar como `pit_lord_special_strip.png`. Adjuntar: `mon_pit_lord.png` (y `mon_demon_attack.png` como guía de movimiento).

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big red pit lord demon with horns, wings and orange fire whips.
Move: it raises a ring of dark hellfire.
Frame 1: charging up. Frame 2: releasing the power at full strength. Frame 3: the magic or effect ALONE, without the creature, so it can be shown on its own.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Herido

Guardar como `pit_lord_hurt.png`. Adjuntar: `mon_pit_lord.png`.

```
Make one image of the same creature, hurt: struck from the left, recoiling to the RIGHT, eyes squeezed shut, body bent.
Creature: a big red pit lord demon with horns, wings and orange fire whips.
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Derrotado

Guardar como `pit_lord_defeated_strip.png`. Adjuntar: `mon_pit_lord.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Creature: a big red pit lord demon with horns, wings and orange fire whips.
Frame 1: staggering, about to fall. Frame 2: falling. Frame 3: lying defeated on the ground, eyes closed (or crumbled / melted if it is a slime, golem or ghost).
Same creature, same colours, details and proportions as the attached picture, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

## Rey Demonio y jefes nuevos

Ya están en `art/ART_PROMPTS_5.md` (Rey Demonio, Señor Vampiro, Brujo goblin y Rey Mímico).
