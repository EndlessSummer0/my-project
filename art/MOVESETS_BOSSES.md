# Jefes nuevos: movimientos y cuadros

Lista igual a `art/MOVESETS.md`, para los 5 personajes de la ficha V3 (`docs/Jefes_Ficha_V3.pdf`).
Las 5 poses de cada uno ya existen en `art/source/bosses/`. Lo que falta son los cuadros intermedios,
las poses extra que piden sus reglas y los efectos sueltos (la ficha dice que los efectos van en capas aparte).

Reglas de entrega: PNG transparente, sin texto ni marco, pies a la misma altura en todos los cuadros. Mirando a la **IZQUIERDA**, menos el Dragón Magma, que se pintó mirando a la derecha: se pide igual y yo lo volteo.

## Qué tiene y qué falta, por personaje

### Rey Demonio — Jefe final

Quieto (texto del prompt): *stands tall with both hands resting on the hilt of the greatsword planted point-down, cape moving slightly*.

| Movimiento | Qué hace en combate | Ya existe | Falta |
|---|---|---|---|
| Quieto | Respira (lo hace el código) | `01_Rey_Demonio_Espera.png` | Ciclo de 4 cuadros (opcional) |
| Ataque: Tajo del Abismo | Golpe fuerte anunciado (Heavy): daño físico alto, se puede cortar aturdiéndolo | `02_Rey_Demonio_Ataque_v2.png` (impacto) | Preparación y recuperación |
| Especial: Corona de Ruina | Fuego (Fire): daño mágico y Quemadura breve si conecta | `03_Rey_Demonio_Corona.png` | Carga, y el efecto solo |
| Herido | Recibe un golpe | `04_Rey_Demonio_Herido.png` | — |
| Derrotado | Cae | `05_Rey_Demonio_Derrotado.png` (en el suelo) | Tambaleo y caída |
| Aviso del tajo (espada en alto) | Una pose quieta que se muestra el turno antes del Tajo, para que el jugador sepa que viene y se defienda. | — | 1 pose |

### Señor Vampiro — Mini jefe

Quieto (texto del prompt): *stands upright and elegant, rapier held low in one hand, the other hand at his chest*.

| Movimiento | Qué hace en combate | Ya existe | Falta |
|---|---|---|---|
| Quieto | Respira (lo hace el código) | `01_Senor_Vampiro_Espera.png` | Ciclo de 4 cuadros (opcional) |
| Ataque: Estocada Carmesí | Ataque normal (Attack): daño físico. Estela recta alineada con la punta, nunca un arco | `02_Senor_Vampiro_Ataque_v2.png` (impacto) | Preparación y recuperación |
| Especial: Festín de Sangre | Robo de vida (Drain): cura lo que quita de verdad. Al resolverse activa Sombra del Filo y, contra el Pícaro, la Maldición | `03_Vampiro_Festin.png` | Carga, y el efecto solo |
| Herido | Recibe un golpe | `04_Senor_Vampiro_Herido.png` | — |
| Derrotado | Cae | `05_Senor_Vampiro_Derrotado.png` (en el suelo) | Tambaleo y caída |
| Sombra del Filo activa | Su pose quieta mientras esquiva los críticos (3 turnos). Ayuda a que el jugador vea el efecto. | — | 1 pose |
| Crítico esquivado | Se usa en lugar de la pose de herido cuando esquiva un crítico (la ficha pide no usar herido). | — | 1 pose |

### Gran Chamán Goblin — Mini jefe

Quieto (texto del prompt): *stands hunched holding the tall totem staff upright beside him, feathers moving slightly*.

