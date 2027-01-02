![Blood&Dragons](arte/logo.png)

# Blood&Dragons

[English](README.md) · **Español**

RPG de fantasía por turnos con mundo procedural, escrito en [Blood](https://blood-lang.org). Cada partida nace de una semilla, comienza en un pueblo pequeño y deja que el grupo decida a qué dedicarse.

El proyecto está en **pre-alpha**: se puede crear un mundo y un personaje, explorar la primera mazmorra, cumplir misiones y viajar a otros pueblos y naciones. Las versiones para Windows están en [Releases](https://github.com/dropdream/Blood-n-Dragons/releases) y sus cambios, en [CAMBIOS.md](CAMBIOS.md). Este documento distingue entre lo que se busca y lo que ya existe.

## Estado actual

![Menú inicial](docs/menu.png)

![El pueblo inicial en las cuatro culturas](docs/pueblos.png)

![Conversación en un gremio](docs/gremio.png)

![El narrador describe una sala de la cripta y ofrece opciones](docs/cripta.png)

![Una misión: el puente que guardan los muertos](docs/mision.png)

![La tirada que decide si sale bien](docs/tirada.png)

![Combate con barra de tiempo](docs/combate.png)

![Los dados de una acción, sobre la mesa](docs/dados.png)

![La herrería, con lo que cambiaría al ponerse la pieza](docs/tienda.png)

![La casa de cambios](docs/cambios.png)

![Elegir destino: cada nación tiene su peaje y su moneda](docs/viaje.png)

![La frontera con una nación amiga](docs/frontera.png)

![Una ciudad de otra nación](docs/ciudad.png)

![La enciclopedia: un objeto único y el rumor que mentía](docs/enciclopedia.png)

![Los diez objetos únicos](docs/unicos.png)

![Un monstruo de alto rango y las leyes de la Vara](docs/jefe.png)

![Mapa del mundo](docs/mundo.png)

![Elección de rasgos y ropa, con el retrato de cerca](docs/personaje.png)

![Las doce clases, con distintas razas](docs/personajes.png)

Existe:

- Creación de mundos: se eligen la semilla, los continentes (de 1 a 8) y el rango de naciones (hasta 24).
- Un planeta con climas, montañas, ríos y fronteras, que se puede girar y acercar.
- Naciones con gobierno, gobernante, señoríos, provincias o distritos, y asentamientos de seis tamaños.
- Creador de personaje con nueve razas, doce clases, rasgos, ropa inicial, atributos y retrato.
- Pueblo inicial isométrico con cuatro arquitecturas posibles: europea clásica, nórdica, de Oriente Medio y china antigua. Se anda, se habla con la gente y se visitan edificios, con miniatura, plano y una cámara que gira. Por las calles pasean vecinos, grupos y una carreta.
- Una cripta a las afueras, distinta en cada mundo: nueve salas a oscuras, cofres, trampas y un jefe con su historia. Un narrador cuenta cada escena, el grupo elige y los dados deciden. Se baja a solas o con otro aventurero.
- Combate con barra de tiempo y dados que ruedan sobre una mesa, una habilidad por clase y ataques combinados; experiencia, niveles y muerte permanente opcional.
- Veintitrés misiones de los tres gremios, que se aceptan en el tablón o en el mesón y se juegan con el narrador. Sus escenas cambian de una partida a otra, y lo que se descubre abre otras opciones.
- Más de tres millones de objetos posibles, generados por combinación y dibujados por piezas. Se compran y venden en la herrería y la tienda, se encuentran en cofres y misiones, y se ven en la figura al ponérselos.
- Diez objetos únicos, con dibujo, historia y un poder que rompe las reglas. Se llega a ellos siguiendo rumores, que pueden mentir, y textos antiguos, hasta una misión muy difícil.
- Una enciclopedia con siluetas, pistas y el mejor objeto encontrado de cada tipo.
- Peniques, bronces, platas y oros con el nombre de cada nación, o de la liga que comparte moneda. Una casa de cambios las convierte según la relación política entre naciones.
- Viajes por caminos y en barco a cualquier asentamiento del mundo, con treinta y cinco encuentros contados por el narrador y fronteras que cobran según la política. Cada lugar, de la aldea a la metrópolis, tiene su tamaño, su arquitectura, sus tiendas, sus misiones y su moneda.
- Menú inicial, hasta ocho partidas guardadas, guardado automático, créditos y opciones de ventana, teclas, idioma (español e inglés) y ritmo del juego.
- Se juega con teclado, con ratón o con los dos, y la ventana crece hasta lo que permita la pantalla.

Todavía **no** hay aventuras largas, sonido ni multijugador.

## Qué se busca

- **Mundo procedural.** El jugador elige la cantidad de continentes y el rango de naciones. El mundo incluirá asentamientos, desde aldeas hasta metrópolis, además de mazmorras y aventuras.
- **Libertad de personaje.** Nueve razas y doce clases, con ventajas e inconvenientes. Ninguna combinación estará prohibida: el juego avisará si es difícil, pero no la bloqueará.
- **Tres gremios**, con rangos propios y reputación en cada nación. Todos podrán explorar mazmorras por su cuenta:
  - **Aventureros:** limpian de monstruos las afueras, buscan tesoros y recolectan recursos.
  - **Mercenarios:** escoltan comerciantes y defienden pueblos y ciudades.
  - **Comerciantes:** recolectan materiales, venden en los mercados y amplían sus tiendas.
- **Reinos y repúblicas.** Los reinos tendrán rey o reina y nobleza alta, media y baja. Las repúblicas podrán ser senatoriales o ministeriales.
- **Tres religiones principales:** la Iglesia del Alba Redentora, el Sendero de Nahar y la Vía del Río Quieto.
- **Combate con barra de tiempo.** Cada personaje actúa cuando se llena la suya, y varios que estén listos a la vez pueden lanzar ataques combinados. La inspiración son Final Fantasy y Chrono Trigger.
- **Aventuras narradas.** Como en una partida de mesa, un narrador describe, el grupo elige y los dados deciden. Cualquiera puede añadir ya sucesos, salas, historias, misiones y encuentros de viaje con [archivos de texto](aventuras/README.md).
- **Cámara isométrica** y muerte permanente opcional, elegida al crear la partida.
- **De 1 a 6 jugadores.** Primero en local; más adelante, multijugador sin servidor dedicado, con el PC de un jugador como anfitrión encargado de guardar la partida.
- **Estética de tramado (dithering) casi monocromo:** puntos claros sobre negro, con pocos colores de significado fijo.

El diseño completo está en [DISENO.md](DISENO.md), con un resumen de [decisiones y pendientes](DISENO.md#14-decisiones-y-pendientes).

## Hoja de ruta

1. **Viabilidad:** ventana, planeta tramado, teclado y guardado. Superada.
2. **Mundo:** continentes, naciones, asentamientos y mapa navegable. Hecho, con caminos y viajes; faltan recursos y más mazmorras.
3. **Personaje y pueblo inicial:** creador, movimiento, diálogo y guardado. Hecho; faltan interiores que recorrer.
4. **Primera partida completa:** una mazmorra, combate, botín, tiendas y misiones. Hecho.
5. **Mercenarios y comerciantes:** escoltas, defensas y mercado.
6. **Mundo vivo:** política, religión, reputación y conflictos.
7. **Multijugador:** red local y, después, internet.

## Compilar en Windows

Requisitos:

- [Blood](https://blood-lang.org) **0.0.30**. El lenguaje está en pre-alpha y cambia de forma incompatible entre versiones, por lo que conviene usar exactamente esta.
- LLVM.
- Visual Studio Build Tools, con las herramientas de C++ y el SDK de Windows.

Desde la raíz del proyecto, en PowerShell:

```powershell
blood test
blood build bnd.main -o bnd.exe
.\bnd.exe
```

Por defecto se compila para el procesador de ese PC. Para repartir el ejecutable, define antes `$env:BLOOD_CPU = "generic"`.

El soporte de Blood para Windows es experimental. Por ahora, el proyecto solo se ha probado en Windows 11.

## Colaborar

Las ideas, los informes de errores y los cambios de código son bienvenidos.

1. Lee [DISENO.md](DISENO.md) para conocer la visión, las decisiones tomadas y lo que queda pendiente.
2. Escribe el código, los comentarios y los tests en inglés. Los textos del juego llevan versión en español y en inglés.
3. Para cambios grandes, abre primero una incidencia y coméntalos antes de programar.
4. Haz un fork, trabaja en una rama y comprueba que `blood test` pasa antes de abrir el pull request.
5. Si añades un recurso de terceros, anota su autoría, licencia y enlace en [CREDITOS.md](CREDITOS.md) y en `credits.blood`. Nada entra al juego sin su línea en ese archivo.

**Para colaborar no hace falta programar:** puedes [escribir tu propia aventura](aventuras/README.md) en un archivo de texto, y el juego te dice si algo falla y en qué línea.

Quien colabore aparecerá en [CREDITOS.md](CREDITOS.md) y en la ventana de créditos del juego.

## Licencia

El código se publica con licencia [MIT](LICENSE). Los recursos de terceros conservan la suya, indicada en [CREDITOS.md](CREDITOS.md).

Blood-n-Dragons es un proyecto independiente. No está afiliado a Wizards of the Coast ni a Dungeons & Dragons, ni cuenta con su respaldo o patrocinio.
