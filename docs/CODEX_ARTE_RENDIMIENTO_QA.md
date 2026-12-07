# Revisión de arte y rendimiento

Base `7ddf7fb76c395f1dfaba73d56644fdb8024eccf1`, sucesora de `14e89ae`. Rama local `codex/arte-rendimiento-qa`.

## Cambios y verificaciones de código

- Las miniaturas en reposo siguen cargadas. La selección de héroe mantiene los seis cuadros de caminata de la clase enfocada y los entrega a la partida si se elige esa clase. En una invasión, un cambio de grupo conserva los cuadros de los miembros que siguen presentes. Los cuadros adicionales de la marcha y de las acciones siguen disponibles para cada clase activa. El índice por clase contiene punteros a los recursos embebidos y sus destinos, sin mapas dinámicos ni búsquedas globales al cambiar de clase.
- Se movieron 58 líneas de resolución de nombres de `src/art.hpp` a `src/art_index.hpp`. Comparando los archivos de C++ del juego, el diff marca 149 altas y 101 bajas, incluyendo ese traslado. Las 9 líneas candidatas de `motionClass` y `gearStat` están entre las bajas. El refactor mantiene `motionClasses`, el caché de letras y el formato de los guardados.
- En la base, `src/art.hpp:69`, `:254` y `:292` solo declaraban o escribían `motionClass`. La búsqueda en código y pruebas encontró lecturas de `motionClasses`, que sigue indicando qué clases poseen texturas activas.
- En la base, `src/game.hpp:419` y `src/world.hpp:143–148` declaraban y definían `gearStat`. La búsqueda de referencias en código, herramientas y pruebas solo devolvió esas dos apariciones. La ruta activa `deriveStats(Hero&)` calcula los atributos desde el héroe que recibe. Se conserva esa ruta, incluida su utilización al cargar guardados.
- El reposo de Magma se regeneró desde su PNG original con el espejo corregido. El pivote se recalculó con la herramienta de importación y se regeneró el arte embebido. La inversión de las poses de ataque, habilidad, golpe y derrota en el renderizador sigue siendo la misma. Los PNG del Dragón Rojo se conservaron.
- Estocadas de Pícaro y Lancero muestran un destello recto. El barrido del Lancero conserva el arco. Se mantuvieron poses, tiempos de impacto, pasos de RNG, daño y condiciones de las habilidades.
- La iluminación ya reconstruye su mapa a 30 Hz y al invalidarse por cambio de escena. El menú usa el degradado, el halo, las partículas y texto con contorno de grosor fijo. Se dejaron los efectos de iluminación y los mipmaps de esta base. También se dejaron los bloques de Rey Demonio y las rutas de persistencia que no necesitaban tocarse para corregir estos problemas.

## Recuento de C++

Las columnas físicas cuentan todas las líneas. Para las columnas de código se retiran comentarios de línea y de bloque, conservando las cadenas, y se cuentan las líneas restantes con contenido.

| Alcance | Físicas antes | Físicas después | Código antes | Código después |
| --- | ---: | ---: | ---: | ---: |
| Juego | 16.654 | 16.702 | 15.603 | 15.651 |
| Pruebas y herramientas | 2.934 | 3.112 | 2.757 | 2.928 |
| Total sin generados | 19.588 | 19.814 | 18.360 | 18.579 |
| Datos generados | 337.844 | 337.846 | — | — |

## Reproducción del benchmark

```sh
g++ -std=c++17 -O1 tools/render_benchmark.cpp -o /tmp/dq-render -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system -lGL
XDG_DATA_HOME="$(mktemp -d)" XDG_CACHE_HOME="$(mktemp -d)" ALSOFT_DRIVERS=null LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=2 \
  xvfb-run -s '-screen 0 1920x1080x24' /tmp/dq-render
```

Copia el mismo archivo a un checkout de la base y repite. `DQ_RENDER_SOAK=1` repite las transiciones de selección, combate y Rey Demonio. `DQ_RENDER_CAPTURES` acepta una carpeta existente para guardar fotogramas de las cinco poses de Magma en la pantalla de combate.

AMD EPYC 9V74, 3 CPU visibles con cuota de 2 CPU, Debian 13, Linux 6.18.64, GCC 14.2 y SFML 2.6.2. Xvfb 1920×1080×24, ventana de 1412×918, VSync y límite de FPS desactivados durante el muestreo. 20 cuadros de calentamiento y 120 medidos por escena. Se mide presentación más espera de OpenGL en llvmpipe con dos hilos. Cada escena usa semilla 71517 donde se genera un encuentro. Se avanza el reloj visual de forma fija y se congela la simulación para comparar el mismo estado. El p99 incluye la planificación de CPU y la espera de dibujo. RSS y máximo acumulado del proceso incluyen las asignaciones del renderizador por software. El tamaño de caminatas es RGBA base estimado, sin mipmaps, alineación ni sobrecarga del controlador. Esta medición no obtiene VRAM ni tiempos de GPU de Windows.

