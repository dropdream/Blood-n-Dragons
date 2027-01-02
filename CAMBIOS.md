# Cambios

Las versiones siguen el formato `v0.N.0-pre-alpha`. Mientras dure la pre-alpha, una versión nueva puede dejar de abrir partidas anteriores; cuando ocurra, se dirá aquí.

## Sin publicar

- Las escenas de la cripta están en archivos de texto, en la carpeta `aventuras/`. Cualquiera puede añadir las suyas sin programar; hay una guía en español y en inglés.
- Los gremios dan misiones: trece, de los cinco tipos, con ocho paisajes dibujados y combates. Se aceptan en el tablón o, con reputación, en el mesón, y se juegan con el narrador al salir del pueblo.
- El mundo recuerda lo que hizo el grupo, y eso abre otras opciones y una misión oculta.
- Un comprobador dice qué falla en esos archivos y en qué línea, desde Opciones › Aventuras o con `bnd.exe revisar`.
- Seis sucesos nuevos pueden ocurrir en las salas tranquilas, y algunos dependen de lo que hizo antes el grupo.
- Objetos generados: 30 tipos, seis materiales, habilidades y cinco rarezas, con más de tres millones de combinaciones y dibujo propio.
- La herrería y la tienda compran y venden. El género cambia según avanzas.
- Pantalla de equipo, desde la ficha con E: compara lo que llevas con lo que tienes, y la figura cambia de arma y de ropa.
- Cofres y misiones difíciles dan objetos, y los archivos de `aventuras/` también pueden darlos.
- Cuatro monedas: peniques, bronces, platas y oros. Cada nación acuña las suyas, y las naciones muy afines comparten una liga. El oro de las partidas anteriores pasa a ser la misma cantidad de platas.
- Casa de cambios junto a la plaza. El cambio depende de la relación política entre naciones, y pagar en una tienda con dinero extranjero sale más caro.
- Caminos y rutas de barco unen los asentamientos, y se ven en el mapa. Al salir del pueblo se puede viajar, en compañía o a solas.
- El viaje lo cuenta el narrador: treinta encuentros según el paisaje, con cinco paisajes nuevos, y una frontera que cobra más cuanto peor se lleven las naciones.
- Cada asentamiento se genera según su tamaño, su cultura y su religión, desde la aldea con su tablón hasta la metrópolis con cuarteles y torres.
- Cada lugar tiene sus tiendas, sus misiones y su moneda. La reputación en los gremios se lleva por nación.
- Cualquiera puede añadir encuentros de viaje en `aventuras/`.
- El recuadro de un cofre crece si el nombre de la moneda es largo.
- Las partidas anteriores se abren en su pueblo inicial.
- El juego ya dibuja las comillas « » y la Ü.
- Diez objetos únicos, uno de cada en todo el mundo, con dibujo, historia y poder propios: levantar a quien cae, dictar una ley en combate, detener el tiempo o viajar en un solo paso.
- Su rastro se sigue con rumores en posadas, caminos y gente mayor, y con textos antiguos. No todos los rumores son ciertos. Al completarlo, un gremio ofrece una misión muy difícil.
- Diez misiones nuevas, cinco encuentros de viaje y tres monstruos de alto rango: la Matriarca, el Rey Necrófago y el Campeón.
- Enciclopedia, desde la ficha con N: lo desconocido se ve como silueta, y guarda las pistas, el mejor objeto de cada tipo y lo que falta por descubrir.
- Los archivos de `aventuras/` pueden dar rumores, textos antiguos y objetos únicos.
- Ratón en todo el juego: se elige con un clic, las ayudas del pie de pantalla son botones, la rueda recorre las listas y el botón derecho vuelve. En el pueblo, un clic lleva hasta una persona o una puerta; en el mapa, el planeta se arrastra.
- En tiendas, equipo y partidas guardadas el primer clic solo señala; el segundo compra, pone o abre.
- La ventana ofrece todos los tamaños que caben en la pantalla, también por encima de 1920 x 1080. La primera vez se abre a un tamaño acorde con el monitor.
- Guardado automático, que se puede desactivar: al llegar a un pueblo, tras cada paso de una aventura y al salir.
- Opciones › Partida: pausa de la barra al elegir, velocidad del texto y cuánto duran los dados, incluso hasta pulsar Entrar.
- Cerrar la ventana sin haber guardado avisa antes, y el menú permite guardar.
- El pueblo indica dónde buscar trabajo o adónde ir con la misión aceptada.
- En combate se ven la vida y el tiempo de los enemigos, y los repetidos llevan número.
- Pueblos y cripta más legibles: suelo oscuro, figuras con halo, puertas y carteles visibles y tejados más discretos.
- Textos secundarios con más contraste, y avisos en verde, blanco o rojo según lo que digan.

## v0.2.0-pre-alpha (1 de enero de 2027)

- Primera mazmorra: la cripta vieja, distinta en cada mundo, con luz de antorcha, cofres y un jefe. Se llega al salir del pueblo.
- Un narrador cuenta lo que ocurre en la cripta: el grupo elige entre varias opciones, tira un d20 y las figuras caminan solas. Hay cuatro historias, diez tipos de sala y decisiones que cambian las siguientes.
- Combate con barra de tiempo, dados a la vista sobre una mesa, doce habilidades de clase, ataques combinados y cinco monstruos.
- Un aventurero que puede acompañarte, experiencia, niveles hasta el quinto, oro, pociones y mejoras.
- Al crear la partida se eligen la muerte permanente y si la barra se detiene al elegir.
- La ventana ya no parpadea en negro al repintar.
- Las partidas de la v0.1.0 se siguen abriendo.
- El código, los comentarios y los tests están en inglés, y el README, en español e inglés.

Para jugar en Windows, descomprime el archivo en una carpeta y abre `bnd.exe`. Para conservar tus partidas, copia ahí la carpeta `partidas` de la versión anterior. Solo se ha probado en Windows 11. Si falta `VCRUNTIME140.dll`, instala el Visual C++ Redistributable x64 de Microsoft. El ejecutable no está firmado, así que Windows puede mostrar un aviso.

Todavía no hay misiones que se puedan aceptar, otros pueblos visitables, sonido ni multijugador.

## v0.1.0-pre-alpha (1 de enero de 2027)

Primera versión publicada.

- Mundos generados por semilla, con continentes, climas, naciones, gobiernos y asentamientos, en un planeta que se puede girar.
- Cada nación tiene una de cuatro culturas, con su arquitectura y sus nombres, y una de tres religiones.
- Creador de personaje: nueve razas, doce clases, rasgos, ropa, atributos y retrato.
- Pueblo inicial isométrico: se anda, se habla con los vecinos y se visitan gremios, templo, posada, herrería, tienda y casas. Con guardia, gente que pasea, miniatura, plano y cámara giratoria.
- Gremios de aventureros, mercenarios y comerciantes, con tablón y mesón de consulta.
- Presentación, menú inicial, ocho partidas guardadas, opciones, créditos, español e inglés.

Para jugar en Windows, descomprime el archivo en una carpeta y abre `bnd.exe`; las partidas se guardan ahí mismo. Solo se ha probado en Windows 11. Si falta `VCRUNTIME140.dll`, instala el Visual C++ Redistributable x64 de Microsoft. El ejecutable no está firmado, así que Windows puede mostrar un aviso.

Aviso: las partidas guardadas con el código anterior a esta versión no se abren, porque el generador del mundo ha cambiado.

Todavía no hay combate, mazmorras, misiones que se puedan aceptar, sonido ni multijugador.
