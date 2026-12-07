# Prompts de ChatGPT: jefes nuevos

Mismo método que `art/ART_PROMPTS_6.md`: cada prompt pide **una tira**, una sola imagen con varios cuadros en fila. Uno por mensaje. Adjunta las imágenes que dice cada prompt (están en `art/source/bosses/`). Si un cuadro sale mal, pide: *"Fix frame 2 only, keep the others exactly the same."*

En las tiras de ataque y especial, el cuadro del medio es la pose que ya tienes: así el personaje no cambia.

## Rey Demonio

Descripción: *the Demon King: a purple-skinned demon king with tall curved purple horns, a gold crown with a ruby, dark plum armor with angular gold trim and ruby gems, a crimson and magenta cape with gold edges, and a long greatsword with a red glowing blade*.

#### Quieto (ciclo de 4 cuadros)

Guardar como `demon_king_idle_strip.png`. Adjuntar: `01_Rey_Demonio/01_Rey_Demonio_Espera.png`.

```
Make one wide image: a horizontal strip of 4 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Demon King: a purple-skinned demon king with tall curved purple horns, a gold crown with a ruby, dark plum armor with angular gold trim and ruby gems, a crimson and magenta cape with gold edges, and a long greatsword with a red glowing blade.
Move: a calm breathing loop; the character stands tall with both hands resting on the hilt of the greatsword planted point-down, cape moving slightly. Frame 1 matches the attached picture exactly; frames 2-4 show tiny changes (chest up, cape or feathers moving, back down) so the 4 frames loop smoothly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Ataque: Tajo del Abismo

Guardar como `demon_king_attack_strip.png`. Adjuntar: `01_Rey_Demonio/01_Rey_Demonio_Espera.png` y `01_Rey_Demonio/02_Rey_Demonio_Ataque_v2.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Demon King: a purple-skinned demon king with tall curved purple horns, a gold crown with a ruby, dark plum armor with angular gold trim and ruby gems, a crimson and magenta cape with gold edges, and a long greatsword with a red glowing blade.
The first attached picture is the idle stance; the second is the moment of impact.
Move: the character raises the greatsword high over his head with both hands (this is the warning pose), then brings it down in a huge downward slash.
Frame 1: wind-up, body pulled back, getting ready. Frame 2: the impact, matching the second attached picture exactly. Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial: Corona de Ruina

Guardar como `demon_king_special_strip.png`. Adjuntar: `01_Rey_Demonio/01_Rey_Demonio_Espera.png` y `01_Rey_Demonio/03_Rey_Demonio_Corona.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Demon King: a purple-skinned demon king with tall curved purple horns, a gold crown with a ruby, dark plum armor with angular gold trim and ruby gems, a crimson and magenta cape with gold edges, and a long greatsword with a red glowing blade.
The first attached picture is the idle stance; the second is the special move at full power.
Move: the character plants the greatsword point-down into the ground with both hands; a ring of crimson-magenta dark fire bursts up around him.
Frame 1: charging up, power starting to gather. Frame 2: full power, matching the second attached picture exactly (without big effects). Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Efecto solo: Corona de Ruina

Guardar como `demon_king_special_fx.png`. Adjuntar: `01_Rey_Demonio/03_Rey_Demonio_Corona.png`.

```
Make one image of the special effect alone: a ring of crimson-magenta dark fire bursting up from the ground, seen from the side, wide and flat.
This effect goes with the Demon King: a purple-skinned demon king with tall curved purple horns, a gold crown with a ruby, dark plum armor with angular gold trim and ruby gems, a crimson and magenta cape with gold edges, and a long greatsword with a red glowing blade.
Only the effect, no character. Same pixel-art style and colours as the attached pictures. Transparent background, no text, no frame.
```

#### Derrotado (3 cuadros)

Guardar como `demon_king_defeated_strip.png`. Adjuntar: `01_Rey_Demonio/04_Rey_Demonio_Herido.png` y `01_Rey_Demonio/05_Rey_Demonio_Derrotado.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Demon King: a purple-skinned demon king with tall curved purple horns, a gold crown with a ruby, dark plum armor with angular gold trim and ruby gems, a crimson and magenta cape with gold edges, and a long greatsword with a red glowing blade.
The first attached picture is the hurt pose; the second is lying defeated.
Frame 1: staggering after the last hit, about to fall. Frame 2: falling down. Frame 3: lying defeated on the ground, matching the second attached picture exactly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Aviso del tajo (espada en alto)

