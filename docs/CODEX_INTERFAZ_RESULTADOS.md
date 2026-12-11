# Interfaz para principiantes

Rama local `codex/interfaz-principiantes`, desde `claude/optimizacion-pr36` en `99b8a68`.

- Personaje, Mercader y Fogata mantienen sus títulos libres de avisos antiguos. Récords ajusta las tarjetas al espacio disponible y la lista de afinidad de la taberna se ajusta a sus columnas.
- Iniciar campaña destaca en la portada y el menú Héroes. Los menús de Héroes y las pantallas de consulta tienen zonas de regreso coherentes. La dificultad muestra un resumen o su requisito de desbloqueo. Normal lleva una recomendación cuando está disponible. Los héroes secretos siguen mostrando su desbloqueo previsto.
- El glosario usa las variantes EN, ES, PT y FR. En habilidades de combate y ventajas, el ratón permite señalar un término y el foco de teclado o mando muestra el primer término. El panel de objeto explica el crítico cuando aparece entre sus estadísticas.
- Las ayudas resaltan un control en el primer combate, el mercader, la fogata, la elección de ventaja y al abrirse las habilidades. Duran hasta ocho segundos, desaparecen si sales de la pantalla y respetan la opción de consejos. Las partidas antiguas conservan los bits de consejos existentes, con los nuevos desactivados hasta que se muestran.
- Los fondos opcionales `bar_bg_l2.png` y `bar_bg_l4.png` no estaban disponibles. Se conserva el fondo actual y no hay cambios al arte embebido.

## Verificación en Linux

Con SFML 2.6, Xvfb y una carpeta distinta de `XDG_DATA_HOME` por ejecución.

```bash
g++ -std=c++17 -O0 tests/game_checks.cpp -o /tmp/interface-checks -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
g++ -std=c++17 -O0 tools/playthrough_test.cpp -o /tmp/interface-play -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
g++ -std=c++17 -O0 tools/ui_shots.cpp -o /tmp/interface-shots -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
XDG_DATA_HOME="$(mktemp -d)" DISPLAY=:92 ALSOFT_DRIVERS=null /tmp/interface-checks
XDG_DATA_HOME="$(mktemp -d)" DISPLAY=:92 ALSOFT_DRIVERS=null /tmp/interface-play
for language in 0 1 2 3; do
  XDG_DATA_HOME="$(mktemp -d)" DISPLAY=:92 ALSOFT_DRIVERS=null /tmp/interface-shots "/tmp/interface-lang-$language" "$language"
done
```

- `Game checks passed` con las 12 líneas de balance de Rey Demonio y las 8 líneas de botín iguales a la base. El último caso dio `Loot depth 120, bonus 25: 5.041% legendary`.
- `Playthrough passed` antes y después. Héroes llegó al jefe de la profundidad 6 y guardó/reabrió 10 veces. Rey Demonio ganó la invasión de cuatro grupos con 8 recargas.
- Capturas comparativas a 1412 × 918 en inglés, español, portugués y francés. La revisión motivó más espacio para logros largos, ajustes de los avisos, una etiqueta más corta de desbloqueo en Maldiciones y la separación entre la vista previa de un aspecto y su nombre. El último ajuste de posición y texto se verificó con las capturas de esas pantallas.
- Windows nativo, mando físico, teléfono y medición de FPS o RAM quedan fuera de esta verificación. Los ZIP de Windows siguen en su estado anterior.
