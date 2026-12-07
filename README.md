<img src="icons/notivox-128.png" alt="" width="96" align="right">

# Notivox

Notivox reads aloud the notifications of the Sailfish OS apps you choose, and tells you who is calling while the phone rings: in your headphones, or on the loudspeaker for the apps, calls and summaries you allow. Speech is produced on the phone itself by the [Piper](https://github.com/rhasspy/piper) neural text-to-speech engine. Nothing is sent over the network.

This project was vibe-coded with Claude Opus 5.5.

## What it does

The service listens to every notification posted on the phone, native or from Android App Support. Everything is set per app, in the Apps page: when a notification arrives, it is ignored, read by its title only (to know who wrote without hearing the message), or read in full, in headphones or, if you allow it for that app, on the loudspeaker. A new app is ignored, except Messages and calls.

For an incoming call, Notivox says the contact's name, or the number if it is not in your contacts, a few times while the phone rings. The announcements stop as soon as you answer or decline.

With a Bluetooth headset, Sailfish switches the headset's audio profile to "off" while the phone rings, and only opens the call profile once you answer: nothing, not even the ringtone, reaches the headset during the ringing. Notivox switches the headset back to its music profile (A2DP) for the announcement. When you answer, the system moves the headset to the call profile by itself. Notivox also moves the ringtone into the headset, lowered while it speaks (setting in the Incoming calls page). If the headset cannot be woken, Notivox stays silent, unless you allow it to use the loudspeaker in the Incoming calls page.

By default nothing is ever spoken on the phone's loudspeaker: Notivox talks when Bluetooth or wired headphones are in use. The loudspeaker can be allowed app by app, for calls, and for the summary.

Each message is read by a voice in its own language when one is installed: a message in English is read by an English voice, a message in French by a French voice. Voices are downloaded from the settings page, from the public Piper voice repository, in more than fifty languages. For a language without a Piper voice, the much more robotic but very wide eSpeak NG voice can step in.

A spoken summary reads the notifications still shown in the Events view. After a greeting, and optionally the date, time, weather and today's next appointments, it says how many notifications there are; then, app by app, according to that app's summary setting, it gives their count, their titles or their full content, framed by short beeps. It can be started from the settings, from Situations (`notivox-ctl events`, or `notivox-ctl events-speakers` to use the loudspeaker when no headphones are connected), or automatically when headphones connect. Notifications can optionally be cleared once read. The weather comes from the free Open-Meteo service and needs an Internet connection.

While Notivox speaks, music and podcasts are paused, and they resume afterwards. A short press on the headset's play/pause button stops Notivox and resumes the playback it had paused. Sailfish does not send that press to Notivox but to a media player of its choice, often the first one started; Notivox notices the command, stops, and pauses that player again if it was not the one playing. With two players open (a podcast app and Deezer, say), the other player may therefore be heard for a fraction of a second.

Reading can be controlled in four ways: the main switch, a timed pause (15 minutes, one hour, two hours, until tomorrow morning), quiet hours by day and time, and the [Situations](https://forum.sailfishos.org/t/situations-application-feedback/16333) app through a command or a D-Bus signal.

## Installing

[![Add to Harpoon](add-to-harpoon.png)](https://github.com/JuhaniLehtimaeki/Harpoon)

With [Harpoon](https://github.com/JuhaniLehtimaeki/Harpoon), scan this code (or add `https://github.com/solboki/notivox`) to install the package and follow its updates.

Or download `notivox-2.1.0-1.aarch64.rpm` from the [Releases](https://github.com/solboki/notivox/releases) page, copy it to the phone, then in a terminal:

```
devel-su pkcon install-local notivox-2.1.0-1.aarch64.rpm
```

The package is for 64-bit ARM phones (aarch64) and weighs about 21 MB, most of it being the Piper engine.

Notivox has no app icon: its settings are in **Settings › Voice notifications** (the name follows the system language). The background service starts with the phone. When you first open the page, it offers to download a voice in your language (about 60 MB for a "medium" voice, 28 MB for a "low" one). Then open **Apps**: apps appear there with their first notification. Only Messages and calls are read by default; for every other app, choose what is read on arrival and in the summary.

## Situations and the command line

`notivox-ctl` changes the same state as the main switch of the settings page:

```
notivox-ctl on              # turn reading on (and end a pause)
notivox-ctl off             # turn reading off
notivox-ctl toggle
notivox-ctl pause 60        # pause for 60 minutes
notivox-ctl resume
notivox-ctl status
notivox-ctl say "Some text"
notivox-ctl events          # read the Events view summary (headphones only)
notivox-ctl events-speakers # same, on the speaker if no headphones
notivox-ctl stop            # stop reading
notivox-ctl preview         # show what the summary would read
notivox-ctl log             # show the log
notivox-ctl contact NUMBER  # look a number up in the address book
```

In Situations, add a "run command" action with one of these lines. If you prefer D-Bus, the same orders exist as signals on the session bus, path `/org/notivox`, interface `org.notivox.Control`: `Enable`, `Disable`, `Toggle`, `Resume`, `Pause` (int32, minutes), `Say` (string), `Summary` (with the string `speaker` to allow the loudspeaker) and `Stop`. Signals can be sent by any program, so `Say` and `Summary` sent this way obey the usual rules (headphones, pause, quiet hours); `notivox-ctl` adds a token, kept in `~/.config/notivox/control-token`, that lets its commands override them.

```
dbus-send --session --type=signal /org/notivox org.notivox.Control.Pause int32:30
```

## Points to check on your phone

Some parts depend on how each Sailfish device is set up and could only be tested on a simulated bus. If something does not work, switch on **Advanced options › Verbose log**, reproduce the problem, then use **Show the log** on the same page, or run `notivox-ctl log` in a terminal.

Headphone detection relies on `pactl` (run in English, whatever the phone's language), with a fallback that asks BlueZ whether an audio device is connected. If your wired headphones are not recognised, the option "Read if the output is not recognised" lets Notivox talk anyway.

The voice is played as a "notification" audio stream, sent by name to the headphones, for notifications and calls alike. If the voice does not reach the headphones, these stream properties can be changed in the advanced options.

If calls are announced with the number instead of the name, `notivox-ctl contact NUMBER` shows how many numbers were read from the address book and the last error. The Sailfish address book, the store of the Events view and the calendar are reserved for privileged programs. Notivox ships a tiny helper, `/usr/libexec/notivox/notivox-helper`, installed with that right, which copies your own data to `~/.cache/notivox/`, readable by you only, when it is needed: the address book at an incoming call, the Events view for the summary, the calendar for today's appointments. It accepts nothing but these three words and gives up its right before writing anything. If it fails, calls are announced with the number and the summary is empty. The service erases each copy as soon as it has read it, and Notivox's folders can only be read by you.

The helper widens access to this data: any program of your session that is not sandboxed by Sailjail can run it, as Notivox does, and read your address book, the Events view and your calendar. Sandboxed apps cannot. Do not install Notivox if you run unsandboxed programs you do not trust.

## Tested with

Notivox 2.0.0 was tested in French on a Jolla Phone 2026 (Sailfish OS 5) with Bose QuietComfort Ultra Earbuds (2nd Gen), Apple AirPods Pro (2nd generation), Powerbeats Pro and wired headphones, with Sailcast and Deezer (through App Support) as media players.

## Uninstalling

Notivox has no icon in the app grid. Uninstall it from **Settings › Voice notifications › Advanced options › Uninstall Notivox**, from Harpoon, or in a terminal:

```
devel-su pkcon remove notivox
```

Uninstalling erases what Notivox left in your folder: `~/.cache/notivox` (with its copies of the address book, the Events view and the calendar), `~/.local/share/notivox` (the downloaded voices) and `~/.config/notivox` (the settings). The settings page offers to keep the voices and settings, for a later reinstallation.

## Building from source

Building is done on a Debian or Ubuntu computer:

```
sudo apt install rpm gcc-aarch64-linux-gnu curl qttools5-dev-tools
./make-dist.sh
```

The script downloads the Piper release for aarch64 and a newer libstdc++ from Debian 11 (Piper needs version 3.4.26, newer than the one shipped with Sailfish OS), compiles the privileged helper, compiles the translations, then produces the RPM and a source archive in `dist/`.

GitHub Actions runs the same script on every push (`.github/workflows/build-rpm.yml`): the RPM of a test build, numbered `0.ci<run>`, is in the run's artifacts.

To release a new version, change the number in two places: `Version:` in `rpm/notivox.spec` and `VERSION` in `sailfish/notivox-daemon` (the build stops if they differ). Add an entry to `CHANGELOG.md` and to the `%changelog` of the spec file, then push a `vX.Y.Z` tag: GitHub Actions builds the RPM and publishes the Release, with the `CHANGELOG.md` entry as its notes.

## Tests

The service can be tested on a Linux computer without a phone. The test script starts a temporary D-Bus bus, sends notifications, incoming calls, Situations commands, a simulated Events view, calendar and media player on it, and checks what the service would have said and done:

```
pip install dbus-next
PIPER_DIR=/path/to/piper_x86_64 VOICE=/path/to/fr_FR-siwis-medium.onnx ./tests/run-tests.sh
```

`PIPER_DIR` is the unpacked x86_64 Piper release, `VOICE` a French Piper voice (with its `.onnx.json` next to it).

## Source layout

| Folder | Content |
|---|---|
| `sailfish/` | The service (Python, needing only `python3`, `dbus-monitor`, `dbus-send` and `pactl`), the `notivox-ctl` command, the privileged helper, the systemd unit and the script placing the Settings entry. |
| `app/` | The settings page, shown in the Settings app: Silica interface (QML) and Python backend (PyOtherSide). |
| `settings/` | The entry that adds the page to the Settings app. |
| `translations/` | Translations of the page title in the Settings list. |
| `data/` | The list of Piper voices offered for download. |
| `icons/` | The project icon, and the icon of the Settings entry. |
| `rpm/` | The Sailfish package description, and the hidden launcher that gives the package its name and icon in Harpoon. |
| `tests/` | Tests of the service on a simulated D-Bus bus. |

## License

Notivox is free software, released under the GNU GPL version 3 or later. The full text is in the `LICENSE` file.

The package also contains Piper and ONNX Runtime (MIT licence), eSpeak NG (GPL version 3) and the GCC runtime libraries (GPL version 3 with the GCC runtime library exception). Voices are downloaded separately and each comes with its own licence, shown in its model card on the Piper voices repository.