Guardar como `demon_king_warning.png`. Adjuntar: `01_Rey_Demonio/01_Rey_Demonio_Espera.png` y `01_Rey_Demonio/02_Rey_Demonio_Ataque_v2.png`.

```
Make one image of the same character: the character holds the greatsword raised high over his head with both hands, ready to strike, eyes glowing red, cape blowing back.
Character: the Demon King: a purple-skinned demon king with tall curved purple horns, a gold crown with a ruby, dark plum armor with angular gold trim and ruby gems, a crimson and magenta cape with gold edges, and a long greatsword with a red glowing blade.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

## Señor Vampiro

Descripción: *the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier*.

#### Quieto (ciclo de 4 cuadros)

Guardar como `vampire_lord_idle_strip.png`. Adjuntar: `02_Senor_Vampiro/01_Senor_Vampiro_Espera.png`.

```
Make one wide image: a horizontal strip of 4 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier.
Move: a calm breathing loop; the character stands upright and elegant, rapier held low in one hand, the other hand at his chest. Frame 1 matches the attached picture exactly; frames 2-4 show tiny changes (chest up, cape or feathers moving, back down) so the 4 frames loop smoothly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Ataque: Estocada Carmesí

Guardar como `vampire_lord_attack_strip.png`. Adjuntar: `02_Senor_Vampiro/01_Senor_Vampiro_Espera.png` y `02_Senor_Vampiro/02_Senor_Vampiro_Ataque_v2.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier.
The first attached picture is the idle stance; the second is the moment of impact.
Move: the character pulls the rapier back, then lunges forward in a long straight thrust, body low and stretched.
Frame 1: wind-up, body pulled back, getting ready. Frame 2: the impact, matching the second attached picture exactly. Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial: Festín de Sangre

Guardar como `vampire_lord_special_strip.png`. Adjuntar: `02_Senor_Vampiro/01_Senor_Vampiro_Espera.png` y `02_Senor_Vampiro/03_Vampiro_Festin.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier.
The first attached picture is the idle stance; the second is the special move at full power.
Move: the character reaches out with his free open hand; a stream of red blood droplets flows from the enemy into his palm.
Frame 1: charging up, power starting to gather. Frame 2: full power, matching the second attached picture exactly (without big effects). Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Efecto solo: Festín de Sangre

Guardar como `vampire_lord_special_fx.png`. Adjuntar: `02_Senor_Vampiro/03_Vampiro_Festin.png`.

```
Make one image of the special effect alone: a curved stream of red blood droplets flowing from left to right, ending in a small swirl on the right.
This effect goes with the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier.
Only the effect, no character. Same pixel-art style and colours as the attached pictures. Transparent background, no text, no frame.
```

#### Derrotado (3 cuadros)

Guardar como `vampire_lord_defeated_strip.png`. Adjuntar: `02_Senor_Vampiro/04_Senor_Vampiro_Herido.png` y `02_Senor_Vampiro/05_Senor_Vampiro_Derrotado.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier.
The first attached picture is the hurt pose; the second is lying defeated.
Frame 1: staggering after the last hit, about to fall. Frame 2: falling down. Frame 3: lying defeated on the ground, matching the second attached picture exactly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Sombra del Filo activa

Guardar como `vampire_lord_shadow.png`. Adjuntar: `02_Senor_Vampiro/01_Senor_Vampiro_Espera.png` y `02_Senor_Vampiro/02_Senor_Vampiro_Ataque_v2.png`.

```
Make one image of the same character: the character stands in his idle pose wrapped in a thin dark purple shadow aura, his outline doubled by a faint shadow silhouette, eyes glowing red.
Character: the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Crítico esquivado

Guardar como `vampire_lord_dodge.png`. Adjuntar: `02_Senor_Vampiro/01_Senor_Vampiro_Espera.png` y `02_Senor_Vampiro/02_Senor_Vampiro_Ataque_v2.png`.

