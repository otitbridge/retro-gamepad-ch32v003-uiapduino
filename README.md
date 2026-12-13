# Retro USB Gamepads for UIAPduino

[日本語](README.ja.md)

Convert original Famicom, SNES, N64, GameCube and Wii Classic controllers into USB gamepads using the low-cost CH32V003-based UIAPduino. Tested with Delta on iPhone.

The firmware runs on the UIAPduino Pro Micro CH32V003 V1.4. Use one board per controller and choose the firmware for your controller.

## Controllers and downloads

The release ZIPs include prebuilt BINs for initial installation and subsequent updates. The setup guides cover wiring, flashing from a Mac, and selecting the controller in Delta.

| Controller | Firmware release | Setup guide | Browser input tester |
| --- | --- | --- | --- |
| Famicom 1P and 2P | [v2.3.0 preview](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.3.0) | [Famicom (Japanese)](docs/getting-started-famicom.md) | [Famicom tester](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/famicom/) |
| SNES / Super Famicom | [v2.1.0](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.1.0) | [SNES (Japanese)](docs/getting-started-sfc.md) | [SNES tester](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/sfc/) |
| Nintendo 64 | [v2.1.0](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.1.0) | [N64 (Japanese)](docs/getting-started-n64.md) | [N64 tester](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/n64/) |
| Wii Classic Controller | [v2.2.0](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.2.0) | [Wii Classic (Japanese)](docs/getting-started-wii.md) | [Wii Classic tester](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/wii/) |
| GameCube | [v2.4.0](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v2.4.0) | [GameCube (Japanese)](docs/getting-started-gamecube.md) | [GameCube tester](https://otitbridge.github.io/retro-gamepad-ch32v003-uiapduino/gamecube/) |

### Controller-specific notes

- **Famicom:** Use the matching 1P or 2P BIN. The 2P microphone is reported as a gamepad button. In-game microphone behavior in Nestopia UE is unverified.
- **Nintendo 64:** The analog stick is mapped to the left stick, and the C buttons to the four right-stick directions.
- **Wii Classic:** The two sticks report analog values. L and R register at the click, and ZL and ZR are separate digital inputs.
- **GameCube:** Both sticks and the L/R trigger travel report analog values. Rumble is deferred.

To use a browser tester, connect the programmed board, open the matching page, and press and release the controller's physical A button.

## Development and license

- [Build instructions (Japanese)](docs/build.md)
- [Development and hardware validation notes (Japanese)](docs/development/README.md)
- [MIT license](LICENSE) and [third-party notices](releases/THIRD_PARTY_NOTICES.md)

The [legacy v1.0.0 SNES USB keyboard release](https://github.com/otitbridge/retro-gamepad-ch32v003-uiapduino/releases/tag/v1.0.0) is also available.
