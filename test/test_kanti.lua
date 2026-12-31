local kanti = require("kanti_tts")

local function fnv1a_bytes(s, init)
    local sum = init or 2166136261
    for i = 1, #s do
        local b = string.byte(s, i)
        sum = ((sum ~ b) * 16777619) & 0xFFFFFFFF
    end
    return sum
end

assert(kanti.sample_rate == 24000, "sample_rate must be 24000")
assert(kanti.default_seed == 0x5EED1234, "default_seed mismatch")

-- Empty text error check
local ok, err = pcall(kanti.say, "")
assert(not ok and tostring(err):find("empty"), "expected empty text error, got: " .. tostring(err))
local ok2, err2 = pcall(kanti.say, "   \t\n")
assert(not ok2 and tostring(err2):find("empty"), "expected empty text error for whitespace")

-- Early abort check
local abort_calls = 0
local ok3, err3 = pcall(kanti.stream, "Hello, welcome to Kanti.", function()
    abort_calls = abort_calls + 1
    return false
end)
assert(not ok3 and abort_calls == 1, "expected stream abort after 1 chunk")

local sent_path = arg[1] or "../test/sentences.txt"
local exp_path = arg[2] or "../test/expected.txt"

local fs = assert(io.open(sent_path, "r"))
local fe = assert(io.open(exp_path, "r"))

local count = 0
for raw_line in fs:lines() do
    local line = raw_line:gsub("\r$", "")
    local eline = assert(fe:read("*l"), "short expected.txt")
    local idx, exp_n, exp_h = eline:match("(%d+)%s+(%d+)%s+(%d+)")
    idx, exp_n, exp_h = tonumber(idx), tonumber(exp_n), tonumber(exp_h)
    count = count + 1

    -- 1) say
    local pcm, n = kanti.say(line)
    assert(n == exp_n and #pcm == exp_n * 2,
        string.format("say count mismatch line %d: got %d expected %d", idx, n, exp_n))
    local h = fnv1a_bytes(pcm)
    assert(h == exp_h, string.format("say hash mismatch line %d: got %u expected %u", idx, h, exp_h))

    -- 2) stream
    local sh = 2166136261
    local sn = kanti.stream(line, function(chunk)
        sh = fnv1a_bytes(chunk, sh)
    end)
    assert(sn == exp_n and sh == exp_h,
        string.format("stream mismatch line %d: got (%d,%u) expected (%d,%u)", idx, sn, sh, exp_n, exp_h))

    -- 3) wav
    local wav = kanti.wav(line)
    assert(#wav == 44 + exp_n * 2 and wav:sub(1, 4) == "RIFF", "wav header/len mismatch line " .. idx)
    local wh = fnv1a_bytes(wav:sub(45))
    assert(wh == exp_h, string.format("wav hash mismatch line %d: got %u expected %u", idx, wh, exp_h))
end

fs:close()
fe:close()
assert(count == 50, "expected 50 sentences, got " .. count)
print(string.format("kanti-lua: %d of %d sentences match sample for sample", count, count))
