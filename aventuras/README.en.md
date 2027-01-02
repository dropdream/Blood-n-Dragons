# Write your own adventure

[Español](README.md)

Everything the narrator says, in the crypt, on missions and on journeys, is in the `.txt` files of this folder. You do not need to program to add to it: create a new `.txt` file here, write, and the game will read it when it starts.

## A complete example

Save it as `my_adventure.txt`:

```text
# Anything after a hash sign is a note to yourself.

EVENT The sleeping musician
TEXT: A musician sleeps with his arms around his lute.
ES: Un músico duerme abrazado a su laúd.

OPTION Wake him gently (Charisma 12)
ES: Despertarlo con cuidado
  SUCCESS: The musician smiles and gives {} some coins.
  ES: El músico sonríe y le da a {} unas monedas.
    silver 8
    remember song
  FAILURE: The musician screams, and it carries far.
  ES: El músico grita, y su grito llega lejos.
    noise

OPTION Let him sleep
ES: Dejarlo dormir
  SUCCESS: {} covers him with a blanket and moves on.
  ES: {} lo tapa con una manta y sigue adelante.

EVENT The music returns
TEXT: Far away, someone plays the musician's song.
ES: Alguien toca a lo lejos la canción del músico.
IF remembers song

OPTION Sit and listen
ES: Sentarse a escuchar
  SUCCESS: For a moment, nobody is afraid.
  ES: Por un momento, nadie tiene miedo.
    heal
```

The second event only appears if the first one went well. That is how stories are linked.

## How to write

- Each piece starts with its kind and its name: `EVENT The sleeping musician`.
- `OPTION` is something the party can attempt. The roll goes in brackets: the ability and the difficulty, from 5 to 25. Without brackets, it always succeeds.
- `SUCCESS` and `FAILURE` tell what happens. The consequences go below, one per line.
- `{}` or `{name}` is the character who attempts it.
- `ES` gives the Spanish translation of the text above it. If it is missing, the game shows the original and the checker warns you. If you write in Spanish, use `EN` for the English.
- Capital letters, accents and spaces at the start of a line do not matter. Keywords can be written in Spanish too.
- An option can have up to 28 letters, and a text, up to 120.

Abilities: Strength, Dexterity, Constitution, Intelligence, Wisdom and Charisma.

## Kinds of piece

