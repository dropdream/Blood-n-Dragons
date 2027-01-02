# Blood&Dragons: documento de diseño

El juego se llama **Blood&Dragons**. El repositorio y el ejecutable usan `Blood-n-Dragons` y `bnd` porque son más fáciles de escribir.

Marcas usadas: **[Pedido]** lo definiste tú · **[Propuesta]** lo propongo yo y puedes cambiarlo.

## 1. Visión

- **[Pedido]** RPG de fantasía inspirado en Dungeons & Dragons, con mundo procedural y libertad total como principio central.
- **[Pedido]** Se juega en local. Más adelante, multijugador en el que el PC de un jugador hostea y guarda la partida.
- **[Pedido]** La partida siempre comienza en un pueblo pequeño.
- **[Pedido]** Combate por turnos inspirado en Final Fantasy y Chrono Trigger: grupo frente a enemigos, con menú de acciones, sin cuadrícula táctica. Usa **barra de tiempo**: cada personaje actúa cuando se llena la suya, y varios listos a la vez pueden lanzar **ataques combinados**. El anfitrión decide si la barra se detiene mientras se elige una acción; en multijugador, sin pausa por defecto.
- **[Pedido]** Cámara isométrica.
- **[Pedido]** Muerte permanente opcional, elegida al crear la partida.
- **[Pedido]** De 1 a 6 jugadores por partida.
- **[Pedido]** Dentro de los asentamientos, movimiento libre. Fuera, el juego hace de máster: el grupo decide la ruta y los dados resuelven encuentros, clima y sucesos.

## 2. Estilo visual

La referencia no es exactamente 16-bit: es **tramado (dithering) casi monocromo**, con puntos blancos sobre negro y un color de acento.

**[Propuesta]** Reglas:

- Fondo casi negro, luz representada por densidad de puntos y grises solo para la interfaz.
- Tipografía monoespaciada y etiquetas unidas con líneas finas, como en la referencia.
- Render a baja resolución interna, escalado en múltiplos enteros para que el punto quede nítido.
- **[Pedido] Hecho:** la ventana admite cualquier múltiplo de 480 x 270 que quepa en la pantalla: hasta 2400 x 1350 en un monitor de 2560 x 1600, y 3840 x 2160 a pantalla completa en uno 4K. La imagen interna no cambia, así que se ve más grande, no con más detalle.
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

El escenario del pueblo son triángulos con profundidad en proyección isométrica (`mesh`), con ladrillo, paja, teja o entramado dibujados por fórmula. Se pinta una sola vez al llegar; después solo se mueven las figuras. En el pueblo y en su plano, el jugador lleva una marca verde.

**[Pedido]** Logotipo «Blood&Dragons», hecho en VectorCraft: el original está en `arte/`. `herramientas/logo.py` lo pasa a trama y genera `logo.blood`. Aparece en la presentación y en el menú inicial, donde un grupo lucha contra un dragón.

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

**Hecho (generador 3):** continentes, relieve, climas, ríos, naciones con su cultura, fronteras, gobiernos, religión de cada nación, división política, asentamientos y caminos. Faltan recursos, facciones y más mazmorras: solo existe la cripta del pueblo inicial.

- Límites: de 1 a 8 continentes y de 1 a 24 naciones. Con menos naciones que continentes, los sobrantes quedan como tierra salvaje.
- Las montañas y los ríos frenan la expansión de las naciones, así que muchas fronteras los siguen.
- Cada asentamiento pertenece a un señorío, provincia o distrito. En los reinos, las casas que gobiernan a más población son las de mayor rango.
- Si cambia el generador, las partidas de una versión anterior no se abren, porque darían otro mundo.

### Asentamientos [Pedido]

Aldea → poblado pequeño → poblado mediano → ciudad pequeña → ciudad mediana → metrópolis.

Lo que hay en cada tamaño:

| | Aldea y poblado pequeño | Poblado mediano | Ciudades y metrópolis |
|---|---|---|---|
| Gremios | **Tablón del pueblo**: misiones de los tres gremios mezcladas | Tres sedes | Tres sedes |
| Templo | Según la religión local | Según la religión local | Varios, y mayores |
| Mercado | Algún puesto | Plaza | Uno o varios, según el tamaño |
| Seguridad | Casa de la guardia y guardia en la entrada | Casa de la guardia y guardia en la entrada | Patrullas, cuartel de la guardia, cuartel del ejército (mayor) y torres |

En todos hay personas fijas que atienden los edificios y otras que recorren las calles, solas, en grupo o con carretas. El pueblo inicial es una excepción: aunque es pequeño, tiene las tres sedes.

**Hecho:** los seis tamaños se generan al visitarlos, siempre iguales para la misma semilla, con la arquitectura de su cultura y el templo de su religión. La aldea tiene templo, guardia, mesón, un puesto que hace de tienda y el tablón. El poblado pequeño añade ayuntamiento, herrería y tienda; el mediano, los gremios y la casa de cambios. Las ciudades suman cuartel, torres y patrullas, y las mayores, cuartel del ejército y un templo más grande. Falta que las ciudades tengan varios templos y mercados.

### Caminos y viajes

**Hecho:**

- **Caminos.** Unen cada asentamiento con sus vecinos y rodean montañas. Los puertos tienen barcos a otros continentes. La mayoría de los tramos duran de uno a cinco días.
- **Partir.** Al salir del pueblo, «Viajar» enseña los destinos vecinos, su nación, su relación con la actual, el peaje y su moneda. Desde el mapa se puede elegir un lugar lejano, y el juego marca el primer tramo. A pie no se paga; el barco cuesta 2 platas por persona y día.
- **Por el camino.** El narrador cuenta de uno a tres encuentros según la duración y el paisaje. El grupo elige y los dados deciden. Se puede dar la vuelta. Los últimos ocho encuentros no se repiten.
- **Fronteras.** Entre aliadas se pasa gratis; amigas, neutrales, rivales y enemigas cobran 1, 3, 6 y 10 platas. También se puede convencer al puesto o pasar sin ser visto, pero fallar cuesta el doble.
- **Llegar.** El grupo descansa. La primera visita da experiencia. Las tiendas, las misiones y la moneda son las de allí, y la reputación en los gremios se cuenta por nación.
- **Lo que se queda.** Una misión aceptada espera en su pueblo, y el acompañante, donde se separó del grupo. La cripta sigue en el pueblo inicial.
- **Derrota.** El grupo despierta en el templo del lugar de donde salió, con la mitad del dinero.

