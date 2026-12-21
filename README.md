# sm-getopt

The `getopt` SourceMod extension parses the arguments of console commands for plugins.

A plugin describes a command's arguments once, as a **spec**: each option and arg (positional value) with its type,
default, allowed values and help text. The extension then:

- parses the command line and checks every value;
- hands the plugin a result to read the values from by name;
- answers `--help` and `--version` by itself;
- tells the user what is wrong with a bad command line, followed by the help.

It is a port of the Perl module [Getopt::Pad](https://metacpan.org/pod/Getopt::Pad): the same command line syntax,
types, help layout and messages, with the [differences](docs/reference.md#differences-from-getoptpad) a game server
needs. Config files, shell completion and path types are left out: on a game server a command's settings live in cvars
and SourceMod's config files, the console has no completion a server could feed, and a path from a player's command
line is nothing a plugin should check.

## Example

```sourcepawn
#include <sourcemod>
#include <getopt>

GetoptSpec g_Backup;

public void OnPluginStart()
{
	g_Backup = new GetoptSpec("sm_backup");
	g_Backup.Description("Copy a map's files to the backup folder.");
	g_Backup.Option("keep|k", "int").Default("7").Min(1).Help("Number of backups to keep");
	g_Backup.Option("compress", "bool").Default("1").Help("Compress the backup");
	g_Backup.Option("verbose|v", "counter").Help("Print more; repeat for more (-vv)");
	g_Backup.Option("dry-run|n").Help("Only show what would be copied");
	g_Backup.Arg("map").Required().Help("Map to back up");
	g_Backup.Validate();

	RegAdminCmd("sm_backup", Command_Backup, ADMFLAG_ROOT, "Back up a map's files");
}

Action Command_Backup(int client, int args)
{
	GetoptResult opt = Getopt_ParseCommand(g_Backup, client);
	if (opt == null)
		return Plugin_Handled;      // bad command line, --help or --version: already answered

	char map[PLATFORM_MAX_PATH];
	opt.GetString("map", map, sizeof(map));
	int keep = opt.GetInt("keep");              // 7 unless given
	bool compress = opt.GetBool("compress");    // true unless --no-compress
	int verbosity = opt.GetInt("verbose");      // 0 unless given
	bool dryRun = opt.GetBool("dry-run");       // false unless given
	delete opt;

	// ... do the work ...
	return Plugin_Handled;
}
```

`sm_backup -k 3 -vv --no-compress cp_badlands` gives keep 3, verbosity 2, compress off, map `cp_badlands`.

`sm_backup --help` prints:

```
# sm_backup [options] map
# Copy a map's files to the backup folder.

## Arguments
   <map>               [REQ] Map to back up

## Options
   --[no-]compress     Compress the backup
                           Default = 1
   --dry-run, -n       Only show what would be copied
   --keep, -k <>       Number of backups to keep
                           Default = 7
   --verbose, -v       Print more; repeat for more (-vv)
```

`sm_backup --keep 0 cp_badlands` prints this error, then the help:

```
ERROR: option '--keep': 0 is smaller than the minimum of 1
```

The same works from the server console, over RCON, from a player's console and from chat (`!backup -k 3 cp_badlands`).

## Features

| Feature | Details |
|---|---|
| Types | `flag`, `bool` (`--x`, `--no-x`), `counter` (`-vvv`), `string`, `int`, `float`, `url`, `date`, `duration`. [Types](docs/reference.md#types) |
| SourceMod types | `map`, `cvar`, `command`, `player`, `target`, `key`, `plugin`, `config`, from the `getopt-sourcemod-types` plugin. [SourceMod types](docs/sourcemod-types.md) |
| Natural dates | `tomorrow 3pm`, `3 days ago`, `2 weeks`, with time zones. [Dates](docs/dates.md) |
| Bounds | `min` and `max` for numbers, dates and durations. [Min, Max](docs/reference.md#min-max) |
| Allowed values | Fixed lists, lists asked for at parse time, checks of your own. [Valid](docs/reference.md#valid) |
| Shapes | Repeatable options (`multiple`, `csv`), `key=value` mappings (`hash`), lists of records (`objectlist`). [Multiple](docs/reference.md#multiple) |
| Args | Typed, required or optional, the last one may take all remaining words. [Args](docs/reference.md#args) |
| Commands | Nested to any depth, each with its own options, args and help. Options can be inherited by every level below. [Commands](docs/reference.md#commands) |
| Help | Generated: groups, required marks, allowed values, defaults, examples, wrapped. [Help output](docs/reference.md#help-output) |
| Errors | A bad command line gets the problem and the help of its level. A bad spec is a plugin error naming the option. [Messages](docs/messages.md) |
| Your own types | Registered with callbacks, for your plugin or shared with all. [Types of your own](docs/reference.md#types-of-your-own) |

## Documentation

| File | What is in it |
|---|---|
| [docs/examples.md](docs/examples.md) | Complete plugins, one feature each, with their real output. Start here. |
| [docs/reference.md](docs/reference.md) | Every method, type, rule of the command line syntax and step of the checks. |
| [docs/messages.md](docs/messages.md) | Every message, with its meaning. |
| [docs/sourcemod-types.md](docs/sourcemod-types.md) | The SourceMod types of `getopt-sourcemod-types`. |
| [docs/dates.md](docs/dates.md) | What `date` and `duration` understand, and time zones. |
| `scripting/include/getopt.inc` | The API, with comments. |
| `scripting/include/getopt_sourcemod.inc` | The helpers of the SourceMod types. |

## Installing

Unpack the release archive into the game folder (for Team Fortress 2 `tf/`): `sm-getopt-v<version>-linux.tar.gz` on
Linux, `sm-getopt-v<version>-windows.zip` on Windows. It holds, below `addons/sourcemod/`:

| File | What |
|---|---|
| `extensions/getopt.ext.so`, `.dll` on Windows | The extension, 32-bit. |
| `extensions/x64/getopt.ext.so`, `.dll` on Windows | The extension, 64-bit. |
| `plugins/getopt-sourcemod-types.smx` | The SourceMod types. Needed only by plugins that use them. |
| `scripting/` | The types plugin's source, `getopt.inc` and `getopt_sourcemod.inc`. |
| `data/getopt/zoneinfo/` | Windows only: the time zone files of the tz database, which Windows does not have. |
| `licenses/getopt/` | sm-getopt's license, and the Unicode license of the CLDR table of Windows time zones. |

- Needs SourceMod 1.12.
- A plugin that includes `<getopt>` loads the extension by itself, and fails to load without it.
- The extension has no config, no cvars and no commands.
- Named time zones (`Europe/Berlin`) need time zone files: on Linux the system's (`tzdata`, `/usr/share/zoneinfo`), on
  Windows those of the archive. `UTC` works without them. See [docs/dates.md](docs/dates.md#time-zones).

## Building

`.github/workflows/ci.yml` builds the extension for x86 and x86_64 on an Ubuntu 22.04 runner (with clang) and a
Windows Server 2022 runner (with MSVC, which AMBuild finds by itself), and is the reference for a local build: AMBuild
against a pinned SourceMod commit (`SOURCEMOD_COMMIT`):

```
python extension/configure.py --enable-optimize --targets=x86,x86_64 --sm-path=<sourcemod>
ambuild
```

Each job runs the unit tests of both architectures and compiles `getopt-sourcemod-types.sp` with the spcomp of a
pinned SourceMod build (`SOURCEMOD_DROP`, `SOURCEMOD_DROP_WINDOWS`). The Linux job checks that the binaries export only
`GetSMExtAPI` and need at most glibc 2.35 and packs `sm-getopt-<label>-linux.tar.gz`; the Windows job runs the unit
tests with `TZDIR` at the zoneinfo files of the Python `tzdata` package (`TZDATA_VERSION`) and packs
`sm-getopt-<label>-windows.zip` with those files in `data/getopt/zoneinfo/`. Both archives are laid out like a game
folder with the files above. For a pushed `v*` tag it publishes both archives as a GitHub release of
`etf2l/sm-getopt`, after checking the tag against `SMEXT_CONF_VERSION` in `extension/src/smsdk_config.h`. Before the archive is uploaded, sm-runner's setup and test actions
(`davenonymous/sm-runner/setup@v0` and `test@v0`) run the SourcePawn tests against the packed extension and plugin with
both `smrunner` and `smrunner64`; a failing test fails the job, so no release is published. A separate job checks
`scripting/` and `tests/` with pawncritic and `pawntidy --check`.

The SourcePawn tests run under [sm-runner](https://github.com/davenonymous/sm-runner)'s smrunner, a simulated server:

- `tests/test_getopt.sp`: every native as a plugin calls it: every type and shape, the command line syntax, the
  outcomes and their output, commands and inherited options, the help, the value pipeline and its callbacks, types of
  the plugin's own and shared ones, spec errors, errors of the plugin and ownership. `tests/getopt-other.sp` is
  another plugin with a spec, a result and a shared type of its own.
- `tests/test_sourcemod_types.sp`: the types of `getopt-sourcemod-types.sp` and the stocks of `getopt_sourcemod.inc`.

smrunner simulates no chat triggers and finds maps by their exact name only, so the chat replies and finding a map by
the start of its name are not covered. Compile the tests with `scripting/include` and smrunner's `share/include` on
the include path, then run them against the packed archive's `addons/sourcemod`:

```
smrunner test test_getopt.smx --extensions <dist>/extensions --plugin getopt-other.smx
smrunner test test_sourcemod_types.smx --extensions <dist>/extensions \
    --plugin getopt-sourcemod-types.smx --maps cp_process_final,koth_viaduct
```

`smrunner` loads the x86 extension, `smrunner64` the x64 one.

The table of Windows time zones, `extension/src/core/windows_zones.cpp`, is generated from the Unicode CLDR's
`windowsZones.xml` by `tools/windows-zones.py`, whose header names the CLDR release and the commands.

The unit tests also build without AMBuild, for quick turns:

```
cd extension
g++ -std=c++17 -Wall -Werror -Isrc/core -Itests src/core/*.cpp tests/*.cpp -o /tmp/getopt-tests && /tmp/getopt-tests
```

## AI disclosure

AI helped build this project. If that bothers you, no hard feelings - this project is just not for you.

## License

sm-getopt is licensed under the GNU General Public License version 3, with the same exceptions SourceMod grants; see
[LICENSE.txt](LICENSE.txt). The release installs it into `addons/sourcemod/licenses/getopt/`. The table of Windows time zones comes from the Unicode
CLDR and is under the Unicode License ([licenses/Unicode-CLDR.txt](licenses/Unicode-CLDR.txt)).
