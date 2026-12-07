# Dungeon of the Demon Queen: movimientos de todos los personajes

Esta lista sirve para rediseñar cada personaje y sus movimientos. También dice qué cuadros
(frames) hace hoy el juego solo y cuáles habría que dibujar a mano para reemplazarlos.

## 1. Cómo funciona hoy

### Héroes (12 clases)

| Imagen | Nombre en el juego | Cuántas | ¿Quién la hace? |
|---|---|---|---|
| Quieto (respira) | `hero_<clase>_idle` | 1 | Pintada. La respiración la hace el código. |
| Caminar | `walk_<clase>_0..5` | 6 | Pintadas |
| Pasos intermedios al caminar | `step_<clase>_0..5` | 6 | **Las hace el juego** (mezcla de los pasos pintados) |
| Ataque | `hero_<clase>_attack` | 1 | Pintada (pose de golpe) |
| Habilidad | `hero_<clase>_skill` | 1 | Pintada |
| Herido | `hero_<clase>_hurt` | 1 | Pintada |
| Concentración (habilidades de apoyo) | `hero_<clase>_focus` | 1 | Pintada, **solo 6 clases** |
| Defensa (botón Defender) | `hero_<clase>_guard` | 1 | Pintada, **solo 6 clases** |
| Derrotado | `hero_<clase>_defeated` | 1 | Pintada |
| Cuadros entre quieto y cada pose | `pose_<clase>_<pose>_0..3` | 4 por pose | **Los hace el juego** (deforma el dibujo) |

- Los cuadros intermedios se muestran al 20%, 40%, 65% y 85% del camino entre "quieto" y la pose.
  Si se dibujan a mano con los mismos nombres, el juego los usa **sin cambiar código**.
- Las clases **sin** concentración ni defensa (Espadachín, Arquero, Berserker, Mago, Pícaro, Paladín)
  usan la imagen de habilidad o la de quieto en su lugar. Conviene dibujárselas en el rediseño.
- Los errores que viste (escudos dobles, escudo roto, cara del lancero) vienen de los cuadros que el juego
  genera. Dibujarlos a mano los arregla.

### Monstruos (12 + 7 mini jefes + Reina)

| Imagen | Nombre | ¿Quién la hace? |
|---|---|---|
| Quieto | `mon_<tipo>` | Pintada. Respirar, flotar o rebotar lo hace el código. |
| Ataque | `mon_<tipo>_attack` | Pintada |
| Especial | `mon_<tipo>_special` | Pintada |
| Herido | `mon_<tipo>_hurt` | Pintada |
| Derrotado | `mon_<tipo>_defeated` | Pintada |

- No hay cuadros intermedios. El paso de una pose a otra lo hace el código (movimiento y estiramiento).
- Los **mini jefes** solo tienen la imagen de quieto. Usan las poses de su monstruo base.
- Las **segundas formas** las hace el código con color: Espectro transparente, Gólem endurecido (azul),
  Dragón volando (elevado), Reina furiosa (aura roja). Se pueden pintar como imágenes propias.
- El **Rey Demonio** todavía es la Reina pintada de azul (prompts en `art/ART_PROMPTS_5.md`).

### Reglas de entrega (las mismas de siempre)
- PNG con **fondo transparente**, sin texto, sin marco, sin suelo ni sombra.
- **Héroes mirando a la DERECHA. Monstruos mirando a la IZQUIERDA.**
- Mismo tamaño y proporciones que la imagen actual, con los pies a la misma altura en todos los cuadros.
- Un personaje por imagen, cuerpo completo, nada cortado.

## 2. Héroes

Tipos de movimiento del código: **Corte** (balanceo de arma), **Golpe fuerte**, **Disparo**,
**Hechizo**, **Estocada**, **Bloqueo/Apoyo**, **Herido**.

