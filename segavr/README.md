# Sega VR for Genesis Plus GX

This is a version of the RetroArch core [Genesis Plus GX](https://github.com/libretro/Genesis-Plus-GX) with a simulated Sega VR headset. Sega VR was a headset for the Mega Drive / Genesis. It was shown in 1993 and never released.

Two games work with it:

| Game | Head tracking | 3D picture |
| --- | --- | --- |
| [Nuclear Rush](https://github.com/DickBlackshack/SegaVR-NuclearRush/releases) | Yes | Yes |
| [Iron Hammer](https://www.gamingalexandria.com/wp/2025/12/sega-channel-prototype-sega-genesis-roms/) (Sega Channel version, November 1995) | Yes | No |

The games are not included.

## Iron Hammer

Iron Hammer was made for Sega VR, but it was only released on the Sega Channel, without support for the headset. The headset driver and the code that turns the view are still in the ROM. Only the calls are missing. The core adds them when it loads the game, so the original file works.

`iron-hammer-sega-vr.ips` makes the same change to the file itself, for other emulators with a Sega VR headset. It needs the file with the SHA-1 `f17d4a88e83487d0d99dff38c13e85414ee9fc25`.

## Installing

1. Download the file for your system from the [releases](../../../releases) and unpack it.
2. In RetroArch, open **Load Core → Install or Restore a Core** and select the core file.
3. Load the game with the core **Genesis Plus GX (Sega VR)**.

The headset is connected automatically for the two games. The normal Genesis Plus GX core stays as it is.

## Controls

| | |
| --- | --- |
| Look around | Right stick, mouse, or L2 and R2 |
| Look ahead again | R3 or the middle mouse button |
| Shoot | Left and right mouse button, or the normal buttons |

RetroArch only sends the mouse to the game after **Grab Mouse** (F11).

## Picture

**Core Options → Input → Sega VR Picture**

- **left eye**: normal picture
- **anaglyph**: 3D picture for red and cyan glasses, red on the left
- **side by side**: 3D picture for 3D displays and headsets
- **original**: the pictures for both eyes in turn, as the game sends them. This flickers strongly and can be a problem for people with photosensitive epilepsy.

If the 3D picture in Nuclear Rush is uncomfortable, change it with **Focus** in the menu of the game.

## What is known about the headset

The simulation follows the comments in Sega's driver (version 3.6, December 28, 1993), which is part of the source code of Nuclear Rush. It was not tested with a real headset. The article [Sega VR head tracker driver](https://hiddenpalace.org/Sega_VR_head_tracker_driver) describes the signals.

The code is in [`core/input_hw/segavr.c`](../core/input_hw/segavr.c).

## Credits

- Genesis Plus GX by Charles MacDonald and Eke-Eke
- Sega VR support by Andrei Kiralv and Red (Claude, by Anthropic)
- Rich Whitehouse restored Nuclear Rush and made the [first emulator with Sega VR](https://github.com/DickBlackshack/SegaVR-DGenSDL) in 2020
- Kenneth Hurley preserved the source code of Nuclear Rush
- The Video Game History Foundation, Gaming Alexandria and Sega Channel Guy preserved Iron Hammer

The license is the same as for Genesis Plus GX, see [LICENSE.txt](../LICENSE.txt). It doesn't allow commercial use.