```
Make one image of the same character: the character sidesteps to the RIGHT with a smirk, body turning into dark mist at the edges, cape swirling, rapier still in hand.
Character: the Vampire Lord: a pale vampire noble with swept-back white hair, pointed ears and red eyes, a crimson tailcoat with gold buttons, a white cravat, a black and red cape, and a thin rapier.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

## Gran Chamán Goblin

Descripción: *the Great Goblin Shaman: a green goblin wearing a bone skull mask and a headdress of huge dark purple feathers and bones, a ragged cloak of teal, orange and red feathers and leaves, and a tall bone totem staff with a green eye gem*.

#### Quieto (ciclo de 4 cuadros)

Guardar como `goblin_elder_idle_strip.png`. Adjuntar: `03_Chaman_Goblin/01_Chaman_Goblin_Espera.png`.

```
Make one wide image: a horizontal strip of 4 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Great Goblin Shaman: a green goblin wearing a bone skull mask and a headdress of huge dark purple feathers and bones, a ragged cloak of teal, orange and red feathers and leaves, and a tall bone totem staff with a green eye gem.
Move: a calm breathing loop; the character stands hunched holding the tall totem staff upright beside him, feathers moving slightly. Frame 1 matches the attached picture exactly; frames 2-4 show tiny changes (chest up, cape or feathers moving, back down) so the 4 frames loop smoothly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Ataque: Golpe de Tótem

Guardar como `goblin_elder_attack_strip.png`. Adjuntar: `03_Chaman_Goblin/01_Chaman_Goblin_Espera.png` y `03_Chaman_Goblin/02_Chaman_Goblin_Ataque_v2.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Great Goblin Shaman: a green goblin wearing a bone skull mask and a headdress of huge dark purple feathers and bones, a ragged cloak of teal, orange and red feathers and leaves, and a tall bone totem staff with a green eye gem.
The first attached picture is the idle stance; the second is the moment of impact.
Move: the character swings the totem staff overhead and smashes its head down toward the ground in front of him.
Frame 1: wind-up, body pulled back, getting ready. Frame 2: the impact, matching the second attached picture exactly. Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial: Tótem del Mal de Ojo

Guardar como `goblin_elder_special_strip.png`. Adjuntar: `03_Chaman_Goblin/01_Chaman_Goblin_Espera.png` y `03_Chaman_Goblin/03_Chaman_Mal_de_Ojo.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Great Goblin Shaman: a green goblin wearing a bone skull mask and a headdress of huge dark purple feathers and bones, a ragged cloak of teal, orange and red feathers and leaves, and a tall bone totem staff with a green eye gem.
The first attached picture is the idle stance; the second is the special move at full power.
Move: the character raises the totem staff high; the green eye gem on top opens and glows, casting a green evil-eye light.
Frame 1: charging up, power starting to gather. Frame 2: full power, matching the second attached picture exactly (without big effects). Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Efecto solo: Tótem del Mal de Ojo

Guardar como `goblin_elder_special_fx.png`. Adjuntar: `03_Chaman_Goblin/03_Chaman_Mal_de_Ojo.png`.

```
Make one image of the special effect alone: a glowing green evil eye symbol with thin rays, floating, round.
This effect goes with the Great Goblin Shaman: a green goblin wearing a bone skull mask and a headdress of huge dark purple feathers and bones, a ragged cloak of teal, orange and red feathers and leaves, and a tall bone totem staff with a green eye gem.
Only the effect, no character. Same pixel-art style and colours as the attached pictures. Transparent background, no text, no frame.
```

#### Derrotado (3 cuadros)

Guardar como `goblin_elder_defeated_strip.png`. Adjuntar: `03_Chaman_Goblin/04_Chaman_Goblin_Herido.png` y `03_Chaman_Goblin/05_Chaman_Goblin_Derrotado.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Great Goblin Shaman: a green goblin wearing a bone skull mask and a headdress of huge dark purple feathers and bones, a ragged cloak of teal, orange and red feathers and leaves, and a tall bone totem staff with a green eye gem.
The first attached picture is the hurt pose; the second is lying defeated.
Frame 1: staggering after the last hit, about to fall. Frame 2: falling down. Frame 3: lying defeated on the ground, matching the second attached picture exactly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

## Rey Mímico

Descripción: *the Mimic King: a large dark wooden treasure chest monster with a stepped gold-trimmed lid, an orange diamond gem on top, a violet lock plate, sharp teeth, a purple tongue, yellow eyes glowing inside, and four stubby clawed legs*.

#### Quieto (ciclo de 4 cuadros)

Guardar como `mimic_king_idle_strip.png`. Adjuntar: `04_Rey_Mimico/01_Rey_Mimico_Espera.png`.

```
Make one wide image: a horizontal strip of 4 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Mimic King: a large dark wooden treasure chest monster with a stepped gold-trimmed lid, an orange diamond gem on top, a violet lock plate, sharp teeth, a purple tongue, yellow eyes glowing inside, and four stubby clawed legs.
Move: a calm breathing loop; the character crouches on its four legs, lid slightly open showing teeth and yellow eyes. Frame 1 matches the attached picture exactly; frames 2-4 show tiny changes (chest up, cape or feathers moving, back down) so the 4 frames loop smoothly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Ataque: Mordida del Cofre

