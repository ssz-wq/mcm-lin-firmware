# WebSocket API Description

```json
{
  "id": <string>,           // optional
  "type": <string>,         // info|command|ack|error
  "payload": { ... }        // optional, message specific data
}
```

## Information Type

Request

```json
{
  "id": "my_message_id",
  "type": "info"
}
```

Response

```json
{
  "id": "my_message_id",
  "type": "ack",
  "payload": {
    "api_rev": 2,
    "model": "Melexis Compact Master LIN",
    "firmware_version": <string>
  }
}
```

## Command Type

Request

```json
{
  "id": "my_message_id",
  "type": "command",
  "payload": {
    "endpoint": <string>,
    "command": <string>,
    "params": { ... }
  }
}
```

Response

```json
{
  "id": "my_message_id",
  "type": "ack",
  "payload": { ... }
}
```

```json
{
  "id": "my_message_id",
  "type": "error",
  "payload": {
    "message": <string>
  }
}
```

### Bootloader

#### Program Memory

Request

```json
{
  "id": "my_message_id",
  "type": "command",
  "payload": {
    "endpoint": "bootloader",
    "command": "program",
    "params": {
      "hexfile": <string>,
      "memory": <string>,
      "manpow": <boolean>,
      "bitrate": <number>,
      "fullduplex": <boolean>,
      "txpin": <number>,
      "flashkeys": <array of numbers>
    }
  }
}
```

Memory key can have values `flash`, `nvram` or `eeprom`.

Response

```json
{
  "id": "my_message_id",
  "type": "ack",
  "payload": { }
}
```

#### Verify Memory

Request

```json
{
  "id": "my_message_id",
  "type": "command",
  "payload": {
    "endpoint": "bootloader",
    "command": "verify",
    "params": {
      "hexfile": <string>,
      "memory": <string>,
      "manpow": <boolean>,
      "bitrate": <number>,
      "fullduplex": <boolean>,
      "txpin": <number>,
      "flashkeys": <array of numbers>
    }
  }
}
```

Memory key can have values `flash`, `nvram` or `eeprom`.

Response

```json
{
  "id": "my_message_id",
  "type": "ack",
  "payload": { }
}
```

#### Internal HEX Files

A firmware built with HEX files in `firmware/internal_hex/` contains up to 5 of them (slots 1..5 in
alphabetical order of the file names).
The `program` and `verify` commands use one of them instead of `hexfile` when `internal` is `true`;
`slot` selects the file (1..5, default 1) and `memory` is then always `flash`. The HEX content is
never returned.

Request

```json
{
  "id": "my_message_id",
  "type": "command",
  "payload": {
    "endpoint": "bootloader",
    "command": "program",
    "params": {
      "internal": true,
      "slot": <number>,
      "manpow": <boolean>,
      "bitrate": <number>
    }
  }
}
```

Use the command `internal_info` (no parameters) to read which internal HEX files the firmware contains.

Response

```json
{
  "id": "my_message_id",
  "type": "ack",
  "payload": {
    "available": <boolean>,
    "slots": [
      {
        "slot": <number>,
        "label": <string>
      }
    ]
  }
}
```

`slots` only lists the slots that hold a file. `label` is the HEX file name without `.hex`, or the first
line of a `.txt` file with the same name.

### Power Output

#### Control

Request

```json
{
  "id": "my_message_id",
  "type": "command",
  "payload": {
    "endpoint": "power_out",
    "command": "control",
    "params": {
      "switch_enable": <boolean>
    }
  }
}
```

Response

```json
{
  "id": "my_message_id",
  "type": "ack",
  "payload": { }
}
```

#### Status

Request

```json
{
  "id": "my_message_id",
  "type": "command",
  "payload": {
    "endpoint": "power_out",
    "command": "status"
  }
}
```

Response

```json
{
  "id": "my_message_id",
  "type": "ack",
  "payload": {
    "switch_enabled": <boolean>
  }
}
```

### System

#### Wifi

Request

```json
{
  "id": "my_message_id",
  "type": "command",
  "payload": {
    "endpoint": "system",
    "command": "wifi"
  }
}
```

Response

```json
{
  "id": "my_message_id",
  "type": "ack",
  "payload": {
    "link_up": <boolean>,
    "ip": <number>,
    "netmask": <number>,
    "gateway": <number>,
  }
}
```

#### Identify

TBD

#### Reboot

TBD

### LIN

TODO

## Connection Alive Check

Request

```json
{
  "__ping__": true
}
```

Response

```json
{
  "__pong__": true
}
```