### Culturas y arquitectura

**[Pedido]** La arquitectura da identidad a cada nación. Hay cuatro, y cada una tiene también sus nombres y su vegetación:

| Cultura | Referencias históricas | En el juego |
|---|---|---|
| Europa clásica | Casas de entramado inglesas con [planta alta en voladizo](https://en.wikipedia.org/wiki/Wealden_hall_house), iglesias de piedra | Zócalo de piedra, entramado, paja o teja, torre con rosetón |
| Norte de Europa | [Casas largas](https://hurstwic.org/history/articles/daily_living/text/longhouse.htm), [iglesias de madera noruegas](https://en.wikipedia.org/wiki/Stave_church) | Troncos, turba, tejuela, almacenes elevados, cabezas de dragón |
| Oriente Medio | [Yazd](https://whc.unesco.org/en/list/1544) y las casas con patio de [El Cairo](https://en.wikipedia.org/wiki/Residential_architecture_in_Historic_Cairo) | Adobe, azoteas, arcos apuntados, cúpulas, celosías, torres de viento |
| China antigua | Dinastía Song: [Yingzao Fashi](https://en.wikipedia.org/wiki/Yingzao_Fashi) y [tejados de aleros levantados](https://en.wikipedia.org/wiki/East_Asian_hip-and-gable_roof) | Plataforma, columnas, ménsulas, tejado curvo, pagoda |

### Vida en los asentamientos

**Hecho:** en todos se anda, se habla y se visitan edificios. En el pueblo inicial hay calles, plaza, mercado, trece edificios con alguien que los atiende, casa de la guardia, seis personas fijas en la calle, seis que pasean (dos solas, un grupo de tres y quien tira de la carreta) y un templo con el estandarte de su religión. Todo sale de la semilla. Se anda con las flechas, se habla y se entra con Entrar. Hay miniatura arriba a la izquierda y plano completo. La posición se guarda. La cámara gira en cuartos de vuelta; las flechas y el plano giran con ella.

**[Pedido]** Pendiente:

- La miniatura mostrará también a los compañeros, y en el plano se podrán fijar puntos de reunión.
- Cada acción ante un NPC será individual o exigirá una votación del grupo.
- En el mundo habrá casas en venta. Se podrán decorar con muebles, arte y otros objetos.

**[Pedido]** Votaciones aprobadas: hablar, comprar para uno mismo y entrar en una casa son acciones individuales. Aceptar misiones de grupo, gastar la bolsa común, viajar y empezar una pelea requieren votación. Con empate no se hace nada.

### Lore del mundo [Pedido]

- **Dioses primordiales.** Crearon a los dragones y a los demonios para equilibrar el universo.
- **Dragones de la creación.** Cada uno habla un lenguaje antiguo del que nacieron las religiones.
- **Demonios.** Se oponen a la creación.
- **Naciones.** Guerras, alianzas y otros conflictos entre ellas.

El gran lore es **fijo**: dioses, dragones, demonios y creación son los mismos en todas las partidas. Lo que cambia es qué misiones, rutas y textos salen en cada una.

Las misiones se escriben siempre a partir de este lore y en cantidad suficiente, con tantas rutas y textos que sea casi imposible jugar dos partidas iguales.

Este lore da forma a las misiones y aventuras, que llevan a varios **finales de juego**:

- Finales económicos.
- Finales de lore.
- Otros finales.

**[Propuesta]** Como hay tres religiones, habría tres dragones de la creación, uno por lengua antigua. Aprender esa lengua permitiría leer los textos que llevan a la misión oculta de cada religión. Alcanzar un final no cerraría la partida: se podría seguir jugando en el mismo mundo.

### Generación de lugares [Pedido]

Mazmorras, escenarios, pueblos, ciudades y metrópolis se generan al visitarlos por primera vez, y su distribución queda guardada.

Cada tipo sigue sus propias reglas. Una ciudad, por ejemplo, tiene siempre casas señoriales o un centro cívico, una catedral, iglesias, mercado, casas de gremios, casas a la venta y un corredor de propiedades.

**[Propuesta]** Como el lugar sale de una semilla, basta con guardar la semilla y lo que cambie: casas vendidas, cofres abiertos o decoración. Además de los edificios obligatorios, cada lugar tendría otros opcionales que lo hagan distinto. Los más pequeños siguen teniendo solo el «Tablón del pueblo».

### Misiones y aventuras [Pedido]

Las misiones se agrupan en cinco conjuntos:

- **Básicas**, que encargan los habitantes.
- **De historia.**
- **Políticas.**
- **Económicas.**
- **Religiosas.**

Una **aventura** es una sucesión de misiones que narra una historia hasta un objetivo final económico, político, religioso o de lore. Todo se puede entrelazar.

**Primeras misiones [Hecho].** Hay trece en `aventuras/misiones.txt`: tres por gremio en el tablón, una por gremio en el mesón y una oculta. Todavía no forman aventuras largas. Otras diez, en `aventuras/unicos.txt`, llevan a los objetos únicos.

- Una misión es una cadena de escenas con paisaje propio, opciones, dados y combates. Un fallo no la detiene: trae un contratiempo.
- Varias escenas tienen versiones distintas, que salen por sorteo o según la religión y el gobierno de la nación.
- El mundo recuerda lo que descubre el grupo, también en la cripta, y eso abre opciones. Quien conserva la escritura antigua ve en el tablón una misión que nadie más ve.

**[Propuesta]** Por revisar tras jugarlas:

- Se lleva una misión cada vez. Se puede volver al pueblo y seguir luego en la misma escena; huir o perder un combate tampoco la cancela.
- Las básicas vuelven a salir tras hacer otras; las demás ocurren una sola vez.
- El tablón da 50 de experiencia y de 6 a 12 platas, salvo la oculta, que da 25; el mesón, 100 y de 20 a 24. El acompañante se lleva su mitad.
- El mesón abre sus misiones con dos cumplidas para ese gremio. Ese recuento es, por ahora, toda la reputación. Un personaje nuevo empieza de cero, pero el mundo recuerda lo ocurrido.
- Los multiplicadores de paga por pertenecer al gremio llegarán con los rangos.
- En una simulación de 39 misiones por clase, con decisiones al azar y a nivel 1, a solas se completa entre el 59 % y el 97 %, y en compañía, entre el 87 % y el 100 %.

**[Propuesta]** Una misma misión puede servir a varias aventuras, y lo que se hace en una línea tiene consecuencias en las demás.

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

**Hecho:** cada nación tiene su religión, casi siempre la más cercana a su cultura y una de cada cinco veces otra. De momento solo cambia el estandarte del templo y lo que se dice en él.

#### Afinidad religiosa

**[Pedido]** La religión se elige al crear el personaje y da afinidad en el lugar donde aparece. Durante la partida puede cambiar mediante misiones, decisiones y dados. Hay que definir cómo funcionan los grupos mixtos y los de una sola religión, entre ellos, en los lugares que visitan y con los NPC.

**[Pedido]** Reglas aprobadas el 1 de enero de 2027, todavía sin programar:

- **Elección.** Las tres religiones o ninguna. El mundo ya está creado, así que el juego dice cuál es la del pueblo inicial antes de elegir.
- **Devoción de 0 a 100.** Sube con misiones del templo, peregrinaciones y actos acordes; baja con los contrarios. Nadie queda excluido de ningún sitio solo por su religión.
- **Conversión.** Nunca es automática: la ofrece un suceso importante y la acepta o rechaza el jugador. Una tirada de Sabiduría decide cuánta devoción conserva. Cambiar a menudo resta credibilidad.

| Grupo | Entre ellos | En lugares de su religión | En lugares de otra |
|---|---|---|---|
| **Una sola religión** | Rezo común al descansar: pequeña curación | Mejor trato, misiones propias del templo | Trato más frío al principio; se compensa con reputación |
| **Mixto** | Sin penalización; surgen conversaciones y a veces desacuerdos que se resuelven con una votación o una tirada | Habla mejor quien comparte la religión | Casi siempre hay alguien que puede mediar; acceso a misiones entre religiones |

- Cada NPC mira a quien le habla, no al grupo entero. Las personas muy devotas reaccionan más, y a muchas les da igual.
- La religión cuenta menos que la reputación: ayuda a empezar, pero no decide.

## 4. Personajes

**[Pedido]** Cualquier raza puede elegir cualquier clase. El juego avisa si la combinación es difícil, pero nunca la bloquea.

**Hecho:** creador con raza, clase, aspecto, atributos, nombre y ficha.

- **[Pedido]** El personaje se ve de cuerpo entero, con selector de rasgos y ropa inicial, y un acercamiento para la fotografía de retrato.
- Rasgos: piel, complexión, peinado, color de pelo, barba, ropa y tocado. No cambian las reglas. La raza y la clase proponen un aspecto de partida.
- **[Propuesta]** Atributos: 27 puntos para repartir entre 8 y 15, con un reparto recomendado por clase.
- En la cripta ya cuentan los atributos, la vida, la defensa, el paso lento, la visión en la oscuridad y estos rasgos: suerte del mediano, aguante y críticos del semiorco, aliento del dracónido, resistencia al veneno del enano y a la parálisis del elfo. Los demás pros y contras son texto hasta que exista el sistema al que afectan.
- Cada partida tiene un solo personaje propio, más el acompañante de la cripta.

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

## 5. Mazmorras, combate y objetos

### La cripta vieja

**Hecho.** Al salir del pueblo se elige el camino: la cripta, el mapa o volver. La cripta sale de la semilla: nueve salas unidas por pasillos, siete grupos de monstruos, cuatro cofres y, en la sala más honda, el Cavador, que es quien pica piedra por las noches.

- **[Pedido]** Dentro no hay movimiento libre, como en una mesa de D&D: el narrador describe, el grupo elige, los dados deciden y las figuras caminan solas. El pueblo sí se recorre con libertad.
- Solo se ve lo que alumbra la antorcha; las razas que ven en la oscuridad alcanzan más lejos. Lo ya visto queda en penumbra y en la miniatura.
- Volver al pueblo lo recupera todo. Lo vencido y lo abierto no reaparece.

#### El narrador

**Hecho.** Cada opción con riesgo muestra su atributo y su dificultad.

- **Tirada:** un d20, más el atributo, más 2 si es propio de la clase. El 20 natural siempre sale bien y el 1, mal.
- **Ayuda:** con compañía se elige quién tira. Si el otro ayuda hay ventaja (dos d20 y cuenta el mejor), pero el riesgo es de los dos.
- **Un fallo nunca bloquea:** trae un contratiempo, como una herida, ruido que alerta a la sala vecina o un combate en desventaja. Cada intento se gasta.
- **Ante los monstruos** se puede atacar de frente, acercarse en silencio, usar un ardid según el monstruo o una idea propia de la clase. Según el resultado, el combate empieza con sorpresa, con enemigos heridos, en desventaja o no empieza. Evitar la pelea da la misma experiencia.
- **La trama** sale de la semilla: uno de cuatro motivos por los que cava el Cavador, diez tipos de sala, cinco actitudes de los monstruos y pasos cortados. Hay una pista en cada cripta; con ella se puede convencer al jefe sin luchar.
- **Lo hecho en una sala cuenta en otra:** tocar la campana calma a los esqueletos, vaciar la cisterna seca las telas de araña, la grasa arde contra las ratas y las esporas atraen al necrófago.

Las reglas siguen el SRD 5.1: el director elige atributo y dificultad, ayudar da ventaja y un fallo puede ser un avance con un contratiempo. Las dificultades van de 7 a 14, más bajas que la media del SRD (15), porque es la primera aventura.

#### Aventuras de la comunidad

**[Pedido]** Que cualquiera pueda añadir sucesos, misiones y consecuencias al juego, casi como mods, y que el repertorio crezca siempre para que no se agote.

**Hecho.** Las escenas de la cripta y las misiones están en `aventuras/`, en archivos de texto que el juego lee al arrancar:

```text
SUCESO El perro del enterrador
TEXTO: Un perro flaco vigila una puerta que ya no existe.
EN: A thin dog guards a door that is no longer there.

OPCIÓN Ganarse su confianza (Sabiduría 12)
EN: Earn its trust
  BIEN: El perro lame la mano de {} y olfatea cada salida.
  EN: The dog licks {}'s hand and sniffs at every exit.
    mostrar
  MAL: El perro muerde a {} y se pierde en la oscuridad.
  EN: The dog bites {} and vanishes into the dark.
    herida 4
```

- Hay nueve tipos de pieza: historia, lugar, ambiente, actitud, monstruo, clase, paso, suceso y misión. La guía está en [aventuras/README.md](aventuras/README.md), en español y en inglés.
- Condiciones y consecuencias salen de una lista que el juego conoce: no se ejecuta código ajeno.
- El comprobador dice qué falla y en qué línea, desde **Opciones › Aventuras** o con `bnd.exe revisar`. `blood test` revisa también las aventuras del repositorio.
- El juego lleva dentro una copia de los archivos originales (`base.blood`), por si la carpeta falta. Se actualiza con `blood run bnd.embed.main`.
- Una cripta empezada conserva sus salas aunque se añadan archivos. Las partidas de la v0.2.0 siguen donde estaban.

**[Propuesta]** Después:

- Que el juego recuerde qué piezas han salido ya, para tardar en repetirlas.
- Aventuras que enlacen misiones, con este mismo formato.

**[Propuesta]** Por revisar tras jugarla:

- **Acompañante.** Un aventurero espera en la cripta y cubre lo que falta al personaje: cura o combate. Lo maneja el jugador, pide la mitad del dinero y permite los ataques combinados. También se puede bajar a solas; entonces cada grupo tiene un monstruo menos.
- **Derrota.** Sin muerte permanente, se despierta en el templo con la mitad del dinero. Con ella, se pierden el personaje y su acompañante cuando cae todo el grupo; el mundo sigue y se crea otro. Quien cae en un combate que el grupo gana, se levanta con poca vida.
- **Niveles.** La experiencia necesaria es la del SRD. De momento se llega al quinto.

### Combate

**Hecho** con las reglas pedidas: barra de tiempo, ataques combinados y pausa al elegir, que se decide al crear la partida junto con la muerte permanente.

- **Dados [Pedido].** Al confirmar una acción, sus dados ruedan sobre una mesa, se paran con el resultado y entonces se ve el golpe. Son las tiradas que deciden el combate: un d20 más la bonificación contra la defensa, y los dados de daño o de cura. El 20 natural es crítico y el 1, pifia. También ruedan para resistir venenos y parálisis, para huir y en los ataques del enemigo, cuyos dados son oscuros. Entrar acelera la tirada.
- La Destreza llena antes la barra. Acciones: atacar, habilidad de clase, poción, defender, esperar y huir.
- **Esperar** cede el turno hasta que el compañero esté listo. Con las dos barras llenas aparece el ataque combinado, que gasta ambos turnos y nunca falla: Tenaza (dos de armas), Filo encantado (armas y magia) o Tormenta gemela (dos de magia, contra todos).
- Cada clase tiene una habilidad, que gasta un punto de energía.
- Los monstruos parten del SRD, rebajados. En una simulación de 100 criptas narradas por clase, sin volver al pueblo, a solas se completa entre el 50 % y el 96 % según la clase, y en compañía, entre el 90 % y el 99 %, con unas veinte decisiones por cripta. Hechicero, mago, bardo, clérigo y druida son los que más agradecen la compañía.

### Objetos y enciclopedia

**Hecho.** El generador, el equipo y las tiendas:

- Hay 30 tipos de objeto en cinco lugares del cuerpo: arma, cuerpo, cabeza, pies y adorno. Cada objeto combina tipo, material (6), acabado (4), cultura (4) y hasta dos habilidades de 17, con tres rangos. Salen 3.081.808 objetos distintos, contados por el propio juego.
- El material, el acabado y las habilidades suman puntos, y de esos puntos salen la rareza (común, poco común, raro, épico y legendario) y el precio. Por eso nunca se contradicen. Por encima del tope solo están los diez únicos.
- Se dibujan por piezas. Las armas y los adornos cambian de forma según la cultura, y una piedra azul señala las habilidades. Lo que se lleva puesto se ve en la figura: armas, ropa y sombreros.
- Ninguna clase tiene prohibido nada, pero lo que no domina le resta 2 al acertar. El equipo inicial siempre está debajo: una prenda peor no quita defensa.
- La herrería vende armas y armaduras; la tienda, ropa, adornos, arcos y hasta tres pociones por entrega. Casi todo es común y siempre hay algo que destaca. El género cambia al cumplir misiones o limpiar criptas, no por esperar.
- Se vende por bastante menos de lo que cuesta. El Carisma y la raza cambian los precios, pero nunca se gana revendiendo.
- Los cofres de la cripta dan un objeto poco común y el del final, uno raro. Las misiones del mesón y las ocultas añaden uno raro. Los archivos de la comunidad pueden darlos con `objeto`.
- En la bolsa caben 40 cosas; lo que no cabe se cambia por dinero. Ir con demasiado peso resta 10 de velocidad en combate.
- El acompañante conserva su propio equipo.

Medido con personajes de nivel 2 y los cinco lugares ocupados, 400 combates a solas por caso: contra un cavador, el clérigo gana el 47 % sin objetos, el 67 % con comunes y el 90 % con raros; el bardo pasa del 64 % al 77 % y al 93 %. Las clases que ya ganaban casi siempre apenas lo notan, así que harán falta monstruos más fuertes.

**Hecho.** Los diez únicos y la enciclopedia:

| Objeto | Qué permite | Rastro | Gremio |
|---|---|---|---|
| La Primera Lámpara | Quien cae se levanta con toda la vida, una vez por persona | Textos del Alba | Aventureros |
| La Vara del Origen | Una ley por combate: nadie falla, ningún golpe pasa de 5 o todos al mismo paso | Textos de Nahar | Mercenarios |
| El Cuenco Quieto | Tres turnos con el tiempo detenido, una vez por combate | Textos del Río Quieto | Comerciantes |
| La Corona Prestada | Un enemigo con media vida o menos se rinde, una vez por combate | Rumores | Mercenarios |
| El Último Argumento | Tras derribar a alguien, se vuelve a actuar | Rumores | Mercenarios |
| El Manto de Nadie | El primer golpe de cada enemigo falla | Rumores | Aventureros |
| Las Botas de Ayer | Se viaja en un paso, sin encuentros, peajes ni pasaje | Rumores | Comerciantes |
| La Aguja de la Viuda | Cada ataque normal que acierta vacía la barra del enemigo | Rumores | Aventureros |
| El Anillo del Usurero | Las misiones pagan el doble y el dinero vale igual en todas partes | Rumores | Comerciantes |
| El Libro sin Autor | Ventaja en todas las tiradas fuera del combate | Rumores | Aventureros |

- Cada uno tiene tres pistas. Los textos antiguos dicen siempre la verdad y hacen falta los tres; de los rumores, uno es mentira y bastan los dos ciertos. Con el rastro claro, el mesón de su gremio ofrece la misión: pide 3 misiones cumplidas en esa nación, o 5 si el objeto es de una religión.
- Cada asentamiento cuenta un rumor una sola vez, en la posada o por boca de alguien mayor, y el templo de cada capital guarda un texto de su fe. El resto sale en los viajes.
- Las misiones terminan con un monstruo de alto rango: Matriarca, Rey Necrófago o Campeón. En 720 combates simulados por caso, a nivel 3 se gana entre el 0 % y el 4 % a solas, y entre el 10 % y el 15 % en compañía; a nivel 5 con equipo épico, entre el 40 % y el 62 % a solas, y entre el 67 % y el 79 % en compañía.
- No se venden, no se tiran y no ocupan sitio. Con muerte permanente se pierden con quien los lleva y vuelven al mundo; lo aprendido en la enciclopedia se queda.
- La enciclopedia se abre desde la ficha con N. Lo que falta se ve como silueta. Al encontrar un único se descubre también qué rumor mentía. De lo demás guarda el mejor de cada tipo, con los materiales, habilidades y hechuras vistos.

**[Pedido]** La idea completa:

- Objetos, ropa, pociones y muebles generados por combinación, tantos que sea casi imposible reunirlos todos. De sus características salen la rareza y dónde aparecen: lo genérico, al principio; lo mejor, en misiones y mazmorras difíciles. Lo mismo para las tiendas.
- Dibujo por piezas que se combinan.
- **Diez objetos únicos** en la cúspide: los más fuertes del juego, rotos en sus funciones y dificilísimos de conseguir. Solo existe uno de cada uno. El resto de los objetos se crea desde esa base hacia abajo.
  - Uno por cada religión: tres en total. Solo se descubren con textos antiguos, ruinas y pistas parecidas, que desbloquean misiones ocultas muy difíciles.
  - Los otros siete se reparten entre misiones de naciones, monstruos de muy alto rango y retos parecidos.
- **Enciclopedia de objetos** dentro del juego. Empiezan ocultos, con datos básicos sacados de textos antiguos y rumores, y se revelan al encontrarlos.

**[Propuesta]** Lo que falta:

- Muebles, con el mismo sistema de piezas, cuando haya interiores.
- En multijugador, solo un jugador del grupo puede tener cada único.

## 6. Gremios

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

**[Pedido]** Hay sedes de los tres gremios en el pueblo inicial y en todo asentamiento desde poblado mediano hasta metrópolis. En los lugares más pequeños solo hay un Tablón del pueblo, para dar idea de su tamaño. Cada sede tiene:

- **Tablón de misiones:** generales, genéricas y equilibradas.
- **Mesón:** quien atiende la recepción ofrece misiones especiales y ventas. Con suficiente reputación, abre peticiones de ciudades, metrópolis, naciones, ejércitos o particulares. Un particular cita al grupo en su casa para contar la misión en privado.

El tablón y el mesón del pueblo inicial ya dan misiones. Faltan las ventas, las peticiones de ciudades y ejércitos, y las citas en privado.

**[Propuesta]** Conexiones y reglas:

- Los oficios se alimentan entre sí: una caravana de un comerciante genera una escolta para mercenarios, y un camino infestado genera un encargo para aventureros.
- El rango es personal y vale en todo el mundo; la reputación es distinta en cada nación.
- Los comerciantes ascienden por volumen comercial, propiedades y contratos cumplidos, no por combate.

### Gremio compartido y afinidades

- **[Pedido]** Los gremios se pueden mezclar. Lo que pagan las misiones exclusivas de un gremio depende de cuántos del grupo pertenecen a él:

| Miembros del gremio en el grupo | Pago |
|---|---|
| Todos | x1,5, más el resto de la bonificación de la tabla siguiente |
| La mitad o más | x1 |
| Menos de la mitad | x0,5 |

  En un grupo mixto de dos, cada gremio es la mitad y cobra x1. Quien juega solo cuenta como el grupo entero y cobra x1,5. No hay excepciones.

- **[Pedido]** Cada jugador puede usar siempre los edificios de su gremio, también en un grupo mixto.
- **[Propuesta]** Las misiones normales del gremio se pagan completas en un grupo mixto.

| Gremio | Bonificación de grupo **[Pedido]** | Edificios **[Pedido]** |
|---|---|---|
| Comerciantes | x1,5 de dinero en las misiones completadas del gremio | Tiendas con NPC contratados que generan riqueza pasiva; antes hay que comprar bodegas |
| Mercenarios | x1,5 en misiones de defensa de poblados, ciudades o naciones, y acceso exclusivo a misiones de los ejércitos nacionales | Campo de entrenamiento, único, en ciudades medianas y metrópolis: usarlo sube un poco los atributos |
| Aventureros | Misiones exclusivas del gremio y encargos personales de nobles, senadores o ministros | Guarida, única: almacén, armería y mejores precios al comprar y vender objetos de aventuras |

- **[Pedido]** Equilibrio: la mejora del campo de entrenamiento tiene un tope, y las tiendas pagan sueldos y abastecimiento.
- **[Pedido]** Ningún gremio prohíbe razas ni clases; algunas encajan mejor y tienen ventajas. Afinidades acordadas:

| Gremio | Afines | Ventaja |
|---|---|---|
| Comerciantes | Humanos y enanos; bardo y pícaro | Generan más riqueza o tienen más fácil el trato con NPC |
| Aventureros | Elfos, medianos y gnomos; explorador, druida, mago y pícaro | Encuentran más tesoros y recursos |
| Mercenarios | Semiorcos, dracónidos y enanos; guerrero, bárbaro y paladín | Cobran más por escoltas y defensas |

### Riqueza

**[Pedido]** Además de la reputación por nación, cuentan la **riqueza de cada jugador** y la **riqueza del grupo**.

#### Monedas

**[Pedido]** Hay cuatro monedas: peniques, bronces, platas y oros. Llevan por apellido el nombre de su nación o, si varias naciones muy afines comparten moneda, el de su liga. Cambiar dinero cuesta según la afinidad política entre las dos naciones, y comprar directamente con dinero extranjero sale más caro.

**Hecho.** Los números son **[Propuesta]**:

- 1 oro = 10 platas = 100 bronces = 1.000 peniques. El cambio entre las cuatro es automático.
- La afinidad entre dos naciones va de -100 a 100. Sale de la semilla y sube si comparten gobierno, religión o cultura. Más adelante podrán moverla las misiones y las guerras.

| Relación | Afinidad | Pierdes en la casa de cambios | Pierdes al pagar en una tienda |
|---|---|---|---|
| Aliada | 50 o más | 2 % | 10 % |
| Amiga | de 15 a 49 | 5 % | 20 % |
| Neutral | de -14 a 14 | 10 % | 30 % |
| Rival | de -49 a -15 | 20 % | 45 % |
| Enemiga | -50 o menos | 35 % | 60 % |

- **Ligas.** De dos a cuatro naciones comparten moneda si todas son aliadas entre sí y tienen la misma religión o el mismo gobierno: Liga del Alba, Pacto de Nahar, Liga del Río, Liga de Coronas, Liga de Senados o Liga Ministerial. Dentro de la liga no se cambia ni se pierde nada. Entre ligas cuenta la media de sus naciones.
- **Casa de cambios.** Está junto a la plaza del pueblo inicial y en todo asentamiento desde poblado mediano. En los más pequeños solo se puede pagar con penalización. Cambia dinero extranjero por el local y vende el de cualquier otra nación, para preparar un viaje.
- **Tiendas.** Cobran primero en moneda local. Si no alcanza, avisan de la penalización y piden confirmación antes de tomar la extranjera.
- **De dónde sale.** Los gremios pagan en la moneda local. En cofres y combates, una de cada tres veces aparece dinero de otra nación, casi siempre del mismo continente.
- El oro de las partidas anteriores pasa a ser la misma cantidad de platas, y los precios también, así que se compra lo mismo que antes.
- Desde la ficha, la M enseña todas las monedas que llevas.

**[Propuesta]** La riqueza personal suma dinero, bienes y propiedades. La del grupo es una bolsa común, a la que cada jugador aporta lo que quiere, más lo que compren juntos. Las dos influyen en el trato de los NPC y en los encargos que se ofrecen.

## 7. Multijugador

**[Pedido]** Sin servidor dedicado: un PC hostea y guarda.

**[Propuesta]** El juego local usa desde el primer día la misma estructura: la interfaz envía *acciones*, la simulación las valida y devuelve *eventos*. Así, el multijugador cambia el transporte, no las reglas.

- El host tiene la única versión válida del mundo, tira los dados y guarda.
- Primero, red local. Por internet hará falta abrir un puerto o usar una VPN tipo Tailscale: sin ningún servidor, no siempre se puede conectar directamente.

## 8. Menús y opciones

**[Pedido]** Al abrir, una presentación con el logotipo, «a Indie Game by DropDream» y «Look the repo on Github». Pasa sola o con cualquier tecla.

**[Pedido]** Menú inicial, ya hecho, con el logotipo y un grupo contra un dragón:

- **Nueva partida:** solitario y multijugador. El multijugador aparece como no disponible.
- **Partidas guardadas:** hasta ocho; se abren o se borran desde la lista.
- **Opciones:** ventana, sonido, idioma (español e inglés), teclas y partida. El sonido todavía no tiene ajustes, porque el juego no suena.
- **Créditos** y **Salir**.

### Guardado y ritmo [Pedido]

**Hecho**, en Opciones › Partida:

- **Guardado automático**, activado de serie. Guarda al llegar a un pueblo, al aceptar o terminar una misión, tras cada paso en la cripta, las misiones y los viajes, y al salir o cerrar la ventana. Usa el mismo hueco que la partida, así que sustituye a la copia anterior; quien prefiera decidir cuándo guardar puede desactivarlo, y entonces el juego avisa antes de salir.
- **Nunca a medias:** durante un combate o una tirada no se guarda, ni a mano ni solo. Si se cierra en ese momento, avisa, y al volver se repite desde la última decisión.
- **Una partida borrada no vuelve sola:** hace falta guardarla a mano.
- **Barra al elegir:** se detiene o sigue. Cambia la partida abierta y es el valor inicial de las nuevas. En multijugador lo decidirá el anfitrión.
- **Texto:** lento, medio, rápido o de golpe.
- **Dados y golpes:** breves, largos o hasta pulsar Entrar.

El archivo se escribe aparte y después sustituye al anterior, para que un corte no estropee la partida.

### Ratón [Pedido]

**Hecho.** Todo lo que hace una tecla se puede hacer también con el ratón, y los dos se pueden mezclar:

- **Menús, opciones del narrador y órdenes de combate:** pasar por encima marca y un clic acepta. En combate se pulsa también al enemigo.
- **Tiendas, equipo, tablón, viajes y partidas guardadas:** un clic marca y otro sobre lo mismo acepta, para no comprar sin querer.
- **Ayudas del pie, pestañas, miniatura y retrato:** son botones. Los valores que se cambian llevan una flecha a cada lado.
- **Narración y dados:** un clic en cualquier parte sigue.
- **Pueblo:** el personaje va andando a donde se pulsa; si es una persona, le habla, y si es un edificio, entra. El nombre de lo señalado se ve abajo.
- **Mapa:** se arrastra para girar, la rueda acerca y un clic elige un asentamiento.
- **Rueda y botón derecho:** recorrer la lista y volver.

### Críticas independientes [Pedido]

El 1 de enero de 2027, dos agentes independientes criticaron las 35 pantallas: uno, la interfaz; otro, la imagen tramada.

**Interfaz, ya corregido:**

- Cerrar la ventana con cambios sin guardar avisa antes, en cualquier pantalla, y el menú tiene «Guardar».
- El pueblo dice qué hacer: buscar trabajo o, con una misión aceptada, adónde ir.
- En combate se ven la vida y el tiempo de cada enemigo, y los que se llaman igual llevan número.
- El texto secundario tiene más contraste. Los avisos buenos van en verde, los informativos en blanco y solo los fallos en rojo.
- La cripta y las misiones anuncian la ficha, el guardado y el menú. El plano explica las torres, y el mapa distingue visitar de viajar.
- «Nueva partida» propone cada vez una semilla distinta.

**Imagen, ya corregido:**

- El suelo de los pueblos es oscuro y tranquilo, y las figuras llevan un halo negro: dos puntos los vecinos y tres el jugador.
- Lo que tapa un edificio no se dibuja; del jugador queda el contorno.
- Las puertas son negras con marco claro, la tienda tiene cartel propio y los carteles de oficio son mayores.
- Tejas de pizarra, toldos y azoteas son más discretos.
- En la cripta, las paredes se separan del suelo y la rata se reconoce. La mesa de dados corta ya no tapa a los combatientes, y los nombres del mapa van encima de los puntos.

**Regla para dibujar:** primero las personas, después puertas y carteles, luego los muros y al final el suelo.

**Por hacer [Propuesta]:** «Empezar» rápido y «Personalizar» aparte al crear el mundo; recomprar lo recién vendido y confirmar las ventas valiosas; pausa en combate; restablecer teclas; separar lo puesto de la mochila; carteles de templo y consejo; menos rojo en la ropa de los vecinos; dibujar lo que cuenta cada encuentro, y una prueba con personas que no conozcan el juego.

### Versiones

**[Pedido]** El juego está en **pre-alpha**. Cada entrega se etiqueta `v0.N.0-pre-alpha`, se anota en `CAMBIOS.md` y se publica en GitHub como versión preliminar con el ejecutable de Windows. Los arreglos suben la última cifra.

## 9. Tecnología: Blood

Según [su repositorio](https://github.com/anomalyco/blood), Blood compila a código nativo y a WebAssembly y usa licencia MIT.

**A favor:** es nativo en Windows, puede llamar a bibliotecas de C y documenta archivos y TCP.

**Riesgos:**

- Está en **pre-alpha temprana**, con cambios incompatibles entre versiones. Hay que fijar una versión.
- Su soporte para Windows es **experimental**.
- No encontramos motor de juegos, ejemplo 2D ni prueba de que funcione con SDL o raylib.
- La biblioteca estándar incluye azar con semilla (`std.rand.seeded`), pero usamos uno propio para que una actualización de Blood no cambie los mundos guardados.

**[Pedido]** El código se escribe en inglés (nombres, comentarios y tests) para que lo lea cualquiera. Los textos del juego y el README van en español e inglés; los demás documentos, en español.

**[Propuesta]** Arquitectura:

- Simulación, sin gráficos: `sim`, `world`, `terrain`, `hero`, `town` (trazado del pueblo), `crowd` (gente que pasea), `crypt` (trazado de la cripta), `tale` (narrador: escenas, opciones y consecuencias), `duel` (combate) y `party` (vida, experiencia y bolsa).
- Dibujo: `render` (planeta e interfaz), `mesh` y `arch` (edificios), `stage` (pueblo), `vault` (cripta), `sculpt` y `portrait` (personajes), `beast` (monstruos y figuras de combate), `battle` (escena del menú) y `logo`.
- Pantallas: `app`, `menu`, `walk` (pueblo), `talk` (conversaciones), `delve` y `scene` (cripta y escena en curso), `arena` (combate), `dice` (mesa de dados) y `mouse` (ratón: cada pantalla declara qué zonas se pueden pulsar).
- `platform`: ventana, teclado, ratón y sonido mediante C propio; raylib o SDL si el sonido o los mandos lo piden.
- `net`: más adelante.

**Prueba de viabilidad: superada el 1 de enero de 2027** con Blood 0.0.30 en Windows 11. Abre una ventana, dibuja el planeta tramado a partir de una semilla, lee el teclado, guarda y recupera la partida. La ventana usa un archivo propio en C (`platform/window_win.c`), sin raylib. Faltan por probar sonido y red.

## 10. Etapas

1. **Viabilidad:** superada.
2. **Mundo:** continentes, naciones, asentamientos y mapa navegable. Hecho, con caminos y viajes; faltan recursos y más mazmorras.
3. **Personaje y pueblo inicial:** creador, movimiento, diálogo y guardado. Hecho; los edificios se visitan hablando, sin interiores que recorrer.
4. **Primera partida completa:** una mazmorra, combate, botín y misiones. Hecho.
5. **Mercenarios y comerciantes:** escoltas, defensas, mercado y tiendas.
6. **Mundo vivo:** política, religión, reputación y conflictos.
7. **Multijugador:** red local y después internet.

## 11. Licencia del contenido

Las reglas del SRD 5.1 y 5.2 se publican con [CC-BY-4.0](https://www.dndbeyond.com/srd), que exige atribución. El texto de atribución está en `CREDITOS.md`. Usaremos solo contenido del SRD o propio, sin la marca «Dungeons & Dragons».

## 12. Música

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

## 13. Créditos

- **[Pedido]** El juego tendrá una ventana de créditos con todo lo que usemos: música, reglas, herramientas y cualquier otro recurso.
- **[Pedido]** Si el proyecto se publica en GitHub, incluirá a quienes colaboren.
- **[Propuesta]** `CREDITOS.md` y la ventana del juego dicen lo mismo, y un test lo comprueba. Nada entra al juego sin su línea ahí.

## 14. Decisiones y pendientes

Resumen al 1 de enero de 2027, con la v0.2.0-pre-alpha. El detalle está en cada sección.

### Decidido

| Tema | Decisión |
|---|---|
| Nombre | **Blood&Dragons** en el juego; `Blood-n-Dragons` en el repositorio y el ejecutable |
| Partida | En local, de 1 a 6 jugadores. Después, multijugador con el PC de un jugador como anfitrión |
| Cámara y estilo | Isométrica, que gira en los pueblos. Tramado casi monocromo con colores de significado fijo |
| Movimiento | Libre en los asentamientos. En mazmorras, misiones y viajes, el narrador propone, el grupo elige y los dados deciden |
| Combate | Por turnos con barra de tiempo, ataques combinados y dados a la vista. La pausa al elegir se configura |
| Muerte permanente | Opcional, al crear la partida |
| Personajes | Nueve razas y doce clases. Se avisa de las combinaciones difíciles, pero no se prohíbe ninguna |
| Gremios | Aventureros, mercenarios y comerciantes, con razas y clases afines. Las misiones propias pagan x1,5, x1 o x0,5 según cuántos del grupo sean del gremio, y las bonificaciones tienen tope. Sedes desde poblado mediano y en el pueblo inicial; en el resto, un Tablón del pueblo |
| Naciones | Cuatro arquitecturas y tres religiones. Reglas de afinidad religiosa aprobadas |
| Grupo | Votación para misiones de grupo, bolsa común, viajes y peleas. Con empate no se hace nada |
| Dinero | Peniques, bronces, platas y oros de cada nación o liga. Se cambian según la afinidad política, y pagar con moneda extranjera cuesta más. Hecho |
| Objetos | Generados por combinación, con equipo y tiendas. En la cúspide, diez únicos: tres de las religiones y siete de rumores, tras misiones ocultas. Enciclopedia con pistas y siluetas. Hecho |
| Lore y finales | Dioses primordiales, dragones de la creación, demonios y guerras entre naciones. Finales económicos, de lore y otros |
| Misiones y aventuras | Básicas, de historia, políticas, económicas y religiosas. Una aventura enlaza misiones hasta un objetivo final. Hay veintitrés misiones; faltan las aventuras |
| Viajes | Por caminos y en barco, contados por el narrador, con fronteras y otra moneda al otro lado. Hecho |
| Lugares | Se generan al visitarlos, con reglas propias de cada tipo, y su distribución queda guardada |
| Comunidad | Sucesos, misiones y consecuencias en archivos de texto sencillos, con comprobador. Hecho |
| Código y versiones | Código en inglés, juego y README en español e inglés. Licencia MIT, releases en GitHub y todavía en pre-alpha |

### Pendiente

Las mejoras de interfaz e imagen que quedan de las críticas están en la sección 8.

Orden **[Propuesta]**; puedes cambiarlo:

1. **Sonido y música.** Falta aprobar la descarga de los temas y probar el sonido en Blood.
2. **Recursos y más mazmorras**, repartidas por el mundo. Los caminos, los viajes y los otros asentamientos ya están.
3. **Afinidad religiosa, reputación y rangos de gremio**, que ya tienen reglas.
4. **Interiores que recorrer**, casas en venta y decoración.
5. **Aventuras largas y finales**, que enlazan misiones a partir del lore fijo.
6. **Multijugador**, con votaciones, compañeros en la miniatura y puntos de reunión.

También falta revisar, jugando, al acompañante, la derrota, los niveles y la dificultad a solas: hechicero, mago, bardo, clérigo y druida completan la cripta entre el 50 % y el 61 % de las veces. Solo se ha probado en Windows 11.
