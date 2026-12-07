# Arte revisado y rendimiento

Rama `codex/arte-y-optimizacion`, desde `8623cfa` de `claude/clever-turing-8kgrzp`.

## Recursos

- Los nueve adjuntos contienen ocho volúmenes distintos. Los dos «Héroes 2 de 4» tienen el mismo SHA-256. Se conservaron los 869 PNG de los volúmenes únicos bajo `art/source/revision_visual/`, con sus bytes originales.
- [Inventario completo de los 588 sprites integrados](../art/source/revision_visual/mapping.tsv). La primera columna nombra el destino y la tercera da la ruta exacta al PNG original. Incluye los 12 héroes, los 12 monstruos base, los minijefes y los cuatro jefes nuevos de esta base, además de Magma. Usa reposo, movimiento y poses de combate según los estados disponibles de cada personaje.
- Los otros 281 PNG quedan archivados. Incluyen tiras, galerías de presentación, efectos independientes, secuencias alternativas y cuadros extra que el motor todavía no selecciona. No se añadieron acciones ni se cambió el momento del daño para acomodarlos.
- La guardia del Arquero usa un PNG transparente del lote. Su lámina «Guardia rehecha» queda como fuente de referencia. Los pasos recortados de cada héroe comparten una escala calculada para el ciclo.
- `python3 art/tools/add_visual_revision.py` requiere Pillow, NumPy y OpenCV. Recorta por alfa, escala con alfa premultiplicada y exporta a un máximo de 256 colores. El pivote del suelo es 17 para héroes y 18 para monstruos. La importación conserva las líneas del manifiesto que estén fuera del mapeo.
- Se reconstruyó `art_data.hpp` con `tools/embed_art.cpp`. Los minijefes cargan sus poses por combate y las liberan al salir. La búsqueda del recurso separa prefijos y compara vistas de texto para evitar construir nombres completos repetidamente. Se conservan el caché de fuentes, los formatos de guardado y las reglas de combate.

## Revisión visual

Con Xvfb y un directorio XDG de prueba, se renderizaron los 588 recursos con la carga de texturas y el dibujo de sprites del juego en diez páginas con una guía de suelo. También se capturó una batalla de Espadachín contra Lich. El montaje permite revisar los pivotes, la transparencia y el tamaño. La revisión no cubre una partida completa con cada animación y cada estado de cada enemigo.

## Rendimiento

Linux, SFML y Xvfb con renderizado por software. Misma pantalla virtual de 1024×768, ventana del juego, VSync y tope de FPS desactivados. Tres repeticiones alternadas por versión, guardados XDG desechables, 15 fotogramas de calentamiento y 120 medidos por escena. Los tiempos incluyen el dibujo y la espera de OpenGL. Se reporta la mediana de RSS y del tiempo medio de las tres repeticiones, y el mayor tiempo individual observado. El arranque mide desde la inicialización del juego hasta el primer fotograma presentado.

| Escena | RSS antes (MiB) | RSS después (MiB) | Media antes (ms) | Media después (ms) | Peor antes (ms) | Peor después (ms) |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Menú | 137.56 | 137.70 | 3.20 | 4.09 | 23.65 | 48.64 |
| Exploración | 145.66 | 144.11 | 5.34 | 5.71 | 61.55 | 39.54 |
| Combate | 153.20 | 151.59 | 7.70 | 7.40 | 67.74 | 45.21 |
| Rey Demonio | 156.49 | 154.45 | 6.13 | 5.87 | 40.27 | 31.19 |

El arranque mediano fue **887 ms** en la base, **915 ms** con el arte final y la búsqueda anterior, y **795 ms** con el arte final y la búsqueda optimizada. Ese control conserva los mismos PNG en la comparación de la búsqueda. Los tiempos de cada escena varían y no equivalen a una medición de FPS en Windows.

La sesión de carga y dibujo recorrió 4.000 fotogramas medidos en ocho bloques, cambiando de clase entre bloques. El RSS subió de 159.316 KiB en el primer bloque a 161.704 KiB en el sexto y permaneció en 161.704 KiB en los dos últimos. Es una prueba de calentamiento y liberación de texturas, complementada por las campañas automáticas de la suite.

## Pruebas y paquete

- La suite normal `tests/game_checks.cpp` se compiló con `-std=c++17 -O1` y las bibliotecas SFML. Terminó con `Game checks passed`.
- El paquete de la rama está en `release/DungeonOfTheDemonQueen-windows.zip`. El ejecutable se compiló en Linux con MinGW x86-64, SFML y OpenAL estáticos. Se verificaron el ZIP, el README con CRLF y que sus únicas dependencias importadas son bibliotecas del sistema Windows. El arranque y la pantalla completa sin bordes se tienen que comprobar en Windows nativo.
- La misma suite terminó con `Game checks passed` compilada con `-fsanitize=address,undefined`. No mostró diagnósticos de esos sanitizadores. Se desactivó la comprobación de fugas por SFML.
