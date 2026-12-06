# Nota para Claude — defensa de Rey Demonio, variante 28

La referencia comprobada fue `deb0513da70eb7860a9ec33eea39c372de6ac779` (Parte 7). El trabajo está en la rama local `codex/hard-defense-variant-28`. Las pruebas usaron directorios XDG desechables. El ZIP enlazado de Parte 7 conserva exactamente el mismo contenido.

## Campaña experimental en Difícil

- Antes de crear una campaña nueva de Rey Demonio en Difícil, define `DQ_HARD_DEFENSE=28`. El guardado nuevo lleva el tramo corto y el ampliado en la clave `kingDefense28`. Así se puede reabrir la campaña aunque se quite la variable. Los guardados anteriores no llevan la clave y conservan sus reglas.
- La distancia parte de la entrada y usa el mapa construido. La entrada cuenta como sala 1. Los tramos iniciales usan dos o tres salas según el tamaño construido. Una plaza acepta su peso o uno menor. La única guardia final es la sala de combate construida vecina del trono más distante desde la entrada sin cruzar el trono. En empate se elige el índice menor. El trono conserva dos plazas sin restricción de peso. Un cierre temporal no cambia los pesos.
- Las compras, remociones y cambios de tipo se rechazan antes de cobrar si dejan una formación incompatible. Reubica primero los defensores en planificación. Al curar a un defensor agotado, si las plazas activas no le admiten, vuelve a reserva. El peso se toma del recluta base, incluso al evolucionar.
- El extra de nivel se fija al formar el trío y se guarda en el rastro de la invasión. La memoria guarda el nivel sin ese extra para evitar acumulación. El Asalto Final conserva sus niveles originales.
- Se reparten hasta cinco pociones individuales una sola vez por invasión. La cura del 12% usa el consumo existente. El modo solitario conserva su checkpoint de sala y guarda el nuevo inventario al beber. El grupo conserva los inventarios por actor en su checkpoint.
- La opción es optativa mientras falte reproducir el objetivo 60/40. Fácil, Normal, el reto diario y los héroes jugables quedan fuera de estas reglas.

## Cambios de lanzamiento separados

- **Diario**. Archivo ausente, otro día válido y archivo ilegible se tratan por separado. El respaldo explícito conserva los bytes originales y el archivo sigue allí hasta que se confirma un nuevo intento. Los nombres de respaldo se numeran si ya existen. Seleccionar un defensor muestra su habilidad y no consume un intento. El botón de confirmación distingue oficial y práctica.
- **Consejos**. Preferencia en Opciones y marcas por perfil. El aviso de reserva aparece tras un reclutamiento que deja al defensor en reserva. El aviso de ataque fuerte se muestra cuando ya existe esa intención.
- **Distribución**. La guía incluye 4 puntos al inicio y por nivel, profundidades visibles 7/13/19/25 y combate contra grupos. El ZIP local se llama `DungeonOfTheDemonQueen-defense28-preview-windows.zip`. Falta abrir el ejecutable, jugar, guardar y continuar en Windows nativo.
- **Héroes, cambio independiente**. El arreglo del piso 14 está en `8ea3a27`. La comprobación de Maldiciones y el banco de Escalada se detallan abajo.

## Pruebas

En Linux, desde el repositorio, con SFML 2.6 y un servidor X11 de pruebas:

```bash
g++ -std=c++17 -O0 tests/game_checks.cpp -o /tmp/dq-checks \
  -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
ALSOFT_DRIVERS=null /tmp/dq-checks
# Repetir la compilación con -fsanitize=address,undefined.
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 ALSOFT_DRIVERS=null /tmp/dq-checks
```

La escalera se prueba usando oleadas reales del motor y guardados aislados. El Asalto Final real siempre genera tres invasores. La prueba solitaria usa la oleada 24 y verifica el inventario restante después de recargar.

## Banco emparejado en Linux

672 campañas automatizadas, con 96 por configuración. Cada configuración cruza ocho semillas (71517, 4215, 982451653, 202617, 1109, 79, 88001 y 13337), tres rutas, dos tácticas y dos controles. Se fija también el generador de combate al comienzo de cada campaña. La táctica concentrada prioriza entrada y trono. La mixta invierte en trampas y en la guardia interior. Comando usa una política automatizada que prioriza al invasor con menos PV y usa el ataque especial si está disponible. La ruta comprada añade tres salas de 45/50/55 DP durante la campaña y quita el atajo al conectar el desvío. La ruta preconstruida comienza con ese trazado sin descontar el coste. Estas políticas son controles reproducibles, no una estimación de victorias de personas.