| Clase | Ataque básico | Habilidad 1 | Habilidad 2 | Defender |
|---|---|---|---|---|
| Espadachín (Swordsman) | Attack: corte de espada | Power Strike: golpe fuerte, aturde. Imagen: habilidad | Rally: se cura y se anima (hechizo). Imagen: habilidad | Bloquea con escudo. Imagen: defensa (falta) |
| Arquero (Archer) | Attack: disparo de flecha | Volley: 3 flechas (disparo). Imagen: habilidad | Venom Arrow: flecha venenosa (disparo). Imagen: habilidad | Defensa (falta) |
| Berserker | Attack: hachazo | Frenzy: golpe fuerte, pierde vida. Imagen: habilidad | War Cry: grito de guerra (apoyo). Imagen: concentración (falta) | Defensa (falta) |
| Mago (Mage) | Arcane Bolt: hechizo, proyectil orbe | Fireball: bola de fuego (hechizo). Imagen: habilidad | Frost Lance: lanza de hielo (hechizo). Imagen: habilidad | Defensa (falta) |
| Pícaro (Rogue) | Stab: puñalada | Backstab: estocada por la espalda. Imagen: habilidad | Smoke Bomb: bomba de humo (apoyo). Imagen: concentración (falta) | Defensa (falta) |
| Paladín (Paladin) | Attack: maza/espada sagrada | Holy Smite: golpe fuerte sagrado. Imagen: habilidad | Divine Shield: escudo de luz (hechizo). Imagen: habilidad | Defensa (falta) |
| Samurái (Samurai) | Katana Cut: corte | Iaijutsu: corte rápido desenvainando. Imagen: habilidad | Still Mind: meditación, barrera (apoyo). Imagen: concentración | Defensa |
| Lancero (Lancer) | Thrust: estocada con lanza | Skewer: estocada fuerte. Imagen: habilidad | Sweeping Lance: barrido a todos (corte). Imagen: concentración | Defensa |
| Espada rúnica (Spellblade) | Runic Cut: corte | Arcane Edge: corte mágico. Imagen: habilidad | Runic Ward: barrera rúnica (hechizo). Imagen: concentración | Defensa |
| Artista marcial (Martial Artist) | Fist Strike: puñetazo (postura Tigre) | Palm Strike: golpe de palma (estocada). Imagen: habilidad | Flowing Counter: contraataque (apoyo). Imagen: concentración | Postura Grulla. Imagen: defensa |
| Nigromante (Necromancer) | Grave Touch: hechizo | Raise Skeleton: invoca esqueleto (hechizo). Imagen: habilidad | Bone Ward: barrera de huesos (apoyo). Imagen: concentración | Defensa |
| Herrero rúnico (Runesmith) | Forge Hammer: martillazo | Rune Break: golpe fuerte rompe runas. Imagen: habilidad | Mirror Sigil: sello espejo, barrera (apoyo). Imagen: concentración | Defensa |

Además, todos los héroes tienen: **quieto**, **caminar**, **herido** y **derrotado**.

### Set completo por héroe para un rediseño

| Movimiento | Pose clave | Cuadros intermedios a mano | Total |
|---|---|---|---|
| Quieto | 1 | — | 1 |
| Caminar | 6 | 6 pasos intermedios (`step_`) | 12 |
| Ataque básico | 1 | 4 (`pose_<clase>_attack_0..3`) | 5 |
| Habilidad | 1 | 4 (`pose_<clase>_skill_0..3`) | 5 |
| Concentración | 1 | 4 (`pose_<clase>_focus_0..3`) | 5 |
| Defensa | 1 | 4 (`pose_<clase>_guard_0..3`) | 5 |
| Herido | 1 | 4 (`pose_<clase>_hurt_0..3`) | 5 |
| Derrotado | 1 | — | 1 |
| **Total por héroe** | | | **39 imágenes** |

**Para los 12 héroes: 468 imágenes.** Las 12 poses intermedias de cada movimiento siguen este orden:
1. Cuadro 0 (20%): empieza a moverse desde quieto (preparación).
2. Cuadro 1 (40%): a medio camino, el arma o la mano se levanta.
3. Cuadro 2 (65%): casi en la pose, cuerpo lanzado.
4. Cuadro 3 (85%): justo antes de la pose clave (máximo estiramiento).

Si solo quieres arreglar lo que se ve mal, lo mínimo es: los cuadros intermedios de **ataque, habilidad
y herido** (12 por héroe, 144 en total) y las poses de **concentración y defensa** de las 6 clases que no
las tienen (12 imágenes).

## 3. Monstruos

