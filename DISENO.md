# Blood-n-Dragons: documento de diseño (v0.1)

Marcas usadas: **[Pedido]** lo definiste tú · **[Propuesta]** lo propongo yo y puedes cambiarlo.

## 1. Visión

- **[Pedido]** RPG de fantasía inspirado en Dungeons & Dragons, con mundo procedural y libertad total como principio central.
- **[Pedido]** Se juega en local. Más adelante, multijugador en el que el PC de un jugador hostea y guarda la partida.
- **[Pedido]** La partida siempre comienza en un pueblo pequeño.
- **[Pedido]** Combate por turnos inspirado en Final Fantasy y Chrono Trigger: grupo frente a enemigos, con menú de acciones, sin cuadrícula táctica. Usa **barra de tiempo**: cada personaje actúa cuando se llena la suya, y varios listos a la vez pueden lanzar **ataques combinados**. El anfitrión decide si la barra se detiene mientras se elige una acción; en multijugador, sin pausa por defecto.
- **[Pedido]** Cámara isométrica.
- **[Pedido]** Muerte permanente opcional, elegida al crear la partida.
- **[Pedido]** De 1 a 6 jugadores por partida.
- **[Propuesta]** Exploración libre fuera de combate.

## 2. Estilo visual

La referencia no es exactamente 16-bit: es **tramado (dithering) casi monocromo**, con puntos blancos sobre negro y un color de acento.

**[Propuesta]** Reglas:

- Fondo casi negro, luz representada por densidad de puntos y grises solo para la interfaz.
- Tipografía monoespaciada y etiquetas unidas con líneas finas, como en la referencia.
- Render a baja resolución interna, escalado en múltiplos enteros para que el punto quede nítido.
- El mapa del mundo se muestra como un planeta tramado, con naciones y mazmorras señaladas.

**[Pedido]** Colores con significado fijo, sobre una base de grises y con uno o dos acentos por pantalla:

| Color | Significado |
|---|---|
| Rojo | Peligro y selección |
| Dorado | Botín, rangos y comercio |
| Azul | Magia y maná |
| Verde | Curación y veneno |

En los retratos, el rojo también aparece en telas y en el pelo pelirrojo.

El juego calcula una imagen en grises y le aplica el tramado al final. Así, un mismo sistema sirve para planeta, pueblos, mazmorras y retratos.

Los personajes se esculpen por cálculo, sin imágenes: un esqueleto con las proporciones de cada raza se recubre de volúmenes que se funden entre sí, y cada punto recibe luz, sombra y contorno antes del tramado. `figure` hace cuerpo y ropa; `face`, la cabeza; `gear`, el equipo; `sculpt` los dibuja.

## 3. Generación del mundo

**[Pedido]** El jugador elige la cantidad de continentes y el rango de naciones; el mundo incluye mazmorras y aventuras.

**[Propuesta]** Todo parte de una semilla. Orden de generación:

1. Continentes, relieve, clima, ríos y biomas.
2. Naciones y fronteras, respetando montañas y ríos.
3. Gobierno, división política y religión.
4. Asentamientos y caminos.
5. Recursos y comercio.
6. Facciones, conflictos y monstruos.
7. Mazmorras y aventuras.
8. Pueblo inicial: pequeño, con trabajo para los tres gremios y una mazmorra fácil cerca.

Las mazmorras y los interiores se generan al visitarlos, a partir de la semilla. El guardado contiene la semilla, la versión del generador y los cambios hechos por los jugadores.

**Hecho (generador 2):** continentes, relieve, climas, ríos, naciones, fronteras, gobiernos, división política, asentamientos y pueblo inicial. Faltan religiones, caminos, recursos, facciones y mazmorras.

- Límites: de 1 a 8 continentes y de 1 a 24 naciones. Con menos naciones que continentes, los sobrantes quedan como tierra salvaje.
- Las montañas y los ríos frenan la expansión de las naciones, así que muchas fronteras los siguen.
- Cada asentamiento pertenece a un señorío, provincia o distrito. En los reinos, las casas que gobiernan a más población son las de mayor rango.
- Si cambia el generador, las partidas de una versión anterior no se abren, porque darían otro mundo.

### Asentamientos [Pedido]

Aldea → poblado pequeño → poblado mediano → ciudad pequeña → ciudad mediana → metrópolis.

El tamaño determina qué gremios, mercado, templos y edificios existen.

### Gobiernos [Pedido]

