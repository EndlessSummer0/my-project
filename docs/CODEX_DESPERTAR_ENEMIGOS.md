# Despertar de enemigos y soberanos

Base `822fdce`, rama `codex/despertar-enemigos`.

- **Historia:** Maldiciones 3–4 despiertan a un enemigo por combate en un 15/25 % de salas élite y malditas. En 5–6 se amplía a 30/40 % y 10/15 % de salas normales. En 7 son 60/30 % y la mitad de las semillas de minijefe. En 8 todas las élite/malditas, 75 % de las normales y todos los minijefes. En 9–10 todos los enemigos, incluidos refuerzos y jefes. La puerta advierte el estado de la sala.
- **Escalada Infinita:** Despertar total desde el segundo minijefe, a profundidad `3 * bossSpacing()`. La ruta Endless de Escalada incorpora los dos hitos de minijefe aunque las demás dificultades de Endless conservan sus jefes de siempre. Los cambios de estadísticas son +15 % de PV y +8 % de ATQ sobre los valores del encuentro, con redondeo al entero más cercano.
- **Rey Demonio:** cada invasión completa ganada da un punto maldito y cada soberano cuesta 4 puntos para evolucionar y 8 adicionales para despertar. Hazlo en el salón del trono. Los guardados existentes empiezan con cero puntos y ambos soberanos en su fase inicial. Cada sala admite un defensor despertado. Slime King, Lich y Forge Titan se despiertan por 75 DP desde Defensores tras su evolución.
- **Trono:** el Rey protege a la Reina al bajar de la mitad y, al despertar, su primer golpe fuerte eficaz puede dejar una marca que cura a la Reina cuando ella golpea al marcado. La Reina evolucionada debilita durante un turno al invasor con mayor potencia ofensiva al cruzar la mitad de PV. Su decreto despertado reduce a la mitad un golpe de habilidad. En Comando se prepara con el botón del decreto, en Observar se activa en el primer golpe de habilidad. Daily Demon King conserva el régimen anterior.
- **Arte:** 120 PNG preparados desde los originales limpios. Carga solo el reposo de los tipos presentes en exploración y las poses de combate de los oponentes actuales. Despertar no altera los eventos de impacto del motor. Regenerar con `python3 art/tools/add_awakened_enemies.py` y `tools/embed_art.cpp`.
- **Guardados:** `kingAwakening`, `kingAwakenedDefenders` y `kingAwakeningCombat` son claves independientes. Las salas de Héroes se reconstruyen con el mismo cálculo determinista del aviso. Las partidas previas conservan sus rutas y usan el Despertar al reconstruir un encuentro elegible.

## Verificación

- La suite normal y la compilada con `-fsanitize=address,undefined` imprimieron `Game checks passed` en Xvfb con guardados aislados y `ASAN_OPTIONS=detect_leaks=0`. Se cubrieron los límites de Maldición, ambas rutas de Escalada, el punto por victoria, la persistencia, los tres defensores y los efectos del trono en Comando y Observar.
- Capturas de las puertas y el trono en cuatro idiomas, y del Dragón Rojo, Magma, ambos soberanos despertados y el decreto preparado en combate.
- La regeneración de los 120 PNG produjo un encabezado embebido idéntico byte por byte. El ZIP de Windows pasó CRC e inspección de contenidos. Solo contiene el ejecutable, que importa DLL del sistema, y su README en CRLF. Quedan por probar el arranque nativo y el balance en partidas completas con el nuevo Despertar.
