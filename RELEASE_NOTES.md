Changes since 0.1.3:

- Hold Select (minus) on a USB pad and press R to make it player 2, or L to make it player 1. One pad is enough to be player 2 now.
- Reset, Select and Pause work from both USB pads.
- The Switch 2 Pro Controller works, plugged in with a cable.
- New USB pads work as soon as the cart's firmware knows them (firmware 1.17 and later), without a new version of this plugin.
- When the cart's light is turned off in the menu (firmware 1.18), it stays off while you play.
- Files stored on the card in more than 1,024 pieces open now.
- The 7800 BIOS can go in /BIOS, which the plugin looks in first. /A7800 still works.

It's made with MAME 0.288's a7800 driver (BSD 3-Clause), MAME's a7800 software list (CC0), the Parrot Cart plugin template and SDK (MIT), TinyUSB (MIT), OGX-Mini's Xbox pad drivers (MIT) and the Raspberry Pi Pico SDK (BSD 3-Clause). The README and THIRD-PARTY.md have the full credits. The plugin has no BIOS or games in it.

Source: https://github.com/plasticbugs/parrot-plugin-atari7800/tree/v0.2.1
