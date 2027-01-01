# Escribe tu propia aventura

[English](README.en.md)

Todo lo que cuenta el narrador de la cripta está en los archivos `.txt` de esta carpeta. Para añadir cosas no hace falta programar: crea un archivo `.txt` nuevo aquí, escribe, y el juego lo leerá al abrirse.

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
    oro 8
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

`MONSTRUO` y `CLASE` se pueden repetir: cada pieza añade frases y opciones a las que ya hay. Los demás nombres no se repiten.

`AYUDA grasa 4: La grasa prenderá enseguida.` baja en 4 la dificultad de los ardides contra ese monstruo si el grupo recuerda «grasa».

En las opciones se pueden usar `{pista}`, `{verdad}` y `{ruego}`, que son las frases de la historia que toque.

## Consecuencias

| Escribe | Qué pasa | Dónde |
|---|---|---|
| `recordar canción` | El juego recuerda «canción» hasta salir de la cripta | En todas |
| `herida 4` | Quita de 1 a 4 de vida; de 2 a 12 | En todas |
| `ruido` | Las salas vecinas se ponen alerta | Sucesos, lugares y pasos |
| `oro 12` | Da de 1 a 12 monedas; de 2 a 20 | Sucesos y lugares |
| `poción` | Da una poción | Sucesos y lugares |
| `curar` | Cura al grupo | Sucesos y lugares |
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

## Comprueba tu archivo

En el juego, abre **Opciones › Aventuras**. Vuelve a leer la carpeta y dice qué falla y en qué línea. También puedes hacerlo desde una terminal:

```powershell
.\bnd.exe revisar
```

```text
mi_aventura.txt:12: error: no conozco la palabra «oor»; ¿querías decir «oro»?
```

Una pieza con errores no se usa; el resto del archivo, sí. Ningún archivo puede ejecutar nada en tu ordenador: el juego solo entiende las palabras de esta página.

Si ya has empezado una cripta, las salas que te tocaron no cambian al añadir archivos.

## Compártela

1. Haz un fork del repositorio y añade tu archivo a esta carpeta.
2. Comprueba que no hay errores ni avisos.
3. Abre un pull request y cuenta de qué trata.

Escribe textos tuyos: no copies libros, juegos ni películas. Al colaborar aceptas la licencia MIT del proyecto. Tu nombre, o el apodo que prefieras, irá en los créditos del juego.

Quien modifique los archivos originales tiene que ejecutar después `blood run bnd.embed.main`, que actualiza la copia que el juego lleva dentro.
