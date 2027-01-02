# Escribe tu propia aventura

[English](README.en.md)

Todo lo que cuenta el narrador, en la cripta, en las misiones y en los viajes, está en los archivos `.txt` de esta carpeta. Para añadir cosas no hace falta programar: crea un archivo `.txt` nuevo aquí, escribe, y el juego lo leerá al abrirse.

## Un ejemplo completo

Guárdalo como `mi_aventura.txt`:

```text
# Lo que va detrás de una almohadilla es una nota para ti.

SUCESO El músico dormido
TEXTO: Un músico duerme abrazado a su laúd.
EN: A musician sleeps with his arms around his lute.

OPCIÓN Despertarlo con cuidado (Carisma 12)
EN: Wake him gently
  BIEN: El músico sonríe y le da a {} unas monedas.
  EN: The musician smiles and gives {} some coins.
    plata 8
    recordar canción
  MAL: El músico grita, y su grito llega lejos.
  EN: The musician screams, and it carries far.
    ruido

OPCIÓN Dejarlo dormir
EN: Let him sleep
  BIEN: {} lo tapa con una manta y sigue adelante.
  EN: {} covers him with a blanket and moves on.

SUCESO Vuelve la música
TEXTO: Alguien toca a lo lejos la canción del músico.
EN: Far away, someone plays the musician's song.
SI recuerda canción

OPCIÓN Sentarse a escuchar
EN: Sit and listen
  BIEN: Por un momento, nadie tiene miedo.
  EN: For a moment, nobody is afraid.
    curar
```

El segundo suceso solo aparece si el primero salió bien. Así se encadenan las historias.

## Cómo se escribe

- Cada pieza empieza con su tipo y su nombre: `SUCESO El músico dormido`.
- `OPCIÓN` es algo que el grupo puede intentar. Entre paréntesis va la tirada: la característica y la dificultad, de 5 a 25. Sin paréntesis, siempre sale bien.
- `BIEN` y `MAL` cuentan qué pasa. Debajo van las consecuencias, una por línea.
- `{}` o `{nombre}` es el personaje que lo intenta.
- `EN` da la traducción al inglés del texto de arriba. Si falta, el juego muestra el original y el comprobador te avisa. Si escribes en inglés, usa `ES` para el español.
- Da igual usar mayúsculas o minúsculas, tildes o no, y dejar espacios al principio. Las palabras clave también se pueden escribir en inglés.
- Una opción admite hasta 28 letras, y un texto, hasta 120.

Características: Fuerza, Destreza, Constitución, Inteligencia, Sabiduría y Carisma.

## Tipos de pieza

