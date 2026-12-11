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
