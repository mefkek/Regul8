# Regul8 Common

```txt
        /|_╱|
       (•̀ㅅ•́ )
     ＿ノヽ ノ＼＿ 
    / `/⌒Ｙ⌒  Ｙ \
   ( (三ヽ人　 /   |
  |　ﾉ⌒＼￣￣ヽ    ノ
   ヽ＿＿＿＞､＿＿／
      ｜(王ﾉ〈 
      /ﾐ`ー―彡\ 
     |╰      ╯|   
     |   /\   |
     |  /  \  |                    
     | /    \ |                  
```

## Purpose

The common component contains portable code and definitions shared by the regulator firmware and
the desktop application. Its first responsibility is the binary application protocol: packet
encoding and decoding, CRC calculation and validation, and common protocol types.

It must not depend on STM32 hardware, FreeRTOS, standalone Asio, Dear ImGui, or ImPlot. Transport
drivers and user interfaces belong to their respective applications; common code operates on
caller-provided byte buffers and values.

## Design requirements

- Keep the implementation usable from both C and C++.
- Use exact-width integer types from `<stdint.h>` for integer fields in public interfaces and
  protocol data: `uint8_t`, `uint16_t`, `uint32_t`, `uint64_t` and their signed counterparts.
  Do not use implementation-dependent types such as `int`, `long`, or plain `char` for protocol
  fields.
- Make every serialized field's width and byte order explicit. Never serialize a C structure by
  copying its memory representation: padding, alignment, and host endianness are not part of the
  wire format.
- Keep public interfaces small, explicit, and independent of dynamic allocation where practical.
  Callers provide input and output buffers and their capacities.
- Report malformed input, insufficient capacity, unsupported commands, and CRC failures explicitly.
  Do not silently truncate data or return success-shaped fallback values.
- Keep protocol processing deterministic and suitable for use on a constrained MCU. It must not
  perform transport I/O, block, or depend on a particular operating system.

## C-compatible API

Public headers must compile as C and as C++. In C++ translation units, exported function
declarations use C linkage:

```c
#ifdef __cplusplus
extern "C" {
#endif

/* Public declarations use fixed-width integer types. */

#ifdef __cplusplus
}
#endif
```

The public ABI must not expose C++-only constructs, including classes, references, templates,
exceptions, `std::` types, or overloaded functions. Use opaque handles only if a stateful API is
needed. Keep ownership and buffer lifetime explicit; do not expose pointers into temporary or
internally reused storage.

## Packet processing

The common protocol layer should provide the shared definitions and operations needed to:

- Encode a logical packet into a caller-provided byte buffer.
- Decode a complete packet from bytes, validating its framing, declared payload length, command,
  and CRC before exposing its contents.
- Calculate and verify the protocol CRC using the same parameters on firmware and desktop.
- Represent command identifiers, sequence numbers, payload lengths, and protocol status consistently
  across both applications.

The firmware specification currently proposes a logical packet descriptor with an 8-bit sequence
number, an 8-bit command, a 16-bit payload size, a 16-bit CRC, and a payload pointer. This is a
logical description, not a wire-format structure: the pointer is never transmitted. The exact
serialized field order, byte order, framing, CRC polynomial/initialization/coverage, maximum payload
size, and command assignments must be agreed and documented before either side treats them as
stable.

Lengths and capacities passed through the API must have a defined fixed-width type. Check lengths
before reading, writing, or computing offsets; reject packets whose declared size exceeds the
available input or output buffer. The API must make clear whether a length is input capacity,
bytes consumed, or bytes produced.

## Suggested boundaries

- **Common:** protocol constants and types, byte-level encoder/decoder, CRC, and protocol-level
  validation.
- **Firmware:** serial/Ethernet drivers, scheduling, hardware CRC integration where appropriate, and
  regulator state management.
- **Desktop:** Asio transports, connection lifecycle, UI, and plotting.

Both applications should use the same common implementation where their build environments allow
it. If a target cannot compile a source file directly, preserve the documented behavior with
cross-implementation test vectors rather than creating a second, divergent protocol definition.