# Hold Your Horses for AzerothCore

An AzerothCore module that only lets characters use a mount if they have the riding skill it takes.

The game checks the riding skill when a mount is learned, not when it is used. With mounts shared between characters, as [mod-account-mounts](https://github.com/azerothcore/mod-account-mounts) does, a level 1 can ride an epic mount. With this module it has to visit the riding trainer first.

| Mount | Riding skill |
|---|---|
| 60% ground speed | 75 |
| 100% ground speed | 150 |
| 150% flying speed | 225 |
| 280% flying speed and faster | 300 |

## Install

Copy the folder into the `modules` directory of your AzerothCore source, then run CMake and compile again.

## Settings

Copy `conf/HoldYourHorses.conf.dist` to `HoldYourHorses.conf` and edit it.

| Option | Default | |
|---|---|---|
| `HoldYourHorses.Enable` | `1` | `0` switches the check off. |

## Good to know

- Mounts stay in the mount list. Using one without the skill shows "You need 150 riding skill for this mount."
- Mounts that go as fast as their rider can ride need the skill their item asks for, usually 75.
- Rides given by quests, events and vehicles are not affected.
- The mounts of paladins, warlocks and death knights come with their riding skill, as always.
- Game masters in GM mode can use every mount.
- No SQL to import and no client patch.

## License

[GNU Affero General Public License v3.0](LICENSE)

## External Links

- [AzerothCore](https://github.com/azerothcore/azerothcore-wotlk)
- [Account Mounts](https://github.com/azerothcore/mod-account-mounts)
- [AzerothCore module guide](https://www.azerothcore.org/wiki/create-a-module)