| Movimiento | Qué hace en combate | Ya existe | Falta |
|---|---|---|---|
| Quieto | Respira (lo hace el código) | `01_Chaman_Goblin_Espera.png` | Ciclo de 4 cuadros (opcional) |
| Ataque: Golpe de Tótem | Ataque normal (Attack): un golpe físico, sin aturdir | `02_Chaman_Goblin_Ataque_v2.png` (impacto) | Preparación y recuperación |
| Especial: Tótem del Mal de Ojo | Maldición (Curse): Debilidad temporal. No hace daño, no invoca, no se acumula | `03_Chaman_Mal_de_Ojo.png` | Carga, y el efecto solo |
| Herido | Recibe un golpe | `04_Chaman_Goblin_Herido.png` | — |
| Derrotado | Cae | `05_Chaman_Goblin_Derrotado.png` (en el suelo) | Tambaleo y caída |

### Rey Mímico — Mini jefe

Quieto (texto del prompt): *crouches on its four legs, lid slightly open showing teeth and yellow eyes*.

| Movimiento | Qué hace en combate | Ya existe | Falta |
|---|---|---|---|
| Quieto | Respira (lo hace el código) | `01_Rey_Mimico_Espera.png` | Ciclo de 4 cuadros (opcional) |
| Ataque: Mordida del Cofre | Ataque normal (Attack): tapa abierta como aviso, se cierra al contacto. Sin robar oro | `02_Rey_Mimico_Ataque_v2.png` (impacto) | Preparación y recuperación |
| Especial: Caparazón Dorado | Escudo (Shield): gana defensa física unos turnos. No ataca ni bloquea magia | `03_Mimico_Caparazon.png` | Carga, y el efecto solo |
| Herido | Recibe un golpe | `04_Rey_Mimico_Herido.png` | — |
| Derrotado | Cae | `05_Rey_Mimico_Derrotado.png` (en el suelo) | Tambaleo y caída |
| Caparazón activo | Su pose quieta mientras dura el Caparazón, para que se vea que está protegido. | — | 1 pose |

### Dragón Rojo · Fase Magma — Segunda forma del Dragón (al 50% de vida)

Quieto (texto del prompt): *stands on four legs with wings half open, lava cracks pulsing*.

| Movimiento | Qué hace en combate | Ya existe | Falta |
|---|---|---|---|
| Quieto | Respira (lo hace el código) | `01_Dragon_Rojo_Fase_Magma.png` | Ciclo de 4 cuadros (opcional) |
| Ataque: Barrenazo de Escoria | Baja defensa (Sunder): barre con la cola y reduce la defensa si conecta | `02_Dragon_Barrenazo.png` (impacto) | Preparación y recuperación |
| Especial: Aliento de Magma | Fuego (Fire): inhala y lanza fuego desde el hocico. Quemadura si conecta | `03_Dragon_Aliento.png` | Carga, y el efecto solo |
| Herido | Recibe un golpe | `04_Dragon_Magma_Herido.png` | — |
| Derrotado | Cae | `05_Dragon_Magma_Derrotado.png` (en el suelo) | Tambaleo y caída |
| Transformación (de forma normal a Magma) | Un cuadro para el momento del 50% de vida, entre la forma vieja y la nueva. | — | 1 pose |

## Total por personaje

| Personaje | Cuadros que faltan |
|---|---|
| Rey Demonio | 12 (4 quieto, 2 ataque, 1 carga + 1 efecto, 2 derrota, 1 extra) |
| Señor Vampiro | 13 (4 quieto, 2 ataque, 1 carga + 1 efecto, 2 derrota, 2 extra) |
| Gran Chamán Goblin | 11 (4 quieto, 2 ataque, 1 carga + 1 efecto, 2 derrota, 0 extra) |
| Rey Mímico | 12 (4 quieto, 2 ataque, 1 carga + 1 efecto, 2 derrota, 1 extra) |
| Dragón Rojo · Fase Magma | 12 (4 quieto, 2 ataque, 1 carga + 1 efecto, 2 derrota, 1 extra) |

Para usar la preparación y la recuperación de ataque y especial hay que cambiar un poco el código (hoy los monstruos usan una sola pose por acción). Lo hago cuando lleguen y lo apruebes.