## Revisión visual

La prueba de captura fuerza reposo, ataque, especial, golpe recibido y derrota de Magma dentro de la pantalla de combate. En los cinco cuadros del ejecutable Linux el dragón mira al héroe. El montaje se entrega aparte del menú de descarga y del ZIP de jugadores. Los fotogramas de fuentes ya integradas del Arquero, la Paladina, el Samurai y el Dragón Rojo se inspeccionaron en una hoja de poses; esa inspección no valida todos sus ciclos a velocidad normal. Quedan pendientes la revisión completa en movimiento por clase y enemigo, y la validación del destello de estocada durante una partida real de Windows.

## Pruebas y compilación

- `g++ -std=c++17 -O1 tests/game_checks.cpp -o /tmp/dq-qa-checks -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system`. La suite imprimió `Game checks passed`. Incluye los controles de guardados anteriores y las partidas automáticas de la base, más las aserciones de texturas activas y de estocada frente a barrido.
- La misma suite, compilada con `-O0 -fsanitize=address,undefined -fno-omit-frame-pointer -no-pie`, también imprimió `Game checks passed`. Se ejecutó con `ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1` bajo Xvfb y guardados temporales. No hubo errores de AddressSanitizer ni UndefinedBehaviorSanitizer. La detección de fugas de LeakSanitizer se desactivó según las instrucciones del proyecto.
- MinGW x86-64, SFML 2.6.1 y OpenAL estáticos. El ZIP pasó la comprobación de CRC y contiene únicamente `DungeonOfTheDemonQueen.exe` y `README.txt` con CRLF. Las importaciones son DLL del sistema. Quedan pendientes en Windows el arranque desde una carpeta limpia, la reanudación, la fluidez al cambiar de clase y las mediciones de GPU.

## Resultados antes y después

Mediana de tres ejecuciones alternadas tras calentar el caché del controlador. El pico es el mayor VmHWM acumulado observado hasta esa escena. Se descartó la primera tanda porque coincidió con compilaciones y el fundido de transición seguía activo. La tanda final despeja el fundido antes de dibujar cada fotograma.

Arranque mediano del primer fotograma de menú: **559 → 473 ms**.

| Escena | RSS antes → después (MiB) | Pico acumulado (MiB) | p50 (ms) | p95 (ms) | p99 (ms) | Caminatas residentes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Menú | 138.74 → 124.46 | 139.55 → 125.79 | 8.13 → 8.31 | 11.93 → 12.16 | 16.65 → 20.69 | 72 → 0 |
| Selección | 144.41 → 132.65 | 145.53 → 133.81 | 13.78 → 13.88 | 18.57 → 20.71 | 28.31 → 38.46 | 72 → 6 |
| Exploración | 151.14 → 138.00 | 151.60 → 138.98 | 12.18 → 12.45 | 17.95 → 16.38 | 35.40 → 35.78 | 72 → 6 |
| Combate (tres enemigos) | 161.73 → 149.25 | 166.01 → 153.39 | 17.11 → 16.89 | 27.98 → 23.02 | 31.26 → 28.53 | 72 → 6 |
| Rey Demonio Comando | 166.36 → 155.46 | 169.69 → 155.75 | 15.84 → 15.26 | 21.42 → 20.95 | 33.38 → 26.11 | 72 → 6 |
| Rey Demonio Observar | 166.36 → 155.46 | 169.69 → 155.75 | 15.51 → 15.19 | 21.94 → 20.65 | 35.18 → 26.74 | 72 → 6 |

Los cuadros base de caminata pasan de 9.390.096 bytes RGBA estimados a cero en el menú, o a 861.296 bytes con el Espadachín. El arranque y el RSS bajaron en las seis escenas. El p50 del menú quedó cerca del anterior, pero los picos del menú y del selector empeoraron en esta tanda. Los tiempos se toman después del calentamiento, así que no aíslan el primer fotograma de cambiar de clase. No se demostró una mejora general de fluidez ni de carga de GPU. Se conservó la carga selectiva por la reducción medida de arranque y RAM, y queda pendiente medir el cambio de clase en hardware Windows.

La prueba prolongada completó 24 ciclos de selección, combate y Rey Demonio, con 8.640 fotogramas medidos después de la tanda inicial. En combate, el RSS pasó de 169.008 KiB a 170.396 KiB y las seis últimas muestras quedaron entre 169.800 y 170.564 KiB. No se observó crecimiento sostenido en esa secuencia. El máximo de caminatas residentes durante los ciclos fue seis. Las pruebas de conjunto también comprueban que un grupo de hasta tres clases conserva sus texturas compartidas durante un cambio de composición.