| Pieza | Qué es | Qué lleva |
|---|---|---|
| `SUCESO` | Algo que pasa en una sala tranquila | `TEXTO`, `SI` y opciones |
| `LUGAR` | Una sala de la cripta | `TEXTO` y opciones |
| `AMBIENTE` | Un detalle de una sala tranquila | `TEXTO` |
| `PASO` | Un obstáculo entre dos salas | Una sola opción, con tirada |
| `ACTITUD` | Qué hacen los monstruos cuando llegas | `TEXTO`, `SIGILO 12` (dificultad de acercarse en silencio), `SI` y opciones |
| `MONSTRUO` | Frases y ardides para Rata, Esqueleto, Araña, Necrófago o Cavador | Uno o varios `TEXTO`, opciones y `AYUDA` |
| `CLASE` | Lo que solo puede intentar una clase, como Bardo o Mago | Opciones |
| `HISTORIA` | Por qué cava el Cavador | `PRESAGIO`, `PISTA`, `VERDAD` y `RUEGO` |
| `MISIÓN` | Un encargo de un gremio | Se explica en [Misiones](#misiones) |
| `VIAJE` | Un encuentro en el camino a otro pueblo | Se explica en [Viajes](#viajes) |

`MONSTRUO` y `CLASE` se pueden repetir: cada pieza añade frases y opciones a las que ya hay. Los demás nombres no se repiten.

`AYUDA grasa 4: La grasa prenderá enseguida.` baja en 4 la dificultad de los ardides contra ese monstruo si el grupo recuerda «grasa».

En las opciones se pueden usar `{pista}`, `{verdad}` y `{ruego}`, que son las frases de la historia que toque.

## Consecuencias

| Escribe | Qué pasa | Dónde |
|---|---|---|
| `recordar canción` | El juego recuerda «canción». Lo de una misión también sirve en las siguientes | En todas |
| `herida 4` | Quita de 1 a 4 de vida; de 2 a 12 | En todas |
| `ruido` | Las salas vecinas se ponen alerta | Sucesos, lugares y pasos |
| `plata 12` | Da dos tiradas de 1 a 12 platas de la nación; de 2 a 20. También `bronce 12`, `penique 12` y `oro 2`, este de 1 a 3 | Sucesos, lugares y misiones |
| `poción` | Da una poción | Sucesos, lugares y misiones |
| `objeto 1` | Da un objeto generado: 1 poco común, 2 raro, 3 épico | Sucesos, lugares y misiones |
| `peaje 3` | El grupo paga 3 platas, o todo lo que lleve si no alcanza; de 1 a 20 | Misiones y viajes |
| `rumor` | Da un rumor sobre un objeto único. Puede ser falso | Sucesos, lugares, misiones y viajes |
| `inscripción` | Da un texto antiguo sobre un objeto de las religiones | Sucesos, lugares, misiones y viajes |
| `único lámpara` | Da ese objeto único: lámpara, vara, cuenco, corona, hacha, manto, botas, aguja, anillo o libro. Si alguien de ese mundo ya lo tiene, da uno épico | Misiones |
| `curar` | Cura al grupo | Sucesos, lugares y misiones |
| `mostrar` | Enseña qué hay en las salas vecinas | Sucesos y lugares |
| `pista` | Da la pista de la historia | Sucesos y lugares |
| `combate` | Empieza el combate | Monstruos, actitudes y clases |
| `sorprender` | Combate, y el grupo ataca primero | Monstruos, actitudes y clases |
| `sorprendidos` | Combate, y atacan primero ellos | Monstruos, actitudes y clases |
| `debilitar` | Combate, y empiezan heridos | Monstruos, actitudes y clases |
| `reducir` | Combate, con un monstruo menos | Monstruos, actitudes y clases |
| `vencer` | Se resuelve sin pelear | Monstruos, actitudes y clases |

## Condiciones

Debajo de `OPCIÓN`, hacen que solo aparezca esa opción. Antes de las opciones, en `SUCESO` y `ACTITUD`, afectan a toda la pieza. Si pones varias, tienen que cumplirse todas.

- `SI recuerda canción` y `SI no recuerda canción`
- `SI pista` y `SI no pista`: el grupo ya tiene la pista, o todavía no.
- `SI varios` y `SI no varios`: hay más de un monstruo, o solo uno.

## Misiones

Una misión es una cadena de escenas. Sale en el tablón de un gremio, y el juego la cuenta con el mismo narrador:

```text
MISIÓN El farol apagado
EN: The Dead Lantern
TIPO básica
GREMIO comerciantes
PAGA 8
TEXTO: El farol del camino a {pueblo} lleva tres noches apagado.
EN: The lantern on the road to {town} has been dark for three nights.

ESCENA poste
PAISAJE camino
TEXTO: Alguien ha tejido el farol por dentro.
EN: Someone has woven a web inside the lantern.

OPCIÓN Trepar al poste (Destreza 12)
EN: Climb the post
  BIEN: {} limpia el cristal y enciende la mecha.
  EN: {} cleans the glass and lights the wick.
    cumplir
  MAL: La tejedora seguía en casa.
  EN: The weaver was still at home.
    combate araña
    sorprendidos

OPCIÓN Seguir un hilo
EN: Follow a thread
  BIEN: El hilo lleva entre los árboles.
  EN: The thread leads into the trees.

ESCENA nido
PAISAJE bosque
TEXTO: Aquí está el aceite robado, envuelto en seda.
EN: Here is the stolen oil, wrapped in silk.

OPCIÓN Recuperar el aceite
EN: Take back the oil
  BIEN: Esta noche, {pueblo} verá el camino.
  EN: Tonight, {town} will see the road.
    recordar farol encendido
```

Antes de la primera escena van:

- `TIPO`: básica, historia, política, económica, religiosa o única. Las básicas vuelven a salir después de hacer otras; las únicas, mientras nadie tenga el objeto; las demás ocurren una sola vez.
- `GREMIO`: aventureros, mercenarios o comerciantes.
- `PAGA`: las platas, de 1 a 50. Las originales pagan entre 6 y 12 en el tablón, y más de 20 en el mesón.
- `MESÓN 2`: la misión se ofrece en el mesón y pide haber cumplido 2 de ese gremio. Sin esta línea, sale en el tablón.
- `TEXTO`: el resumen que se lee antes de aceptarla.
- `SI`: cuándo se ofrece. Sin condiciones, siempre.

Cada `ESCENA` lleva un nombre, su `PAISAJE` (camino, bosque, río, ruinas, cueva, pueblo, templo, campo, mar, montaña, desierto, nieve o frontera), un `TEXTO`, sus opciones y, si quieres, condiciones.

**El orden.** Tras cada opción, salga bien o mal, se pasa a la escena siguiente del archivo. Después de la última, la misión está cumplida. Estas consecuencias lo cambian:

| Escribe | Qué pasa |
|---|---|
| `ir nido` | La escena siguiente es «nido» |
| `quedarse` | El grupo sigue en la escena, sin esa opción |
| `cumplir` | La misión termina bien |
| `fracasar` | La misión termina mal y no se cobra |
| `combate araña 2` | Combate contra 1 o 2 monstruos: rata, esqueleto, araña o necrófago. A solas siempre es uno. También `matriarca`, `rey` o `campeón`, de alto rango y siempre de uno en uno |

Debajo de `combate` se puede añadir `sorprender`, `sorprendidos` o `debilitar`. Si el grupo huye o pierde, la misión queda pendiente en la misma escena.

**Que no haya dos partidas iguales.** Si varias escenas tienen el mismo nombre, en cada partida sale una de ellas.

**Nombres del mundo.** En los textos valen `{pueblo}`, `{nación}`, `{gobernante}` y `{capital}`.

**Condiciones propias de las misiones**, además de `SI recuerda`. Todas admiten `no`:

- `SI clase mago`: hay alguien de esa clase. En una opción, lo intenta esa persona y gasta energía para tener ventaja.
- `SI fe alba`, `SI fe nahar` o `SI fe río`: la religión de la nación.
- `SI reino`: la nación tiene rey o reina.
- `SI cripta`: el grupo ya ha vencido al jefe de la cripta.

Las misiones recuerdan lo aprendido en la cripta, pero la cripta no recuerda lo de las misiones.

## Viajes

Un viaje es una sola escena. El juego la elige cuando el grupo cruza ese paisaje, y después el camino continúa:

```text
VIAJE El puente nuevo
PAISAJE río
TEXTO: El puente es nuevo. El río, también: ayer no estaba aquí.
EN: The bridge is new. So is the river: it was not here yesterday.

OPCIÓN Cruzar de puntillas (Destreza 12)
EN: Tiptoe across
  BIEN: {} llega al otro lado y el puente suspira.
  EN: {} reaches the other side and the bridge sighs.
  MAL: El puente pide una disculpa, y algo más.
  EN: The bridge demands an apology, and something else.
    peaje 2

OPCIÓN Preguntar a los peces
EN: Ask the fish
  BIEN: No contestan, pero señalan un vado.
  EN: They don't answer, but they point to a ford.
```

- `PAISAJE camino` sirve para cualquier viaje por tierra; `mar`, para los que van en barco. Los demás salen solo en su terreno, salvo ruinas, cueva, pueblo, templo y campo, que pueden aparecer en cualquier camino, y frontera, que solo vale en misiones.
- Valen las consecuencias y condiciones de las misiones, menos `ir`, `cumplir` y `fracasar`. Con `SI recuerda` puedes contar qué pasó después en otro viaje.
- `{pueblo}` y `{nación}` son los del destino.
- El nombre de la pieza no se ve en el juego y no se traduce.
- La opción de dar la vuelta la añade el juego.

## Comprueba tu archivo

En el juego, abre **Opciones › Aventuras**. Vuelve a leer la carpeta y dice qué falla y en qué línea. También puedes hacerlo desde una terminal:

```powershell
.\bnd.exe revisar
```

```text
mi_aventura.txt:12: error: no conozco la palabra «oor»; ¿querías decir «oro»?
```

Una pieza con errores no se usa; el resto del archivo, sí. Ningún archivo puede ejecutar nada en tu ordenador: el juego solo entiende las palabras de esta página.

Si ya has empezado una cripta, las salas que te tocaron no cambian al añadir archivos. Si borras la misión que tenías aceptada, el juego la olvida.

## Compártela

1. Haz un fork del repositorio y añade tu archivo a esta carpeta.
2. Comprueba que no hay errores ni avisos.
3. Abre un pull request y cuenta de qué trata.

Escribe textos tuyos: no copies libros, juegos ni películas. Al colaborar aceptas la licencia MIT del proyecto. Tu nombre, o el apodo que prefieras, irá en los créditos del juego.

Quien modifique los archivos originales tiene que ejecutar después `blood run bnd.embed.main`, que actualiza la copia que el juego lleva dentro.