| Tipo | Autoridad | División |
|---|---|---|
| Reino | Rey o reina | Nobleza alta, media y baja; cada casa controla un grupo de ciudades |
| República senatorial | Senado | Provincias con senadores |
| República ministerial | Primer ministro | Distritos con representantes |

La correspondencia de la división republicana (provincias y distritos) es **[Propuesta]**.

### Religiones

**[Pedido]** Tres religiones principales, inspiradas en el cristianismo, el islam y el taoísmo/budismo. **[Propuesta]** Nombres e ideas originales:

| Religión | Inspiración | Idea central | Organización |
|---|---|---|---|
| **La Iglesia del Alba Redentora** | Cristianismo | Redención, compasión y sacrificio | Catedrales, órdenes y clero jerárquico |
| **El Sendero de Nahar** | Islam | Un único creador, disciplina, caridad y peregrinación | Casas de oración y eruditos, sin jerarquía central |
| **La Vía del Río Quieto** | Taoísmo/budismo | Equilibrio, desapego y armonía | Monasterios y maestros errantes |

Ninguna es «la mala»: todas tienen gente virtuosa, corrupta y corriente.

## 4. Personajes

**[Pedido]** Cualquier raza puede elegir cualquier clase. El juego avisa si la combinación es difícil, pero nunca la bloquea.

**Hecho:** creador con raza, clase, aspecto, atributos, nombre y ficha.

- **[Pedido]** El personaje se ve de cuerpo entero, con selector de rasgos y ropa inicial, y un acercamiento para la fotografía de retrato.
- Rasgos: piel, complexión, peinado, color de pelo, barba, ropa y tocado. No cambian las reglas. La raza y la clase proponen un aspecto de partida.
- **[Propuesta]** Atributos: 27 puntos para repartir entre 8 y 15, con un reparto recomendado por clase.
- Por ahora solo tienen efecto las bonificaciones, la vida, la defensa, el paso, la carga y las salvaciones de la ficha. Los demás pros y contras son texto hasta que exista el sistema al que afectan.
- Cada partida tiene un solo personaje.

### Razas

