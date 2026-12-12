# Spotify Radio v2.0.1

## What’s new

Spotify Radio v2.0.1 is a maintenance release for Spotify desktop, YouTube Music through YTMDesktop, and local music. Each source now has its own station artwork and name. Select a source in the installer while the runner is closed.

| Source | In-game station name |
| --- | --- |
| Spotify desktop | Spotify Radio |
| YouTube Music through YTMDesktop | YT Music Radio |
| Local music folder | Local Music Radio |

## Fixes and improvements

- **Headphones and receiver transitions.** Tuning away from the custom station silences its audio without pausing the music source. A confirmed receiver power-off can pause playback. The mod only resumes playback it paused and respects manual pauses.
- **Track controls.** J/L and Square/X or Circle/B skip tracks only when the radio selector is open, the custom station is selected and highlighted, and the game has focus. Bindings are configurable. The controls remain experimental.
- **Native track information.** Improved YTMDesktop title and artist refresh in the open radio wheel, including manual skips and automatic track advances. Spotify desktop and local music retain the shared native metadata path.
- **Portable radio volume.** Low, Medium, and Loud now change playback gain without restarting a track. The shared spatial mix and the default 35-meter exterior vehicle range are preserved.
- **Installer.** The English and Spanish installer remembers validated runner and game folders, handles explicit ViceHook/VISE selection and migration, and preserves preferences and verified backups. Resource recovery checks were tightened, and uninstall continues to respect resources shared by multiple runners.

## In-game validation

All six combinations were tested successfully in **VODKA**. The maintainer confirmed the headset and track-control fixes in-game.

| Source | ViceHook | VISE |
| --- | --- | --- |
| Spotify desktop | Passed | Passed |
| YouTube Music through YTMDesktop | Passed | Passed |
| Local music | Passed | Passed |

The results apply to the tested VODKA setup. Other runners, game builds, and hardware configurations may behave differently.

## Installation

Download **SpotifyRadio-v2.0.1.zip**, verify its SHA-256, then extract and run **SpotifyRadioSetup.exe** with the runner closed. The same installer is also available as a direct download. Use **Update** for an existing installation. The installer includes its required runtime.

Spotify desktop and YTMDesktop use audio from their desktop applications. Keep the runner on its normal output and assign only the selected app to a separate inaudible output. Local music can work offline and depends on Windows Media Foundation codecs. See the [English and Spanish installation guide](https://github.com/alexguale0508/LARP-SpotifyRadio/blob/main/INSTALL.txt) for audio setup, loader migration, and safe restoration. Linux and Proton support is deferred.

The installer is the exact executable used for in-game validation. Its SHA-256 is **7be2d41eb5a03fd77779fdb0e3b287ce3f14d21a988234ef5e756f4eb92111fd**. The [v2.0.1 source tag](https://github.com/alexguale0508/LARP-SpotifyRadio/tree/v2.0.1) preserves the validated source files byte for byte.

## Credits

Special thanks to [SardineCat](https://github.com/SardineCat) for the original YT Music Radio artwork and for the native metadata, YTMDesktop, and personal-receiver work that informed this release. Thanks also to Yannam-Builds, Yuykkk, Nipeno, letilav0, and everyone who contributed to earlier releases. The [credits and license notices](https://github.com/alexguale0508/LARP-SpotifyRadio/blob/v2.0.1/CREDITS.md) retain the full attributions.
