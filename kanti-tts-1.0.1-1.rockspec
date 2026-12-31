rockspec_format = "3.0"
package = "kanti-tts"
version = "1.0.1-1"
source = {
   url = "git+https://github.com/kantiai/kanti-tts-lua.git",
   tag = "v1.0.1",
}
description = {
   summary = "A small English voice that speaks offline: text to speech in 254 KB",
   detailed = "Offline English text to speech (TTS) for Lua, with the engine and the voice compiled in. No API key, no server and no model to download.",
   homepage = "https://kantiai.com/?utm_source=luarocks&utm_medium=listing",
   issues_url = "https://github.com/kantiai/kanti-tts-lua/issues",
   maintainer = "Kanti AI <desk@kantiai.com>",
   license = "Apache-2.0",
   labels = { "tts", "speech", "audio", "voice", "accessibility" },
}
dependencies = {
   "lua >= 5.1, <= 5.5",
}
build = {
   type = "builtin",
   modules = {
      kanti_tts = {
         sources = { "src/kanti_lua.c", "src/engine.c", "engine/kanti_lib.c", "engine/g2p.c" },
         incdirs = { "engine" },
         libraries = { "m", "pthread" },
      },
   },
   copy_directories = {},
}
