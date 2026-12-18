# Changelog

## 2.2.5 (2026-12-18)

- Fixed: with a wired (USB-C) headset, incoming calls were not announced and the ringtone only played on the loudspeaker. While the phone rings, Sailfish switches its output to the loudspeaker, and Notivox concluded that no headset was plugged in. It now recognises a plugged-in headset by its port, switches the output back to it for as long as the phone rings, and leaves the routing to the phone once the call is answered or over. The ringtone follows in the headset, at the headset's media volume, lowered while the voice speaks, as with a Bluetooth headset. Thanks to mafe65 for the report.

## 2.2.4 (2026-12-12)

- Fixed: the ringtone got quieter from one call to the next, down to silence, on the loudspeaker too. Notivox lowers the ringtone it sends to the Bluetooth headset, and lowers it again while the voice speaks; the phone remembered these changes and started the next ringtone from there. Notivox now puts the phone's remembered ringtone volume back as it was once the call is over. Thanks to mafe65 for noticing. If your ringtone has become too quiet, move the ringtone volume slider in the phone's sound settings once: that resets it.

## 2.2.3 (2026-12-12)

Many thanks to mafe65 on the Sailfish OS forum, and to his wife who made the test calls: their logs and their patient testing uncovered and helped fix a major bug. On a stock phone, the caller's name was never heard in a Bluetooth headset (see 2.2.2 below, which was withdrawn and is completed by this version).

- Once the call is answered or over, Notivox leaves the audio routing to the phone: it no longer starts an announcement for a call that has just stopped ringing, and stops moving the announcement and the ringtone to the headset.
- Fixed: music was sometimes not restarted after a call. Notivox asked the players too late, when the phone had already paused them. It now follows their state changes, and restarts a player that stopped playing in the seconds before the call.
- Fixed: switched off, paused or during quiet hours, Notivox still woke the Bluetooth headset at each incoming call. It now leaves it alone.

## 2.2.2 (2026-12-11)

- Fixed: with a Bluetooth headset, the caller's name was played but not heard. While the phone rings, Sailfish routes media to the loudspeaker, and its audio policy moved the announcement there and muted it, although Notivox had sent it to the headset. Notivox now watches its announcement during the ringing, puts it back in the headset and unmutes it. On a phone where this happens, the announcement starts with half a second of silence so that the beginning of the name is not lost.
- Fixed: the ringtone could take until the second announcement to reach the Bluetooth headset. Waking the headset can make the phone restart its ringtone, and the new one stayed on the loudspeaker. Notivox now keeps looking for it for a few seconds.

## 2.2.1 (2026-12-11)

- Fixed: some voices produced no sound ("Piper n'a pas produit de son" in the log), for example the German voice Thorsten (medium). Their configuration lists diphthongs among the phonemes, which the Piper program shipped with Notivox refuses. Notivox now gives it a corrected copy of the configuration.
- Verbose log: half a second into a call announcement, the state of the audio streams is written down (output, volume, muted or held back), to understand an announcement that was played but not heard.

## 2.2.0 (2026-12-10)

