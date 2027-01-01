# Write your own adventure

[Español](README.md)

Everything the crypt narrator says is in the `.txt` files of this folder. You do not need to program to add to it: create a new `.txt` file here, write, and the game will read it when it starts.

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
    gold 8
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

`MONSTER` and `CLASS` can be repeated: each piece adds lines and options to the existing ones. Other names cannot be repeated.

`HELP grasa 4: The grease will catch at once.` makes tricks against that monster 4 points easier if the party remembers «grasa». The original files remember things in Spanish: `campana`, `aire seco`, `grasa`, `esporas`, `palabra antigua`, `escritura` and `promesa`.

Options can use `{clue}`, `{truth}` and `{plea}`, which are the lines of the current story.

## Consequences

| Write | What happens | Where |
|---|---|---|
| `remember song` | The game remembers «song» until you leave the crypt | Anywhere |
| `hurt 4` | Takes 1 to 4 life; from 2 to 12 | Anywhere |
| `noise` | Nearby rooms become alert | Events, places and passages |
| `gold 12` | Gives 1 to 12 coins; from 2 to 20 | Events and places |
| `potion` | Gives a potion | Events and places |
| `heal` | Heals the party | Events and places |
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

## Check your file

In the game, open **Options › Adventures**. It reads the folder again and tells you what is wrong and on which line. You can also do it from a terminal:

```powershell
.\bnd.exe check
```

```text
my_adventure.txt:12: error: unknown word «glod»; did you mean «gold»?
```

A piece with errors is not used; the rest of the file is. No file can run anything on your computer: the game only understands the words on this page.

If you have already started a crypt, its rooms do not change when you add files.

## Share it

1. Fork the repository and add your file to this folder.
2. Check that there are no errors or warnings.
3. Open a pull request and tell us what it is about.

Write your own texts: do not copy books, games or films. By contributing you accept the project's MIT license. Your name, or the nickname you prefer, will be in the game's credits.

Whoever changes the original files must then run `blood run bnd.embed.main`, which updates the copy the game carries inside.
