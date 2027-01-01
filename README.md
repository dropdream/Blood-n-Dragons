![Blood&Dragons](arte/logo.png)

# Blood&Dragons

**English** · [Español](README.es.md)

A turn-based fantasy RPG with a procedurally generated world, written from scratch in [Blood](https://blood-lang.org). Every game grows from a seed, starts in a small town and lets the party decide what to do with its life.

The project is in **pre-alpha**: you can create a world and a character, walk around the first town and explore its first dungeon. Windows builds are on the [releases page](https://github.com/dropdream/Blood-n-Dragons/releases). This document separates what already exists from what is planned.

## Current state

![Start menu](docs/en/menu.png)

![The starting town in each of the four cultures](docs/pueblos.png)

![Talking in a guild](docs/en/guild.png)

![The narrator describes a room of the crypt and offers options](docs/en/crypt.png)

![A mission: the bridge guarded by the dead](docs/en/mission.png)

![The roll that decides whether it works](docs/en/check.png)

![Combat with a time bar](docs/en/combat.png)

![The dice of an action, on the table](docs/en/dice.png)

![World map](docs/en/map.png)

![The twelve classes, with different races](docs/personajes.png)

What exists:

- World creation: choose the seed, the continents (1 to 8) and the range of nations (up to 24).
- A planet with climates, mountains, rivers and borders that you can rotate and zoom.
- Nations with a government, a ruler, lordships, provinces or districts, and settlements of six sizes.
- A character creator with nine races, twelve classes, features, starting clothes, abilities and a portrait.
- An isometric starting town with four possible architectures: classic European, Nordic, Middle Eastern and ancient Chinese. Walk, talk to people and visit buildings, with a minimap, a full plan and a rotating camera. Neighbours, groups and a cart move through the streets.
- A crypt on the outskirts, different in every world: nine dark rooms, chests, traps and a boss with a story. A narrator tells each scene, the party chooses and the dice decide. Go alone or with another adventurer.
- Time-bar combat with dice rolling on a table, one skill per class and combined attacks; experience, levels and optional permanent death.
- Thirteen missions from the three guilds, accepted on the board or at the front desk and played with the narrator. Their scenes change from game to game, and what you discover opens new options.
- Start menu, up to eight saved games, credits, and options for window, keys and language (Spanish and English).

There are **no** long adventures, shops, other towns to visit, sound or multiplayer yet.

## Goals

- **Procedural world.** The player chooses how many continents and nations there are. The world will hold settlements from hamlets to metropolises, plus dungeons and adventures.
- **Free characters.** Nine races and twelve classes, with strengths and drawbacks. No combination is forbidden: the game warns you if it is hard, but never blocks it.
- **Three guilds**, with their own ranks and a reputation in each nation. Members of any guild can explore dungeons on their own:
  - **Adventurers:** clear monsters from the outskirts, hunt for treasure and gather resources.
  - **Mercenaries:** escort merchants and defend towns and cities.
  - **Merchants:** gather materials, sell in the markets and expand their shops.
- **Kingdoms and republics.** Kingdoms have a king or queen and high, middle and low nobility. Republics can be senatorial or ministerial.
- **Three main religions**, original to the game.
- **Time-bar combat.** Each character acts when their bar fills, and several who are ready at once can launch combined attacks. Final Fantasy and Chrono Trigger are the inspiration.
- **Narrated adventures.** As at a tabletop game, a narrator describes, the party chooses and the dice decide. Anyone can already add events, rooms, stories and missions with [plain text files](aventuras/README.en.md).
- **Isometric camera** and optional permanent death, chosen when creating the game.
- **1 to 6 players.** Local first; later, multiplayer without a dedicated server, where one player's PC hosts and saves the game.
- **Near-monochrome dithering:** light dots on black, with a few colours of fixed meaning.

The full design, with a summary of [decisions and pending work](DISENO.md#14-decisiones-y-pendientes), is in [DISENO.md](DISENO.md) (in Spanish).

## Roadmap

1. **Feasibility:** window, dithered planet, keyboard and saving. Done.
2. **World:** continents, nations, settlements and a navigable map. Done, except roads, resources and more dungeons.
3. **Character and starting town:** creator, movement, dialogue and saving. Done, except walkable interiors.
4. **First complete game:** a dungeon, combat, loot and missions. Done.
5. **Mercenaries and merchants:** escorts, defences, market and shops.
6. **Living world:** politics, religion, reputation and conflicts.
7. **Multiplayer:** local network first, then the internet.

## Building on Windows

Requirements:

- [Blood](https://blood-lang.org) **0.0.30**. The language is in pre-alpha and breaks compatibility between versions, so use exactly this one.
- LLVM.
- Visual Studio Build Tools, with the C++ tools and the Windows SDK.

From the root of the project, in PowerShell:

```powershell
blood test
blood build bnd.main -o bnd.exe
.\bnd.exe
```

By default it is compiled for the processor of that PC. To share the executable, set `$env:BLOOD_CPU = "generic"` first.

Blood's Windows support is experimental. So far the project has only been tested on Windows 11.

## Contributing

Ideas, bug reports and code changes are welcome.

1. Read [DISENO.md](DISENO.md) for the vision, the decisions made and what is pending. Questions in English are fine.
2. Write code, comments and tests in English. Every in-game text needs a Spanish and an English version.
3. For large changes, open an issue and discuss them before writing code.
4. Fork the repository, work on a branch and check that `blood test` passes before opening the pull request.
5. If you add a third-party resource, record its author, licence and link in [CREDITOS.md](CREDITOS.md) and in `credits.blood`. Nothing enters the game without its line there.

**You do not need to program to contribute:** you can [write your own adventure](aventuras/README.en.md) in a text file, and the game tells you if something is wrong and on which line.

Contributors will be listed in [CREDITOS.md](CREDITOS.md) and in the in-game credits.

## Licence

The code is released under the [MIT](LICENSE) licence. Third-party resources keep their own, listed in [CREDITOS.md](CREDITOS.md).

Blood-n-Dragons is an independent project. It is not affiliated with, endorsed or sponsored by Wizards of the Coast or Dungeons & Dragons.