| Monstruo | Movimiento en quieto | Ataque | Especial | Segunda forma |
|---|---|---|---|---|
| Slime | Se aplasta y rebota | Golpe de ácido (corroe armadura) | Se regenera | — |
| Murciélago (Cave Bat) | Flota | Mordisco en ráfaga | Chupa sangre (roba vida) | — |
| Esqueleto (Skeleton) | Respira | Golpe pesado | Escudo de hueso | — |
| Lagarto (Lizard) | Respira | Ráfaga de garras | Mordida venenosa | — |
| Chamán goblin (Goblin Shaman) | Respira | Golpe de bastón | Cura aliados / Maldición de debilidad | — |
| Espectro (Wraith) | Flota | Drena vida | Se vuelve etéreo (resiste armas) | Transparente |
| Ogro (Ogre) | Respira | Garrotazo | Garrotazo anunciado (golpe fuerte) | — |
| Gólem de piedra (Stone Golem) | Respira | Puñetazo | Endurecerse / Terremoto | Endurecido (azul) |
| Dragón rojo (Red Dragon) | Respira | Coletazo | Aliento de fuego / Alzar vuelo | Volando |
| Demonio (Demon) | Respira | Rayo de fuego infernal | Pacto oscuro | — |
| Reina Demonio (Demon Queen) | Respira | Fuego infernal oscuro | Maldición / Robo de alma | Furiosa (aura roja) |
| Mímico (Mimic) | Respira | Mordisco | Roe el oro | Cofre cerrado y abierto |

### Mini jefes (hoy solo tienen la imagen de quieto)

| Mini jefe | Basado en | Movimientos |
|---|---|---|
| Rey Slime (Slime King) | Slime | Ácido, regeneración |
| Señor de los Huesos (Bone Lord) | Esqueleto | Escudo de hueso, golpe pesado |
| Matriarca del Pantano (Swamp Matriarch) | Lagarto | Mordida venenosa, ráfaga de garras |
| Liche (Lich) | Espectro | Etéreo, drena vida |
| Jefe Ogro (Ogre Chief) | Ogro | Golpe pesado |
| Titán de la Forja (Forge Titan) | Gólem | Terremoto |
| Señor del Abismo (Pit Lord) | Demonio | Fuego infernal oscuro |

Les faltan 4 poses a cada uno (ataque, especial, herido, derrotado): **28 imágenes**.

### Set completo por monstruo para animarlo a mano

Hoy el juego solo usa 5 imágenes por monstruo. Para movimientos hechos a mano, este es el set
(igual al de `art/ART_PROMPTS_5.md`):

| Movimiento | Cuadros |
|---|---|
| Quieto | 1 (o 4 para un ciclo de respiración) |
| Ataque | 3: preparación, impacto, recuperación |
| Especial | 3: carga, lanzamiento, efecto solo (sin el monstruo) |
| Herido | 1 |
| Derrotado | 1 (o 3: tambaleo, caída, en el suelo) |
| Segunda forma (si tiene) | 1 quieto en esa forma |

**Unas 10-14 imágenes por monstruo.** Para usar la preparación, el impacto y la recuperación en vez de
una sola pose, tengo que cambiar un poco el código del juego. Te aviso antes de hacerlo.

## 4. Otros personajes animados

- **Herrero** (`smith_0..21`): ya tiene 22 cuadros pintados a mano. No necesita nada.
- **Mercader, cofre, altar, fogata**: imágenes fijas, sin movimiento.
- **Efectos** (flecha, flecha venenosa, bola de fuego, hielo, orbe, daga, bomba, escudo, humo, explosión):
  una imagen cada uno. Se pueden pedir con 3-4 cuadros si quieres que se muevan.

## 5. Resumen para pedir el arte

| Grupo | Imágenes |
|---|---|
| 12 héroes, set completo | 468 |
| 12 héroes, solo arreglar lo que falla | 156 |
| 4 poses de los 7 mini jefes | 28 |
| 12 monstruos + Reina, set a mano | ~130-180 |
| Rey Demonio y los 3 jefes nuevos | ver `art/ART_PROMPTS_5.md` |

Para cada pedido, adjunta la imagen actual del personaje (`art/game/<nombre>.png`) como referencia
de estilo y tamaño, y pide cada pose en un mensaje aparte. Cuando me mandes las imágenes, las recorto,
las alineo por los pies, las comparo al tamaño del juego y solo las meto cuando me des el visto bueno.