- **The voice follows the phone's volume.** Sailfish applies the volume keys to music only: Notivox's voice played at full scale, which in a Bluetooth headset is 20 to 40 dB louder than music at a usual listening level, and the volume slider could not go low enough. The voice now gets the phone's media volume, like music, and the volume keys act on it. In Voices and languages, a slider sets the voice louder or quieter than music (20 to 400 %), and a switch brings back the previous fixed level.
- During a call, the voice and the ringtone sent to the Bluetooth headset take the volume the phone remembers for that headset (while it rings, the current volume is the loudspeaker's). The ringtone in the headset no longer plays at full scale. The level is the one set before the call: while it rings, Sailfish gives the volume keys to the ringtone, not to the music.
- Fixed: on a first start, the language of the announcements was French on every phone. It is now the phone's language (it can still be changed at the top of the settings page).

## 2.1.0 (2026-12-07)

- **Uninstall from the settings page**: Advanced options › Uninstall Notivox. The system removes the package, as for an app of the app grid. A switch keeps the voices and settings for a later reinstallation.
- Uninstalling, from anywhere (settings page, Harpoon, `pkcon remove`), erases Notivox's files in your folder: the copies of the address book, the Events view and the calendar, and, unless you chose to keep them, the voices and settings.
- New icon. Notivox appears in [Harpoon](https://github.com/JuhaniLehtimaeki/Harpoon) with its name and icon (hidden launcher, not shown in the app grid; from Harpoon it opens the settings page). QR code in the README.
- The RPM is built by GitHub Actions; a version tag publishes the Release.
- **Faster call announcements.** The main voice is loaded when the service starts, so the first announcement no longer waits one to two seconds for the model. The announcement prepared when the call arrives is reused instead of being synthesised a second time in parallel (the two syntheses wrote the same file, one failed and Piper was restarted); the address book is read once per call.
- **Ringtone in the headset.** While it rings, Sailfish only plays the ringtone on the loudspeaker. Once Notivox has woken the Bluetooth headset for the announcement, it sends the ringtone there too, lowered while the announcement speaks. In the silent and vibrate profiles, you hear beeps in the headset instead of the ringtone. Can be turned off in the Incoming calls page.
- **Music resumes after a call.** The players that were playing when the call came in are restarted once it is over and the headset is back in music mode. Can be turned off.
- Fixed: music paused for a notification could restart under the ringtone, between two call announcements.
- **Security: a message could control Notivox.** Notifications were read from the text printed by `dbus-monitor`, which shows line breaks as they are: an SMS or a chat message with a well-crafted text could pass for a command (read the whole Events view aloud on the loudspeaker, say anything, switch Notivox off). Messages are now read in binary form, as D-Bus sends them.
- **Security: commands from other programs stay within the rules.** `Say`, `Summary`, `Test` and `TestVoice` signals may override the rules (headphones, pause, quiet hours) only when they carry the token that `notivox-ctl` and the settings page read in `~/.config/notivox`, out of reach of sandboxed apps. Without it, for example from `dbus-send` in Situations, they are obeyed within the rules.
- Fixed: a press on the headset button during the summary could let one more sentence through.
- **Privacy: no lasting copies.** The copies of the address book, the Events view and the calendar made by the privileged helper are erased as soon as they have been read (they stayed in `~/.cache/notivox`). Notivox's folders and files can only be read by you (the cache and the log were readable by others). The sentences of the summary are erased once it has been read, and the cache of call announcements keeps at most 100 recent ones.
- **Security: stricter privileged helper.** It opens the databases one folder at a time without following links, checks that the `privileged` folder really belongs to the privileged group, accepts only regular files, and gives up its right entirely. The README now says what the helper allows.
- Fixed: two readers could write the same copy at once (a call during the summary); a failed address book read was not retried for a minute.
- Fixed: two summaries started together overwrote each other's sentences.
- **More robust.** An unexpected error can no longer silence Notivox for good (the reading thread could stop while the service looked alive), and a malformed setting no longer stops the service. Stopping or updating Notivox while it speaks gives the sound back to the apps it muted and restarts the players it paused. A stream muted while another failed is no longer forgotten.
- Fixed: the `pactl subscribe` that watches the headphones outlived a service that was killed. Each one holds a PulseAudio connection; past 64, PulseAudio refuses every new client, and nothing could be read aloud any more. It now ends with the service.
- Installing or updating Notivox closes the Settings app, which kept the previous version of the page in memory until the phone restarted.
- The weather town search no longer freezes the settings page, and "Searching…" no longer stays on screen.
- GitHub Actions: only the release job, run for a version tag, may write to the repository.
- Fixed: a text starting with "-" was read by the eSpeak NG voice as an option (for example, reading a file aloud).
- The package now requires `python3-sqlite` (caller names, summary and calendar failed silently without it), `pulseaudio`, `dbus` and `glib2`.

## 2.0.0 (2026-11-07)

First published version since 1.1.1. It gathers the development versions 1.2.0 to 1.7.1, detailed below.

- **Spoken summary of the Events view.** A greeting, then optionally the date and time, the weather of a chosen town (Open-Meteo) and today's next appointments from the Calendar; the number of notifications; then, app by app, their count, their titles or their full content, framed by short beeps; a closing sentence. It can be started from the settings page, from Situations (`notivox-ctl events`, or `notivox-ctl events-speakers` to allow the loudspeaker), or automatically when headphones connect. Notifications read can be cleared from the Events view.
- **Everything is set per app**, in the Apps page: on arrival (ignore, titles, everything, optionally on the loudspeaker) and in the summary (ignore, count, titles, everything). New apps are ignored, except Messages and calls.
- **Music and podcasts are paused** while Notivox speaks and resume afterwards. A short press on the headset button stops Notivox and resumes the playback.
- `notivox-ctl preview` shows what the summary would read; `notivox-ctl stop` stops reading.
- The privileged helper, now `notivox-helper`, also copies the Events view store and the calendar.
- Better language detection between neighbouring languages.

The development versions below were not published.

## 1.7.1 (2026-11-07, not published)

- Fixed: after a press on the headset button, the summary went on with its next sentence and paused the music again. Interrupting now also stops the preparation of the remaining sentences.
- Audio streams are only muted when no pausable player was playing; when a player such as Deezer has been paused, nothing else is muted.

## 1.7.0 (2026-11-07, not published)

- Music and podcasts no longer play under the voice. When Notivox starts speaking (a notification or the summary), the players that are playing are paused; they resume when it falls silent. Audio streams that cannot be paused (some Android apps) are muted instead. During a summary, playback is paused once and resumed once, at the end. Can be turned off in the advanced options.
- Headset button: a press while Notivox speaks stops it, and the playback it had paused resumes. If the press restarted a player that was not playing before, that player is paused again.

## 1.6.1 (2026-11-07, not published)

- Headset button, second approach. Sailfish does not hand the button to Notivox: it sends the command to another player, usually the first one started (a podcast app in the test). While it speaks, Notivox now watches the commands sent to media players; when one passes, it stops reading and, if the press restarted that player, pauses it again within a fraction of a second.

## 1.6.0 (2026-11-07, not published)

- A short press on the headset's play/pause button stops the reading in progress, including the rest of the summary; "next track" skips to the next notification. While it speaks, Notivox presents itself to Sailfish as a media player (MPRIS), and withdraws as soon as it falls silent, so the button goes back to the music player. If music is already playing, the button keeps controlling the music. Can be turned off in the advanced options.
- The weather announcement names the town: "Météo à Blois, brouillard et 7 degrés."

## 1.5.0 (2026-11-07, not published)

- New summary option: today's next appointments, with their start time and title, read from the Sailfish Calendar. Repeating events (daily, weekly, monthly, yearly), cancelled and moved occurrences and hidden calendars are taken into account. All-day events are announced first.
- The weather town is chosen from a list of suggestions shown while typing, and the chosen town stays in the field. A town chosen with the previous version is kept.
- The privileged helper also copies the calendar database.

## 1.4.0 (2026-11-07, not published)

- All settings are made per app, in the Apps page. On arrival of a notification: ignore, read the titles, or read everything, with an option to read on the loudspeaker when no headphones are connected. In the summary: ignore, give the count, read the titles, or read everything. A new app is ignored in both cases, except Messages and calls, read in full. The notification families and their settings are gone; existing settings are converted.
- Lighter summary. After the greeting, the date and time (optional) and the weather (optional, from Open-Meteo for a town chosen in the settings), it only says how many notifications there are, without listing the apps. Notifications are no longer numbered: a beep opens and closes each app's block and separates its notifications.
- "Titles" mode: the sender or subject; when the title is only the app name (as with Facebook), the first sentence of the text is used.
- Links starting with "www." are no longer read aloud.

## 1.3.0 (2026-11-07, not published)

- New form of the spoken summary: a greeting with the date and time; the total number of notifications and the apps they come from; then, for each app, its number of notifications and, when it is read in full, each one numbered and separated by a short beep; a closing sentence. Short pauses separate the parts. Available in French, English, German, Spanish and Italian.
- Each notification family can be set to "do not announce", "announce the count" or "read everything", and any app can override its family's setting from its own page.
- `notivox-ctl events` reads the summary in headphones only; `notivox-ctl events-speakers` reads it on the loudspeaker when no headphones are connected. `notivox-ctl preview` shows what would be read.
- Phrases are synthesised one after the other while the previous one plays, so the summary starts quickly and flows without gaps.

## 1.2.0 (2026-11-07, not published)

- New spoken summary of the Events view. It announces how many notifications each app has, then reads them in full, each in its own language. It reads every notification still shown, not only new ones.
- It can be started from the new "Spoken summary" settings page, with `notivox-ctl summary` (for Situations), or automatically when headphones connect (optional, off by default). The same summary is not repeated within half an hour, and headset changes caused by a call are ignored.
- Option to clear from the Events view each notification read in full.
- Choice of notification families included: messages, missed calls, emails, calendar and reminders, system, other apps.
- `notivox-ctl stop` interrupts the reading; `notivox-ctl events` shows what the summary would read.
- The privileged helper is renamed `notivox-helper` and also copies the notification store.
- Better language detection between neighbouring languages (French text no longer read in Spanish).

## 1.1.1 (2026-11-06)

- The Settings entry sits right after "Sounds and feedback". Its position is computed at installation from that entry's own order number.
- New line icon in the style of the Sailfish theme: it is installed as a theme icon, so the system draws it black on light ambiences and white on dark ones, at the same size as the other icons.

## 1.1.0 (2026-11-06)

- The settings are no longer an app with its own icon: they are a page of the Settings app, named "Voice notifications" in the system language (Notification vocale, Sprachbenachrichtigung, etc.).
- The service starts with the phone by default. Switching it off in the advanced options keeps it stopped, even after a restart, until it is switched on again.

## 1.0.6 (2026-11-06)

- Fixed: on recent Sailfish versions, calls were announced with the number instead of the caller's name. The address book no longer stores the display name in its `Contacts` table; Notivox now looks for it, in order, in the display labels, the first and last names, the nickname and the organisation.
- Leftover temporary sound files are removed when the service starts.

## 1.0.5 (2026-11-06)

- Faster call announcements. The caller is looked up and the sentence synthesised as soon as the call arrives, while the headset is being woken. The main language's voice stays loaded, so no time is lost loading the model. The fixed delay before the first announcement is removed (settings saved by earlier versions are updated). Sentences already spoken for a caller are kept, so a repeated call is announced at once.
- New `notivox-ctl contact NUMBER` command, to check why a caller's name is not found in the address book.

## 1.0.4 (2026-11-06)

- Incoming calls are now announced in Bluetooth headsets. While the phone rings, Sailfish sets the headset's audio profile to "off" and opens nothing else until the call is answered. Notivox switches the headset back to its music profile (A2DP) for the announcement; when you answer, the system moves it to the call profile by itself, as before. This can be turned off in the Incoming calls page.

## 1.0.3 (2026-11-06)

- Fixed: calls were announced on the loudspeaker. While the phone rings, Sailfish switches a Bluetooth headset to its call mode, whose audio only opens when the call is answered: the headset is still connected but receives no sound, and everything plays on the loudspeaker. Notivox now trusts only the audio outputs that actually exist, and stays silent in that case.
- New option in the Incoming calls page: announce on the loudspeaker when the headset cannot receive sound (off by default).

## 1.0.2 (2026-11-06)

- Fixed: incoming calls were announced on the phone's loudspeaker instead of the headphones. The call announcement used the ringtone's stream type, which Sailfish always plays on the loudspeaker; it now uses the same stream as notifications. Settings saved by earlier versions are updated automatically.
- The Voices page has a visible "Download another voice" entry, in addition to the pull-down menu.

## 1.0.1 (2026-11-06)

- Fixed: headphones were never detected when the phone is not set to English, because `pactl` translates its output. Nothing was therefore read.
- Fixed: no sound on phones whose default audio output is `sink.null`. The voice is now sent by name to the headphones, or to the speaker.
- The log is written to `~/.cache/notivox/notivox.log`, since Sailfish does not let the user read the system journal. It is shown in the app and by `notivox-ctl log`.

## 1.0.0 (2026-11-06)

First release.

- Reads aloud the notifications of the apps you choose, only in headphones (Bluetooth or wired) by default.
- Announces incoming calls with the contact's name, repeated while the phone rings.
- Piper neural voices, downloaded from the app in more than fifty languages, with automatic detection of each message's language and an eSpeak NG fallback voice.
- Per-app settings: on or off, full text or title only, forced language.
- Master switch, timed pause, quiet hours by day and time.
- `notivox-ctl` command and `org.notivox.Control` D-Bus signals for the Situations app.
