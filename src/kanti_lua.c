#include "kanti.h"

#include <lua.h>
#include <lauxlib.h>
#ifndef LUA_OK /* Lua 5.1 */
#define LUA_OK 0
#endif
#include <stdint.h>
#include <stdlib.h>

static uint32_t opt_seed(lua_State *L, int idx) {
    if (lua_isnoneornil(L, idx)) return 0;
    lua_Integer v = luaL_checkinteger(L, idx);
    return (uint32_t)v;
}

static int push_kanti_error(lua_State *L, int err) {
    return luaL_error(L, "kanti(%d): %s", err, kanti_strerror(err));
}

/* kanti.version() -> string */
static int l_version(lua_State *L) {
    lua_pushstring(L, kanti_version());
    return 1;
}

/* kanti.say(text [, seed]) -> pcm_bytes, sample_count */
static int l_say(lua_State *L) {
    const char *text = luaL_checkstring(L, 1);
    uint32_t seed = opt_seed(L, 2);

    int16_t *pcm = NULL;
    size_t len = 0;
    int err = kanti_say(text, seed, &pcm, &len);
    if (err != KANTI_OK) return push_kanti_error(L, err);

    lua_pushlstring(L, (const char *)pcm, len * sizeof(int16_t));
    kanti_free(pcm);
    lua_pushinteger(L, (lua_Integer)len);
    return 2;
}

/* kanti.wav(text [, seed]) -> wav_bytes */
static int l_wav(lua_State *L) {
    const char *text = luaL_checkstring(L, 1);
    uint32_t seed = opt_seed(L, 2);

    uint8_t *wav = NULL;
    size_t len = 0;
    int err = kanti_wav(text, seed, &wav, &len);
    if (err != KANTI_OK) return push_kanti_error(L, err);

    lua_pushlstring(L, (const char *)wav, len);
    kanti_free(wav);
    return 1;
}

/* kanti.wav_to_file(text, path [, seed]) -> true */
static int l_wav_to_file(lua_State *L) {
    const char *text = luaL_checkstring(L, 1);
    const char *path = luaL_checkstring(L, 2);
    uint32_t seed = opt_seed(L, 3);

    int err = kanti_wav_to_file(text, seed, path);
    if (err != KANTI_OK) return push_kanti_error(L, err);

    lua_pushboolean(L, 1);
    return 1;
}

typedef struct {
    lua_State *L;
    int cb_ref;
    int had_lua_err;
} lua_stream_ctx;

static int lua_stream_trampoline(const int16_t *pcm, size_t count, void *user) {
    lua_stream_ctx *ctx = (lua_stream_ctx *)user;
    lua_State *L = ctx->L;

    lua_rawgeti(L, LUA_REGISTRYINDEX, ctx->cb_ref);
    lua_pushlstring(L, (const char *)pcm, count * sizeof(int16_t));
    lua_pushinteger(L, (lua_Integer)count);

    if (lua_pcall(L, 2, 1, 0) != LUA_OK) {
        ctx->had_lua_err = 1;
        return 1; /* keep error message on stack */
    }
    int stop = (lua_isboolean(L, -1) && !lua_toboolean(L, -1));
    lua_pop(L, 1);
    return stop ? 1 : 0;
}

/* kanti.stream(text, on_samples [, seed]) -> sample_count */
static int l_stream(lua_State *L) {
    const char *text = luaL_checkstring(L, 1);
    luaL_checktype(L, 2, LUA_TFUNCTION);
    uint32_t seed = opt_seed(L, 3);

    lua_pushvalue(L, 2);
    int ref = luaL_ref(L, LUA_REGISTRYINDEX);

    lua_stream_ctx ctx;
    ctx.L = L;
    ctx.cb_ref = ref;
    ctx.had_lua_err = 0;

    int r = kanti_stream(text, seed, lua_stream_trampoline, &ctx);
    luaL_unref(L, LUA_REGISTRYINDEX, ref);

    if (ctx.had_lua_err) {
        return lua_error(L);
    }
    if (r < 0) return push_kanti_error(L, r);

    lua_pushinteger(L, (lua_Integer)r);
    return 1;
}

static const luaL_Reg kanti_funcs[] = {
    {"version",     l_version},
    {"say",         l_say},
    {"wav",         l_wav},
    {"wav_to_file", l_wav_to_file},
    {"stream",      l_stream},
    {NULL, NULL}
};

#if defined(_WIN32)
__declspec(dllexport)
#else
__attribute__((visibility("default")))
#endif
int luaopen_kanti_tts(lua_State *L) {
#if LUA_VERSION_NUM >= 502
    luaL_newlib(L, kanti_funcs);
#else
    luaL_register(L, "kanti_tts", kanti_funcs);
#endif
    lua_pushinteger(L, KANTI_SAMPLE_RATE);
    lua_setfield(L, -2, "sample_rate");
    lua_pushinteger(L, (lua_Integer)KANTI_DEFAULT_SEED);
    lua_setfield(L, -2, "default_seed");
    return 1;
}