| Configuración | Campañas completas | Invasiones que pasan la entrada | Invasiones que alcanzan trono | Mediana del mínimo de PV de Reina por campaña | Pociones usadas | Derrotas en oleada 30 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Parte 7, sin límites ni ajuste de invasores | 88/96 | 241 | 72 | 145 | 89 | 8 |
| Límites, +1 fijo en tríos e inventario anterior | 61/96 | 1817 | 137 | 72 | 70 | 34 |
| Límites, curva rotativa e inventario anterior | 57/96 | 1730 | 174 | 72 | 73 | 37 |
| Límites, curva e inventario nuevo con cura original | 1/96 | 1598 | 335 | 0 | 7084 | 11 |
| Variante 28, cura del 12% | 19/96 | 1830 | 237 | 0 | 9500 | 56 |
| Variante 28 sin límites de peso | 67/96 | 469 | 136 | 145 | 7423 | 15 |
| Variante 28, cura del 8% solo en oleada 30 | 30/96 | 1830 | 235 | 0 | 9502 | 45 |

Variante 28 del 12%, desglosada por ruta, táctica y control:

| Ruta | Concentrada / Observar | Concentrada / Comando | Mixta / Observar | Mixta / Comando |
| --- | ---: | ---: | ---: | ---: |
| Corta | 1/8 | 0/8 | 1/8 | 2/8 |
| Comprada | 1/8 | 1/8 | 4/8 | 5/8 |
| Preconstruida | 1/8 | 0/8 | 1/8 | 2/8 |

Todas las derrotas de la variante terminaron en el trono (casilla visible 5). Distribución por oleada: 18 (1), 19 (2), 21 (2), 22 (1), 24 (1), 25 (4), 26 (2), 27 (6), 28 (2), 30 (56).

La variante del 12% consigue que muchas más invasiones salgan de la entrada, pero esta muestra no reproduce el 60/40. Reduce la tasa del 91,7% al 19,8%. El experimento que cambió una sola variable (cura del 8% en el Asalto Final) subió al 31,3%, todavía lejos de la meta. Se conserva el 12% solicitado como configuración optativa. El control sin límites muestra que los pesos explican gran parte de la diferencia con esta política. En el siguiente banco conviene variar solo la formación de la guardia final o la distribución de recursos en salas interiores, con playtests de Windows antes de mover el valor por defecto. El CSV local conserva oleadas ganadas, sala de derrota, mínimo de PV y uso de pociones por campaña.

## Seguimiento del piso 14 y sanitizadores

La ruta nueva comprime el índice de la tabla de encuentros. Tras el Dragón, el piso visible 14 todavía podía seleccionar la tabla que solo contenía al jefe. Las salas normales, élite y malditas filtran los jefes. Cuando la tabla queda vacía, usan la siguiente tabla de enemigos comunes o, si no existe, la anterior. Se conserva el tema visual y las rutas de los guardados antiguos. La batalla del Dragón y el pacto de tres dragones tienen sus propias rutas y conservan sus encuentros.

`checkOrdinaryStoryPools` cubre los tres tipos de sala, Maldiciones 1–10, rutas nueva y antigua, el Dragón y su pacto. La suite normal y la compilada con `-fsanitize=address,undefined` terminaron con `Game checks passed` en Xvfb y con guardados desechables. La detección de fugas se desactivó para esta ejecución de SFML.

En el banco de Héroes, el Espadachín automatizado completó las 8 semillas de cada Maldición 1–10. Es una comprobación de esa política en Linux. Para Escalada se compararon tres curvas emparejadas: 5% por baja, 3% por baja, y 3% para las primeras 25 bajas seguido de 1% hasta un tope de 75 bajas. Pasaron el primer jefe 4/8, 7/8 y 8/8 respectivamente. Ninguna completó el segundo jefe. La curva jugable de Escalada sigue al 5%.

## Seguimiento del Asalto Final

Se cambió una sola variable en el banco: los PV máximos de los defensores de la guardia designada durante la oleada 30. La cura del 12%, el trono, las oleadas anteriores, los niveles, las plazas y el límite de pociones conservaron los valores de la variante 28. Cada fila repite las tres rutas, Comando/Observar y ambas tácticas. La última fila usa ocho semillas nuevas.

| Bono de PV | Victorias | Derrotas en oleada 30 | Llegadas al trono | Mediana del mínimo de PV de la Reina |
| --- | ---: | ---: | ---: | ---: |
| 28 sin bono | 19/96 | 56 | 237 | 0 |
| +30% | 34/96 | 41 | 231 | 0 |
| +60% | 54/96 | 21 | 229 | 34.5 |
| +75% | 57/96 | 18 | 225 | 65 |
| +90% | 63/96 | 12 | 218 | 145 |
| +75%, semillas nuevas | 61/96 | 13 | 256 | 53 |

La variante jugable conserva los valores originales de la 28. Estos bonos se probaron en una copia del banco de Linux. No forman parte del ejecutable. El CSV permite revisar cada ruta y cada semilla por separado.

El ZIP local `DungeonOfTheDemonQueen-defense28-floor14-preview-windows.zip` contiene el ejecutable recompilado después del arreglo del piso 14. Se verificaron su integridad, el ejecutable x86-64 de Windows y el README con CRLF. El entorno Linux carece de un Windows nativo para abrir, jugar, guardar y continuar. El ZIP de Parte 7 enlazado en el repositorio mantiene su contenido anterior.
