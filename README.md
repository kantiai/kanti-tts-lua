# Kanti TTS for Lua

**A small English voice that speaks offline, 254 KB.** Text to speech (TTS) for Lua 5.1 to 5.5 and LuaJIT, with the engine and the voice compiled in. No API key, no server and no model to download.

[![Type a sentence and hear it made in your browser](https://raw.githubusercontent.com/kantiai/kanti-tts/main/assets/card.png)](https://kantiai.com/?utm_source=luarocks&utm_medium=listing)

[Hear it at kantiai.com](https://kantiai.com/?utm_source=luarocks&utm_medium=listing) · [All toolkits](https://github.com/kantiai/kanti-sdk) · [A voice of your own](https://kantiai.com/for-products/)

## Install

```sh
luarocks install https://raw.githubusercontent.com/kantiai/kanti-tts-lua/v1.0.1/kanti-tts-1.0.1-1.rockspec
```

## Speak

```lua
local kanti = require("kanti_tts")
kanti.wav_to_file("Your coffee is ready.", "kanti.wav")
```

## API

- `kanti.sample_rate` is `24000`; `kanti.default_seed` is `0x5EED1234`.
- `kanti.say(text [, seed])` returns little-endian 16-bit PCM bytes and sample count.
- `kanti.stream(text, on_samples [, seed])` calls `on_samples(chunk_bytes, count)` with up to 192 samples per chunk; return `false` to abort early.
- `kanti.wav(text [, seed])` returns a complete 24 kHz mono WAV byte string.
- `kanti.wav_to_file(text, path [, seed])` writes a WAV file atomically.
- Empty or whitespace-only text raises an error.

## Test

`lua test/test_kanti.lua test/sentences.txt test/expected.txt` speaks 50 sentences and compares every sample.

## Licence

Apache-2.0. Keep `LICENSE`, `NOTICE`, and `CMUDICT-LICENSE` with every distribution.