Guardar como `mimic_king_attack_strip.png`. Adjuntar: `04_Rey_Mimico/01_Rey_Mimico_Espera.png` y `04_Rey_Mimico/02_Rey_Mimico_Ataque_v2.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Mimic King: a large dark wooden treasure chest monster with a stepped gold-trimmed lid, an orange diamond gem on top, a violet lock plate, sharp teeth, a purple tongue, yellow eyes glowing inside, and four stubby clawed legs.
The first attached picture is the idle stance; the second is the moment of impact.
Move: the character opens the lid very wide as a warning, lunges forward, and snaps the lid shut on contact.
Frame 1: wind-up, body pulled back, getting ready. Frame 2: the impact, matching the second attached picture exactly. Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial: Caparazón Dorado

Guardar como `mimic_king_special_strip.png`. Adjuntar: `04_Rey_Mimico/01_Rey_Mimico_Espera.png` y `04_Rey_Mimico/03_Mimico_Caparazon.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Mimic King: a large dark wooden treasure chest monster with a stepped gold-trimmed lid, an orange diamond gem on top, a violet lock plate, sharp teeth, a purple tongue, yellow eyes glowing inside, and four stubby clawed legs.
The first attached picture is the idle stance; the second is the special move at full power.
Move: the character slams the lid shut and locks it; its gold trim glows and a golden shell of light covers the chest.
Frame 1: charging up, power starting to gather. Frame 2: full power, matching the second attached picture exactly (without big effects). Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Efecto solo: Caparazón Dorado

Guardar como `mimic_king_special_fx.png`. Adjuntar: `04_Rey_Mimico/03_Mimico_Caparazon.png`.

```
Make one image of the special effect alone: a golden dome-shaped shell of light with small sparkles, empty inside.
This effect goes with the Mimic King: a large dark wooden treasure chest monster with a stepped gold-trimmed lid, an orange diamond gem on top, a violet lock plate, sharp teeth, a purple tongue, yellow eyes glowing inside, and four stubby clawed legs.
Only the effect, no character. Same pixel-art style and colours as the attached pictures. Transparent background, no text, no frame.
```

#### Derrotado (3 cuadros)

Guardar como `mimic_king_defeated_strip.png`. Adjuntar: `04_Rey_Mimico/04_Rey_Mimico_Herido.png` y `04_Rey_Mimico/05_Rey_Mimico_Derrotado.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Mimic King: a large dark wooden treasure chest monster with a stepped gold-trimmed lid, an orange diamond gem on top, a violet lock plate, sharp teeth, a purple tongue, yellow eyes glowing inside, and four stubby clawed legs.
The first attached picture is the hurt pose; the second is lying defeated.
Frame 1: staggering after the last hit, about to fall. Frame 2: falling down. Frame 3: lying defeated on the ground, matching the second attached picture exactly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Caparazón activo

Guardar como `mimic_king_shell.png`. Adjuntar: `04_Rey_Mimico/01_Rey_Mimico_Espera.png` y `04_Rey_Mimico/02_Rey_Mimico_Ataque_v2.png`.

```
Make one image of the same character: the character crouches with the lid locked shut, gold trim glowing softly, a faint golden shine over the chest.
Character: the Mimic King: a large dark wooden treasure chest monster with a stepped gold-trimmed lid, an orange diamond gem on top, a violet lock plate, sharp teeth, a purple tongue, yellow eyes glowing inside, and four stubby clawed legs.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing LEFT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

## Dragón Rojo · Fase Magma

Descripción: *the Red Dragon in its Magma phase: a red dragon covered in dark volcanic armor plates with glowing orange lava cracks, gold horns and spikes, a cream belly and big red wings*.

#### Quieto (ciclo de 4 cuadros)

