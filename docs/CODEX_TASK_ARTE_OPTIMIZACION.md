# Tarea para Codex: poner imágenes nuevas y optimizar el juego

Trabaja en el repositorio del juego "Dungeon of the Demon Queen" (C++17 + SFML 2.6.1).
Parte de la rama claude/clever-turing-8kgrzp y crea tu propia rama codex/arte-y-optimizacion.
Antes de nada lee CLAUDE.md: explica cómo está hecho el juego, cómo funciona el arte y cómo se compila.

## Tarea 1: poner las imágenes adjuntas

Imágenes (nombre del archivo → para qué es). El usuario rellena esta lista al pasar las imágenes:
- <archivo1.png> → <ej.: fondo del menú principal>
- <archivo2.png> → <ej.: pose de ataque del Señor Vampiro (reemplaza mon_vampire_lord_attack)>
- ...

Reglas:
1. Guarda los originales sin tocar en art/source/<carpeta nueva>/.
2. Prepáralos con un script de Python nuevo en art/tools/ (copia el estilo de art/tools/add_bosses.py).
   El script debe recortar el espacio vacío, escalar, reducir a 256 colores y escribir solo sus propias
   líneas en art/game/manifest.txt. Debe poder ejecutarse otra vez sin romper nada.
   No ejecutes art/tools/build.py: está desactualizado y borra art/game/.
3. Los personajes van con los pies en y=18 (héroes y=17) y a la misma escala que los dibujos que ya existen.
   Las poses de monstruos miran a la izquierda. El reposo de un monstruo se pinta mirando a la derecha,
   como hacen los demás.
4. Si un nombre de imagen es nuevo, añádelo en Art::slot() (src/art.hpp) y haz que el juego lo dibuje donde toca.
5. Reconstruye art_data.hpp:
   g++ -std=c++17 -O2 tools/embed_art.cpp -o /tmp/embed_art && /tmp/embed_art art/game art_data.hpp
6. No borres ni cambies arte que ya existe, salvo las imágenes que la lista diga que se reemplazan.
7. Comprueba cada imagen dentro del juego con una captura de pantalla (Xvfb, ver CLAUDE.md).
   Mira el tamaño, hacia dónde mira, que los pies toquen el suelo y que no tenga fondo ni bordes.

## Tarea 2: optimizar el juego (menos memoria y movimiento más fluido)

Al jugador le importan mucho el poco consumo de memoria y que el juego vaya fluido.

1. Primero mide y guarda los números del antes:
   - memoria (RSS) en el menú, explorando, en un combate y en el modo Rey Demonio;
   - tiempo por fotograma (medio y el peor);
   - tiempo de arranque.
2. Busca lo que más gasta. Ideas que hay que comprobar:
   - texturas cargadas que no se usan en esa pantalla
     (las poses de monstruos y héroes ya se cargan por combate y por clase);
   - imágenes más grandes de lo que se ven en pantalla;
   - trabajo repetido en cada fotograma (textos, formas, iluminación);
   - copias innecesarias.
3. Haz solo cambios que no alteren cómo se juega:
   - nada de cambiar el balance, el daño, la IA ni los textos;
   - las partidas guardadas deben seguir cargando, también las antiguas.
4. Mide otra vez después de cada cambio. Quédate solo con los que mejoren de verdad.
5. Cuidado con las fuentes: SFML guarda un caché de letras por cada combinación de tamaño, negrita y grosor
   de contorno. No animes el grosor del contorno, porque eso ya provocó una fuga de memoria antes.

## Comprobaciones obligatorias antes de terminar

1. Las pruebas automáticas deben imprimir "Game checks passed".
   Compila tests/game_checks.cpp como el juego y ejecútalo con pantalla virtual:
   g++ -std=c++17 -O1 tests/game_checks.cpp -o /tmp/checks -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
2. Pasa las mismas pruebas compiladas con -fsanitize=address,undefined. No debe aparecer ningún error.
3. Juega un rato largo de forma automática y comprueba que la memoria no sube sin parar.
4. Usa siempre una carpeta de guardado de prueba (XDG_DATA_HOME), nunca la del jugador.
5. Compila el .exe de Windows con el comando de CLAUDE.md.
   Debe ser un solo archivo, sin DLLs aparte, y a pantalla completa sin bordes negros.
   Mete el .exe y release/README.txt (con saltos de línea CRLF) en release/DungeonOfTheDemonQueen-windows.zip.
6. Actualiza CLAUDE.md con lo que cambiaste y escribe un resumen en docs/CODEX_ARTE_OPTIMIZACION.md.
   El resumen debe incluir:
   - una tabla de memoria y fotogramas con el antes y el después;
   - la lista de imágenes añadidas;
   - cualquier cosa que no pudiste hacer.

Todo el código del juego sigue en C++. Python solo se usa para preparar las imágenes.
Haz commit en tu rama y no la mezcles con main.
