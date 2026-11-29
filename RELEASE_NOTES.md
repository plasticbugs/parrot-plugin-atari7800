The first release.

- Atari 7800 games as `.a78` files of up to 144 KB, anywhere on the card. Press A on one in the menu to play it.
- You don't need the 7800 BIOS. With MAME's `7800.u7` in `/A7800`, games start through it as on a real 7800.
- Play with the console's controllers or USB pads on a powered hub. Controller 2 or a second pad is player 2, or the second stick in a game that has one.
- The picture is squeezed from 320 x 224 to 256 x 192 in the console's 15 colors, up to 30 times a second. The game runs at full speed.
- The TIA's and the POKEY's voices play on the console's sound chip. Sampled speech doesn't play.
- There's no XM module, High Score Cartridge, light gun, paddle or trackball. Carts with a POKEY at $0450 and Versaboard carts don't run.
- It runs the cart at 200 MHz.

It's made with MAME 0.288's a7800 driver (BSD 3-Clause), MAME's a7800 software list (CC0), the Parrot Cart plugin template and SDK (MIT), TinyUSB (MIT) and the Raspberry Pi Pico SDK (BSD 3-Clause). The README and THIRD-PARTY.md have the full credits. The plugin has no BIOS or games in it.

Source: https://github.com/plasticbugs/parrot-plugin-atari7800/tree/v0.1.0