| Piece | What it is | What it has |
|---|---|---|
| `EVENT` | Something that happens in a calm room | `TEXT`, `IF` and options |
| `PLACE` | A room of the crypt | `TEXT` and options |
| `AMBIENCE` | A detail of a calm room | `TEXT` |
| `PASSAGE` | An obstacle between two rooms | A single option, with a roll |
| `ATTITUDE` | What the monsters are doing when you arrive | `TEXT`, `STEALTH 12` (difficulty of sneaking closer), `IF` and options |
| `MONSTER` | Lines and tricks for Rat, Skeleton, Spider, Ghoul or Digger | One or more `TEXT`, options and `HELP` |
| `CLASS` | What only one class can attempt, such as Bard or Wizard | Options |
| `STORY` | Why the Digger digs | `OMEN`, `CLUE`, `TRUTH` and `PLEA` |
| `MISSION` | A job from a guild | Explained in [Missions](#missions) |
| `JOURNEY` | An encounter on the way to another town | Explained in [Journeys](#journeys) |

`MONSTER` and `CLASS` can be repeated: each piece adds lines and options to the existing ones. Other names cannot be repeated.

`HELP grasa 4: The grease will catch at once.` makes tricks against that monster 4 points easier if the party remembers «grasa». The original files remember things in Spanish: `campana`, `aire seco`, `grasa`, `esporas`, `palabra antigua`, `escritura` and `promesa`.

Options can use `{clue}`, `{truth}` and `{plea}`, which are the lines of the current story.

## Consequences

| Write | What happens | Where |
|---|---|---|
| `remember song` | The game remembers «song». What a mission remembers also counts in later ones | Anywhere |
| `hurt 4` | Takes 1 to 4 life; from 2 to 12 | Anywhere |
| `noise` | Nearby rooms become alert | Events, places and passages |
| `silver 12` | Gives two rolls of 1 to 12 silver coins of the nation; from 2 to 20. Also `bronze 12`, `penny 12` and `gold 2`, this one from 1 to 3 | Events, places and missions |
| `potion` | Gives a potion | Events, places and missions |
| `item 1` | Gives a generated item: 1 uncommon, 2 rare, 3 epic | Events, places and missions |
| `toll 3` | The party pays 3 silver coins, or all it carries if that is not enough; from 1 to 20 | Missions and journeys |
| `rumor` | Gives a rumor about a unique item. It may be false | Events, places, missions and journeys |
| `inscription` | Gives an ancient text about an item of the religions | Events, places, missions and journeys |
| `unique lamp` | Gives that unique item: lamp, rod, bowl, crown, axe, cloak, boots, needle, ring or book. If someone in that world already has it, gives an epic one | Missions |
| `heal` | Heals the party | Events, places and missions |
| `reveal` | Shows what is in the nearby rooms | Events and places |
| `clue` | Gives the clue of the story | Events and places |
| `fight` | The fight starts | Monsters, attitudes and classes |
| `surprise` | Fight, and the party attacks first | Monsters, attitudes and classes |
| `surprised` | Fight, and they attack first | Monsters, attitudes and classes |
| `weaken` | Fight, and they start wounded | Monsters, attitudes and classes |
| `reduce` | Fight, with one monster less | Monsters, attitudes and classes |
| `defeat` | It is solved without a fight | Monsters, attitudes and classes |

## Conditions

Below an `OPTION`, they decide when that option appears. Before the options, in `EVENT` and `ATTITUDE`, they affect the whole piece. If there are several, all of them must be true.

- `IF remembers song` and `IF not remembers song`
- `IF clue` and `IF not clue`: the party already has the clue, or not yet.
- `IF many` and `IF not many`: there is more than one monster, or just one.

## Missions

A mission is a chain of scenes. It appears on a guild's board, and the same narrator tells it:

```text
MISSION The Dead Lantern
ES: El farol apagado
KIND basic
GUILD merchants
PAY 8
TEXT: The lantern on the road to {town} has been dark for three nights.
ES: El farol del camino a {pueblo} lleva tres noches apagado.

SCENE post
LANDSCAPE road
TEXT: Someone has woven a web inside the lantern.
ES: Alguien ha tejido el farol por dentro.

OPTION Climb the post (Dexterity 12)
ES: Trepar al poste
  SUCCESS: {} cleans the glass and lights the wick.
  ES: {} limpia el cristal y enciende la mecha.
    succeed
  FAILURE: The weaver was still at home.
  ES: La tejedora seguía en casa.
    fight spider
    surprised

OPTION Follow a thread
ES: Seguir un hilo
  SUCCESS: The thread leads into the trees.
  ES: El hilo lleva entre los árboles.

SCENE nest
LANDSCAPE forest
TEXT: Here is the stolen oil, wrapped in silk.
ES: Aquí está el aceite robado, envuelto en seda.

OPTION Take back the oil
ES: Recuperar el aceite
  SUCCESS: Tonight, {town} will see the road.
  ES: Esta noche, {pueblo} verá el camino.
    remember lantern lit
```

Before the first scene:

- `KIND`: basic, story, political, economic, religious or unique. Basic ones come back after doing others; unique ones, while nobody has the item; the rest happen only once.
- `GUILD`: adventurers, mercenaries or merchants.
- `PAY`: the silver coins, from 1 to 50. The original ones pay 6 to 12 on the board, and 20 or more at the desk.
- `DESK 2`: the mission is offered at the front desk and needs 2 completed missions of that guild. Without this line, it goes on the board.
- `TEXT`: the summary read before accepting it.
- `IF`: when it is offered. Without conditions, always.

Each `SCENE` has a name, its `LANDSCAPE` (road, forest, river, ruins, cave, town, temple, field, sea, mountain, desert, snow or border), a `TEXT`, its options and, if you like, conditions.

**The order.** After each option, whether it succeeds or fails, the next scene of the file follows. After the last one, the mission is complete. These consequences change that:

| Write | What happens |
|---|---|
| `go nest` | The next scene is «nest» |
| `stay` | The party stays in the scene, without that option |
| `succeed` | The mission ends well |
| `fail` | The mission ends badly and is not paid |
| `fight spider 2` | Fight against 1 or 2 monsters: rat, skeleton, spider or ghoul. Alone it is always one. Also `matriarch`, `king` or `champion`, of high rank and always alone |

Below `fight` you can add `surprise`, `surprised` or `weaken`. If the party flees or loses, the mission waits at the same scene.

**No two games alike.** If several scenes share a name, each game tells one of them.

**Names of the world.** Texts can use `{town}`, `{nation}`, `{ruler}` and `{capital}`.

**Conditions only for missions**, besides `IF remembers`. All of them accept `not`:

- `IF class wizard`: someone in the party has that class. In an option, that person attempts it and spends energy to have advantage.
- `IF faith dawn`, `IF faith nahar` or `IF faith river`: the religion of the nation.
- `IF kingdom`: the nation has a king or queen.
- `IF crypt`: the party has already beaten the boss of the crypt.

Missions remember what was learned in the crypt, but the crypt does not remember the missions.

## Journeys

A journey is a single scene. The game chooses it when the party crosses that landscape, and then the road goes on:

```text
JOURNEY The New Bridge
LANDSCAPE river
TEXT: The bridge is new. So is the river: it was not here yesterday.
ES: El puente es nuevo. El río, también: ayer no estaba aquí.

OPTION Tiptoe across (Dexterity 12)
ES: Cruzar de puntillas
  SUCCESS: {} reaches the other side and the bridge sighs.
  ES: {} llega al otro lado y el puente suspira.
  FAILURE: The bridge demands an apology, and something else.
  ES: El puente pide una disculpa, y algo más.
    toll 2

OPTION Ask the fish
ES: Preguntar a los peces
  SUCCESS: They don't answer, but they point to a ford.
  ES: No contestan, pero señalan un vado.
```

- `LANDSCAPE road` fits any journey by land; `sea`, those by ship. The others appear only on their own ground, except ruins, cave, town, temple and field, which can be found on any road, and border, which only works in missions.
- The consequences and conditions of missions work here, except `go`, `succeed` and `fail`. With `IF remembers` you can tell what happened next on another journey.
- `{town}` and `{nation}` are those of the destination.
- The name of the piece is not shown in the game and is not translated.
- The game adds the option to turn back.

## Check your file

In the game, open **Options › Adventures**. It reads the folder again and tells you what is wrong and on which line. You can also do it from a terminal:

```powershell
.\bnd.exe check
```

```text
my_adventure.txt:12: error: unknown word «glod»; did you mean «gold»?
```

A piece with errors is not used; the rest of the file is. No file can run anything on your computer: the game only understands the words on this page.

If you have already started a crypt, its rooms do not change when you add files. If you delete the mission you had accepted, the game forgets it.

## Share it

1. Fork the repository and add your file to this folder.
2. Check that there are no errors or warnings.
3. Open a pull request and tell us what it is about.

Write your own texts: do not copy books, games or films. By contributing you accept the project's MIT license. Your name, or the nickname you prefer, will be in the game's credits.

Whoever changes the original files must then run `blood run bnd.embed.main`, which updates the copy the game carries inside.
