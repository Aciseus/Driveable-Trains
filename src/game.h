// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Required Notice: Copyright (c) 2026 Aciseus
#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>

// ---- The Mod Loader ----
#define FROM_LOADER extern "C" __declspec(dllimport)
FROM_LOADER void scriptRegister(HMODULE mod, void (*script)());
FROM_LOADER void scriptUnregister(HMODULE mod);
FROM_LOADER void scriptWait(DWORD milliseconds);
FROM_LOADER void unloadHandlerRegister(HMODULE mod, void (*beforeUnload)());
FROM_LOADER void logLine(const char* text);
FROM_LOADER uint32_t getGameVersion();
FROM_LOADER void* getGameBase();
FROM_LOADER BOOL memRead(const void* from, void* to, size_t size);
FROM_LOADER BOOL memWrite(void* to, const void* from, size_t size);
FROM_LOADER int hookInstall(HMODULE mod, void* function, void* instead, void** before, const void* start, int startSize);
FROM_LOADER void nativeInit(uint64_t question);
FROM_LOADER void nativePush64(uint64_t cell);
FROM_LOADER uint64_t* nativeCall();
#undef FROM_LOADER

// ---- Questions To The Game ----
typedef uint32_t Hash;

struct Entity { uint64_t cells[2]; };
static_assert(sizeof(Entity) == 16);

class Question {
    uint64_t* answer = nullptr;
    static void give(const Entity& e) { nativePush64(e.cells[0]), nativePush64(e.cells[1]); }
    static void give(uint32_t number) { nativePush64(number); }
    static void give(float number) { uint32_t bits; memcpy(&bits, &number, sizeof bits), nativePush64(bits); }

public:
    template <typename... Given> explicit Question(uint64_t id, const Given&... given) { nativeInit(id), (give(given), ...), answer = nativeCall(); }
    uint32_t number() const { return answer ? uint32_t(answer[0]) : 0; }
    float real() const { const uint32_t bits = number(); float f; return memcpy(&f, &bits, sizeof f), f; }
    Entity entity() const { return answer ? Entity{answer[0], answer[1]} : Entity{}; }
};

inline Entity thePlayer() { return Question(0x6471F11FF69D8A77).entity(); }
inline bool exists(const Entity& e) { return Question(0xD1F0E9882BD42914, e).number() != 0; }
inline float profileValue(Hash who) { return Question(0xDBC5FD94E329B1B7, who).real(); }
inline int profileStage(Hash who) { return int(Question(0x8E7E5529D775CC9F, who).number()); }
inline void setProfileValue(Hash who, float to) { Question(0x4FA3A918D3A62600, who, to); }
inline void setProfileStage(Hash who, uint32_t to) { Question(0xB99BA0E3611EFFBB, who, to); }
inline void stopWitnessReports(const Entity& about, bool stop) { Question(0x69669A8B7D0EE1ED, about, uint32_t(stop)); }