Guardar como `dragon_magma_idle_strip.png`. Adjuntar: `05_Dragon_Magma/01_Dragon_Rojo_Fase_Magma.png`.

```
Make one wide image: a horizontal strip of 4 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Red Dragon in its Magma phase: a red dragon covered in dark volcanic armor plates with glowing orange lava cracks, gold horns and spikes, a cream belly and big red wings.
Move: a calm breathing loop; the character stands on four legs with wings half open, lava cracks pulsing. Frame 1 matches the attached picture exactly; frames 2-4 show tiny changes (chest up, cape or feathers moving, back down) so the 4 frames loop smoothly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Ataque: Barrenazo de Escoria

Guardar como `dragon_magma_attack_strip.png`. Adjuntar: `05_Dragon_Magma/01_Dragon_Rojo_Fase_Magma.png` y `05_Dragon_Magma/02_Dragon_Barrenazo.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Red Dragon in its Magma phase: a red dragon covered in dark volcanic armor plates with glowing orange lava cracks, gold horns and spikes, a cream belly and big red wings.
The first attached picture is the idle stance; the second is the moment of impact.
Move: the character coils its body and whips its heavy tail in a wide sweep along the ground, throwing hot slag.
Frame 1: wind-up, body pulled back, getting ready. Frame 2: the impact, matching the second attached picture exactly. Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Especial: Aliento de Magma

Guardar como `dragon_magma_special_strip.png`. Adjuntar: `05_Dragon_Magma/01_Dragon_Rojo_Fase_Magma.png` y `05_Dragon_Magma/03_Dragon_Aliento.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Red Dragon in its Magma phase: a red dragon covered in dark volcanic armor plates with glowing orange lava cracks, gold horns and spikes, a cream belly and big red wings.
The first attached picture is the idle stance; the second is the special move at full power.
Move: the character rears back and inhales, chest glowing, then breathes a stream of molten magma fire forward.
Frame 1: charging up, power starting to gather. Frame 2: full power, matching the second attached picture exactly (without big effects). Frame 3: recovery, coming back toward the idle stance.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Efecto solo: Aliento de Magma

Guardar como `dragon_magma_special_fx.png`. Adjuntar: `05_Dragon_Magma/03_Dragon_Aliento.png`.

```
Make one image of the special effect alone: a long stream of molten magma fire, orange and red with black slag bits, wide at the end.
This effect goes with the Red Dragon in its Magma phase: a red dragon covered in dark volcanic armor plates with glowing orange lava cracks, gold horns and spikes, a cream belly and big red wings.
Only the effect, no character. Same pixel-art style and colours as the attached pictures. Transparent background, no text, no frame.
```

#### Derrotado (3 cuadros)

Guardar como `dragon_magma_defeated_strip.png`. Adjuntar: `05_Dragon_Magma/04_Dragon_Magma_Herido.png` y `05_Dragon_Magma/05_Dragon_Magma_Derrotado.png`.

```
Make one wide image: a horizontal strip of 3 frames of the same character, left to right, evenly spaced, all the same size, feet on the same baseline, with clear empty space between frames so they never touch.
Character: the Red Dragon in its Magma phase: a red dragon covered in dark volcanic armor plates with glowing orange lava cracks, gold horns and spikes, a cream belly and big red wings.
The first attached picture is the hurt pose; the second is lying defeated.
Frame 1: staggering after the last hit, about to fall. Frame 2: falling down. Frame 3: lying defeated on the ground, matching the second attached picture exactly.
Each frame is one single clean drawing of the character, no ghost copies, no motion blur.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```

#### Transformación (de forma normal a Magma)

Guardar como `dragon_magma_transform.png`. Adjuntar: `05_Dragon_Magma/01_Dragon_Rojo_Fase_Magma.png` y `05_Dragon_Magma/02_Dragon_Barrenazo.png`.

```
Make one image of the same character: the character roars with wings spread wide as its red scales crack open and glowing lava bursts through, dark volcanic plates forming on its body.
Character: the Red Dragon in its Magma phase: a red dragon covered in dark volcanic armor plates with glowing orange lava cracks, gold horns and spikes, a cream belly and big red wings.
Same character, same colours, details and proportions as the attached pictures, same pixel-art style. Full body, facing RIGHT, nothing cut off. Transparent background, no ground, no shadow, no text, no frame, no numbers.
```
