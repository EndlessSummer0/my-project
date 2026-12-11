# Prueba SDL3 vs SFML (Linux, renderizado por software llvmpipe, 1412x918, sin VSync)

Programas en `tools/sdl3_proto/` (no tocan el juego). Mismas 37 imagenes del juego (idle de heroes y monstruos,
embebidas en `art_data.hpp`), 400 sprites por fotograma, escalados y rotados, 600 fotogramas medidos, 3 pasadas.
SDL 3.2.31 + SDL_image 3.2 (con decodificadores incluidos), compilados desde GitHub.

| | SFML | SDL3 |
|---|---|---|
| Arranque (ms) | 79 / 97 (la 1a, 516, es en frio) | 106 / 131 (1a: 459) |
| RAM con las imagenes cargadas (MiB) | 91 - 95 | 108 - 110 |
| RAM al final (MiB) | 122 - 125 | 138 - 143 |
| Fotograma p50 (ms) | 16.2 / 16.3 / 18.0 | 14.9 / 15.7 / 16.6 |
| p95 (ms) | 20.7 - 23.0 | 18.5 - 22.0 |

Lectura honesta:
* Fotogramas: sin diferencia clara; la variacion entre pasadas (hasta 2 ms) es del tamano de la diferencia. Con renderizado por
  software no se puede saber como se comportaria cada uno en una GPU real de Windows.
* RAM: SDL3 usa unos 15 MiB mas en esta prueba (bibliotecas SDL3 y SDL_image y copias de superficie). No lo he
  desglosado; puede bajar con SDL_image sin decodificadores sobrantes o usando un decodificador propio.
* Esfuerzo de port: el codigo usa `sf::` unas 2.500 veces (22.700 lineas en `src/`). Piezas dificiles:
  `sf::Shader` (4), `sf::RenderTexture` (5), `sf::Text` y fuente (12 + 1; SDL3 necesita SDL_ttf), `sf::VertexArray` (10),
  audio (`sf::Sound` 10, `SoundBuffer` 4; SDL3 no trae mezclador estable en la 3.2: SDL_mixer 3 o miniaudio) y el mando.
* Conclusion: SDL3 es viable pero no gana nada medible hoy; el unico motivo fuerte seria la licencia de OpenAL (se resuelve tambien
  con una DLL suelta).

## Parte 2: texto y destello blanco (`proto2_*.cpp`)

Misma escena en los dos: 60 textos de 3 tamanos con la fuente del juego (15 cambian en cada fotograma), 101 sprites con
destello (0 a 75 %) y 3 pasadas. SDL_ttf 3.2 (FreeType del sistema, sin HarfBuzz).

| | SFML | SDL3 + SDL_ttf |
|---|---|---|
| Fotograma p50 (ms) | 9.5 - 11.7 | 19.2 - 20.1 |
| p95 (ms) | 14.1 - 16.1 | 24.2 - 24.9 |
| RAM al final (MiB) | 124 - 125 | 129 - 133 |
| Pixel central con destello 0.5 | 218,208,212 | 219,208,214 |

* Destello: SDL3 no deja poner shaders propios en el renderizador 2D (la 3.2). Se resolvio sin shader: una copia blanca de la
  textura (mismo alfa) dibujada encima con un modo de mezcla propio (`dst = blanco*(a*f) + dst*(1-a*f)`, que es `mix(color, blanco, f)`).
  El resultado coincide con el shader de SFML (diferencia de 1 a 2 sobre 255, por redondeo). Cuesta una textura mas por imagen
  con destello (memoria) y un dibujo mas.
* Texto: aqui SDL3 fue casi el doble de lento. No he separado cuanto es el texto y cuanto el doble dibujo de los sprites con
  destello, ni si el cuello es SDL_ttf al regenerar los 15 textos que cambian. Hay que aislarlo antes de decidir.
* Otros efectos con shader en el juego (hay 4 usos de `sf::Shader`) habria que revisarlos uno a uno; no se probaron.

## Parte 3: aislar texto y destello (corrige la lectura de la parte 2)

Mismos programas con interruptores (`NO_TEXT`, `NO_FLASH`, `DYN`, `NO_SIL`, `PLAIN_BLEND`). p50 en ms, renderizado por software:

| Caso | SFML | SDL3 |
|---|---|---|
| Solo texto, 15 cambian por fotograma | 3.45 | 2.90 |
| Solo texto, todos estaticos | 3.19 | 2.75 |
| Solo texto, los 60 cambian | 3.66 | 3.62 |
| Solo 101 sprites, 80 con destello | 6.6 - 7.6 | 16.2 - 16.8 |
| Solo 101 sprites, SDL3 sin la copia blanca | - | 7.5 |
| Copia blanca con mezcla normal / propia | - | 16.2 / 15.9 |

* El texto NO era el problema: SDL_ttf va igual o algo mas rapido que `sf::Text`, incluso cambiando las 60 cadenas.
* Los sprites normales cuestan lo mismo (7.5 contra 7.6). La diferencia esta solo en el destello: cada sprite con destello se dibuja
  dos veces (imagen + copia blanca), asi que cuesta el doble. El tipo de mezcla no cambia nada.
* En el juego el destello se aplica a pocos sprites a la vez (golpes), no a 80, asi que el efecto real seria pequeno; no se midio en el juego.
* La lectura de la parte 2 ("el texto es casi el doble de lento") era incorrecta: era el doble dibujo de los sprites con destello.
