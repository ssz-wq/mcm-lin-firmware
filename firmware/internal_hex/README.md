# Internal HEX files

This component embeds up to 5 Intel-HEX files into the MCM firmware so that the MCM can program
them into the slave without a file ever being sent over WLAN or USB. The operator selects one
of them in the web UI and starts program or verify with the buttons below the list.

Copy the HEX files into this folder with any name ending in `.hex`. Every such file is
embedded into the firmware image at build time, at most 5 files; with more files the build
stops with an error. The web UIs list them in alphabetical order of the file names. Without
any file the firmware builds as before and the web UIs do not show the internal HEX section.

The label shown in the selection list is the file name without `.hex`. For a different label
create a text file with the same name and the extension `.txt` (e.g. `motor_a.hex` and
`motor_a.txt`) holding one line of text, at most 80 characters. The HEX content itself is
never exported.

All `.hex` and `.txt` files in this folder are ignored by git (see `.gitignore`), so product
HEX files do not end up in the repository.

## Usage

- WLAN: the web UI served by the MCM shows the section "Internal HEX" on the PPM page
  (WebSocket command `bootloader` with `internal: true` and `slot`, see `WSS_API.md`).
  Slots are numbered 1..5 in alphabetical order of the file names.
- USB without WLAN: the WebUSB UI (mcm-ui, PPM > One2One) shows the same section. It uses
  these bulk commands in PPM bootloader mode (vendor request `0x33`):
  - `0x3302` PPM_DO_BTL_ACTION_INTERNAL: the 8 byte payload of `0x3300` PPM_DO_BTL_ACTION
    (bitrate, manpow, broadcast, memory, action) followed by 1 byte slot number (1..5);
    memory is ignored, always flash.
  - `0x3303` PPM_INTERNAL_HEX_INFO: no payload; the response holds the number of slots and
    then per slot 1 byte availability (1 = available), 1 byte label length and the label.

Remember that the HEX files are stored in plain text in the ESP32 flash unless ESP32 flash
encryption is enabled.