Las bonificaciones provienen del SRD de 2014, consultado en [dnd5eapi.co](https://www.dnd5eapi.co/api/2014/races). Los **contras son [Propuesta]**, porque en el SRD casi no hay penalizaciones.

| Raza | Bonificación | Pros | Contra propuesto |
|---|---|---|---|
| Humano | +1 a todo | Versátil | Sin visión en la oscuridad ni rasgo especial |
| Elfo | +2 DES | Visión en la oscuridad, sentidos agudos | Menos vida máxima |
| Enano | +2 CON | Visión en la oscuridad, resiste veneno | Más lento |
| Mediano | +2 DES | Suerte, valentía, agilidad | Lento; no maneja bien armas pesadas |
| Gnomo | +2 INT | Visión en la oscuridad, resiste magia mental | Lento; poca capacidad de carga |
| Semielfo | +2 CAR, +1 a otras dos | Social y flexible | Reputación inicial menor en naciones cerradas |
| Semiorco | +2 FUE, +1 CON | Golpes brutales, resiste caer a 0 de vida | Peores precios y trato inicial |
| Dracónido | +2 FUE, +1 CAR | Aliento y resistencia elemental | Sin visión en la oscuridad; armaduras más caras |
| Tiflin | +2 CAR, +1 INT | Resiste fuego, magia innata | Desconfianza religiosa inicial |

El SRD 5.2 sustituye semielfo y semiorco por orco y goliat, que pueden añadirse después.

### Clases

Datos del [SRD de 2014](https://www.dnd5eapi.co/api/2014/classes). Los papeles son un resumen propio.

| Clase | Dado de vida | Atributos clave | Papel |
|---|---|---|---|
| Bárbaro | d12 | FUE | Daño cuerpo a cuerpo y aguante |
| Guerrero | d10 | FUE o DES | Combatiente versátil |
| Paladín | d10 | FUE, CAR | Guerrero sagrado |
| Explorador | d10 | DES, SAB | Rastreo y naturaleza |
| Bardo | d8 | CAR | Apoyo y trato social |
| Clérigo | d8 | SAB | Curación y magia divina |
| Druida | d8 | SAB | Magia natural |
| Monje | d8 | DES, SAB | Combate sin armas |
| Pícaro | d8 | DES | Sigilo y habilidades |
| Brujo | d8 | CAR | Magia por pacto |
| Hechicero | d6 | CAR | Magia innata |
| Mago | d6 | INT | Magia estudiada |

## 5. Gremios

**[Pedido]** Tres oficios, cada uno con reputación por nación. Todos pueden explorar mazmorras por su cuenta.

| Nivel | Aventureros | Mercenarios | Comerciantes [Propuesta] |
|---|---|---|---|
| 1 | F | Roca | Buhonero |
| 2 | E | Cobre | Tendero |
| 3 | D | Hierro | Mercader |
| 4 | C | Plata | Negociante |
| 5 | B | Oro | Magnate |
| 6 | A | Adamantio | Príncipe mercante |

Los extremos F–A y Roca–Adamantio son **[Pedido]**; los materiales intermedios, **[Propuesta]**.

- **Aventureros:** limpiar de monstruos las afueras, buscar tesoros y recolectar recursos para poblados pequeños.
- **Mercenarios:** escoltar comerciantes y defender pueblos y ciudades de facciones o criaturas.
- **Comerciantes:** recolectar materiales, vender en el mercado central y comprar edificios mayores para sus tiendas.

**[Propuesta]** Conexiones y reglas:

- Los oficios se alimentan entre sí: una caravana de un comerciante genera una escolta para mercenarios, y un camino infestado genera un encargo para aventureros.
- El rango es personal y vale en todo el mundo; la reputación es distinta en cada nación.
- Los comerciantes ascienden por volumen comercial, propiedades y contratos cumplidos, no por combate.

### Gremio compartido y afinidades

- **[Pedido]** Si todo el grupo pertenece al mismo gremio, recibe la bonificación de la tabla. También se pueden mezclar gremios, pero sin ella.
- **[Pedido]** En un grupo mixto, cada jugador puede usar los edificios de su gremio y aceptar sus misiones exclusivas, pero estas pagan x0,5.
- **[Propuesta]** En ese caso, las misiones normales del gremio se pagan completas.

| Gremio | Bonificación de grupo **[Pedido]** | Edificios **[Pedido]** |
|---|---|---|
| Comerciantes | x1,5 de dinero en las misiones completadas del gremio | Tiendas con NPC contratados que generan riqueza pasiva; antes hay que comprar bodegas |
| Mercenarios | x1,5 en misiones de defensa de poblados, ciudades o naciones, y acceso exclusivo a misiones de los ejércitos nacionales | Campo de entrenamiento, único, en ciudades medianas y metrópolis: usarlo sube un poco los atributos |
| Aventureros | Misiones exclusivas del gremio y encargos personales de nobles, senadores o ministros | Guarida, única: almacén, armería y mejores precios al comprar y vender objetos de aventuras |

- **[Propuesta]** Equilibrio: la mejora del campo de entrenamiento tiene un tope, y las tiendas pagan sueldos y abastecimiento.
- **[Pedido]** Ningún gremio prohíbe razas ni clases; algunas encajan mejor y tienen ventajas. Afinidades acordadas:

| Gremio | Afines | Ventaja |
|---|---|---|
| Comerciantes | Humanos y enanos; bardo y pícaro | Generan más riqueza o tienen más fácil el trato con NPC |
| Aventureros | Elfos, medianos y gnomos; explorador, druida, mago y pícaro | Encuentran más tesoros y recursos |
| Mercenarios | Semiorcos, dracónidos y enanos; guerrero, bárbaro y paladín | Cobran más por escoltas y defensas |

### Riqueza

**[Pedido]** Además de la reputación por nación, cuentan la **riqueza de cada jugador** y la **riqueza del grupo**.

**[Propuesta]** La riqueza personal suma dinero, bienes y propiedades. La del grupo es una bolsa común, a la que cada jugador aporta lo que quiere, más lo que compren juntos. Las dos influyen en el trato de los NPC y en los encargos que se ofrecen.

## 6. Multijugador

**[Pedido]** Sin servidor dedicado: un PC hostea y guarda.

**[Propuesta]** El juego local usa desde el primer día la misma estructura: la interfaz envía *acciones*, la simulación las valida y devuelve *eventos*. Así, el multijugador cambia el transporte, no las reglas.

- El host tiene la única versión válida del mundo, tira los dados y guarda.
- Primero, red local. Por internet hará falta abrir un puerto o usar una VPN tipo Tailscale: sin ningún servidor, no siempre se puede conectar directamente.

## 7. Menús y opciones

**[Pedido]** Menú inicial, ya hecho:

- **Nueva partida:** solitario y multijugador. El multijugador aparece como no disponible.
- **Partidas guardadas:** hasta ocho; se abren o se borran desde la lista.
- **Opciones:** ventana, sonido, idioma (español e inglés) y teclas. El sonido todavía no tiene ajustes, porque el juego no suena.
- **Créditos** y **Salir**.

## 8. Tecnología: Blood

Según [su repositorio](https://github.com/anomalyco/blood), Blood compila a código nativo y a WebAssembly y usa licencia MIT.

**A favor:** es nativo en Windows, puede llamar a bibliotecas de C y documenta archivos y TCP.

**Riesgos:**

- Está en **pre-alpha temprana**, con cambios incompatibles entre versiones. Hay que fijar una versión.
- Su soporte para Windows es **experimental**.
- No encontramos motor de juegos, ejemplo 2D ni prueba de que funcione con SDL o raylib.
- La biblioteca estándar incluye azar con semilla (`std.rand.seeded`), pero usamos uno propio para que una actualización de Blood no cambie los mundos guardados.

**[Propuesta]** Arquitectura:

- `sim`: reglas, mundo, personajes y gremios. Blood puro, sin gráficos.
- `render`: escena en grises y tramado.
- `platform`: ventana, teclado y sonido mediante C propio; raylib o SDL si el sonido o los mandos lo piden.
- `net`: más adelante.

**Prueba de viabilidad: superada el 1 de enero de 2027** con Blood 0.0.30 en Windows 11. Abre una ventana, dibuja el planeta tramado a partir de una semilla, lee el teclado, guarda y recupera la partida. La ventana usa un archivo propio en C (`platform/window_win.c`), sin raylib. Faltan por probar sonido y red.

## 9. Etapas

1. **Viabilidad:** superada.
2. **Mundo:** continentes, naciones, asentamientos y mapa navegable. Hecho, salvo religiones, caminos, recursos y mazmorras.
3. **Personaje y pueblo inicial:** creador, movimiento, diálogo y guardado. Creador y menú, hechos; falta el pueblo.
4. **Primera partida completa:** una mazmorra, combate, botín y misiones de aventurero.
5. **Mercenarios y comerciantes:** escoltas, defensas, mercado y tiendas.
6. **Mundo vivo:** política, religión, reputación y conflictos.
7. **Multijugador:** red local y después internet.

## 10. Licencia del contenido

Las reglas del SRD 5.1 y 5.2 se publican con [CC-BY-4.0](https://www.dndbeyond.com/srd), que exige atribución. El texto de atribución está en `CREDITOS.md`. Usaremos solo contenido del SRD o propio, sin la marca «Dungeons & Dragons».

## 11. Música

Se necesita música distinta para pueblo, exploración, mazmorra, combate, jefe y victoria. Fuentes revisadas el 1 de enero de 2027:

| Fuente | Licencia que declara | Crédito | Uso previsto |
|---|---|---|---|
| [HydroGene, 28 temas 16-bit](https://hydrogene.itch.io/high-quality-16-bit-music) | CC0 | No exige | Base principal |
| [Tallbeard, Music Loop Bundle](https://tallbeard.itch.io/music-loop-bundle) | CC0 | No exige | Complemento chiptune |
| [xDeviruchi, 22 temas 16-bit](https://xdeviruchi.itch.io/16-bit-fantasy-adventure-music-pack) | Propia: permite uso comercial, prohíbe redistribuir | No exige | Reserva; no subir los archivos a un repositorio público |
| [alkakrab, jefes](https://alkakrab.itch.io/fantasy-boss-battle-music-pack-vol-2) | Sin licencia formal; declara uso comercial gratis | No lo indica | Reserva; pedir confirmación escrita |
| [Scott Buckley](https://www.scottbuckley.com.au/library/) | CC BY 4.0 | **Obligatorio** | Escenas orquestales |
| [Kevin MacLeod](https://incompetech.com/music/royalty-free/faq.html) | CC BY 4.0 | **Obligatorio** | Reserva |

Por cada tema que entre al juego se guardarán autor, enlace, licencia y fecha de descarga en `CREDITOS.md`.

## 12. Créditos

- **[Pedido]** El juego tendrá una ventana de créditos con todo lo que usemos: música, reglas, herramientas y cualquier otro recurso.
- **[Pedido]** Si el proyecto se publica en GitHub, incluirá a quienes colaboren.
- **[Propuesta]** `CREDITOS.md` y la ventana del juego dicen lo mismo, y un test lo comprueba. Nada entra al juego sin su línea ahí.
