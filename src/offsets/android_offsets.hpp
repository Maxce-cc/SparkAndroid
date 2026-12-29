#pragma once
#include <cstdint>

namespace android_dump {

inline constexpr std::uintptr_t FireServer = 0x49702A8;
inline constexpr std::uintptr_t FireClient = 0x4970698;
inline constexpr std::uintptr_t FireAllClients = 0x4970B30;
inline constexpr std::uintptr_t FireProximityPrompt = 0x48D65B8;
inline constexpr std::uintptr_t InvokeServer = 0x544EE14;
inline constexpr std::uintptr_t InvokeClient = 0x544F93C;
inline constexpr std::uintptr_t GetGlobalState = 0x4164B98;
inline constexpr std::uintptr_t getLuauSecurityFlags = 0x4164C44;
inline constexpr std::uintptr_t InstanceNew = 0x23C9730;
inline constexpr std::uintptr_t PushInstance = 0x227FB50;
inline constexpr std::uintptr_t ScriptContextResume = 0x23595B8;
inline constexpr std::uintptr_t FireTouchInterest = 0x5A3BF04;
inline constexpr std::uintptr_t TaskSchedulerPtr = 0x71377F0;
inline constexpr std::uintptr_t TaskSchedulerJobStart = 0x20715BC;
inline constexpr std::uintptr_t TaskSchedulerJobStop = 0x2071868;
inline constexpr std::uintptr_t RequireBypass = 0x120;
inline constexpr std::uintptr_t IdentityPTR = 0x6B2F2C8;
inline constexpr std::uintptr_t GetTlsPointer = 0x2207C30;
inline constexpr std::uintptr_t LuauLoad = 0x2356308;
inline constexpr std::uintptr_t Lua_NewThread = 0x2353B34;
inline constexpr std::uintptr_t PrintIdentity = 0x419ED18;
inline constexpr std::uintptr_t print = 0x1FBD1E0;
inline constexpr std::uintptr_t luau_execute = 0x31C7324;
inline constexpr std::uintptr_t luau_clonefunction = 0x23BE000;
inline constexpr std::uintptr_t luau_setfield = 0x22761F8;
inline constexpr std::uintptr_t luaD_rawrunprotected = 0x2275210;
inline constexpr std::uintptr_t luaD_pcall = 0x23575BC;
inline constexpr std::uintptr_t luaH_clone = 0x235CD34;
inline constexpr std::uintptr_t luaH_getstr = 0x227F734;
inline constexpr std::uintptr_t LuaSettop = 0x2276D68;
inline constexpr std::uintptr_t LuaType = 0x2276CFC;
inline constexpr std::uintptr_t LuaCreatetable = 0x2276E10;
inline constexpr std::uintptr_t LuaPushstring = 0x2277FB4;
inline constexpr std::uintptr_t LuaPushlstring = 0x2276B88;
inline constexpr std::uintptr_t LuaTolstring = 0x235C754;
inline constexpr std::uintptr_t LuaPushnumber = 0x22781EC;
inline constexpr std::uintptr_t LuaPushboolean = 0x235DBDC;
inline constexpr std::uintptr_t LuaPushnil = 0x2278700;
inline constexpr std::uintptr_t LuaPushvalue = 0x31B865C;
inline constexpr std::uintptr_t LuaGetfield = 0x2360E60;
inline constexpr std::uintptr_t LuaGetmetatable = 0x23B9C10;
inline constexpr std::uintptr_t LuaPcall = 0x23BEF10;
inline constexpr std::uintptr_t LuaLSandboxthread = 0x2351420;
inline constexpr std::uintptr_t LuaGetreadonly = 0x23B9B5C;
inline constexpr std::uintptr_t LuaSetsafeenv = 0x23551F0;
inline constexpr std::uintptr_t IdentityGetCapabilities = 0x20D20DC;
inline constexpr std::uintptr_t IdentityCapabilitiesTableRva = 0x822B48;
inline constexpr std::uintptr_t IdentityTlsCapabilitiesOffset = 0x28;

// Struct & Type Constants
inline constexpr std::uintptr_t TValueTt = 0xC;
inline constexpr std::uintptr_t TValueSize = 0x10;
inline constexpr std::uintptr_t LuaStateTop = 0x38;
inline constexpr std::uintptr_t LuaStateBase = 0x20;
inline constexpr std::uintptr_t LuaStateGlobal = 0x18;
inline constexpr std::uintptr_t ProtoSize = 0xF0;
inline constexpr std::uintptr_t ProtoCode = 0x68;
inline constexpr std::uintptr_t ProtoK = 0x60;
inline constexpr std::uintptr_t ProtoP = 0x90;

} // namespace android_dump
