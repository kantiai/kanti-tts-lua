local kanti = require("kanti_tts")

local text = arg[1] or "Your coffee is ready."
local out = arg[2] or "kanti.wav"
kanti.wav_to_file(text, out)
print(string.format("Wrote %s (kanti %s, %d Hz)", out, kanti.version(), kanti.sample_rate))
