// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Required Notice: Copyright (c) 2026 Aciseus
#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>

struct Entity {
    uint64_t cells[2];
    bool valid() const { return (cells[0] | cells[1]) != 0; }
    bool operator==(const Entity& other) const = default;
};
struct Vector { float x, y, z, unused; };
struct Pad { WORD buttons; BYTE leftTrigger, rightTrigger; SHORT sticks[4]; };
static_assert(sizeof(Entity) == 16 && sizeof(Vector) == 16 && sizeof(Pad) == 12);

// ---- Mod Loader ----
constexpr int kVehicleList = 1, kToast = 11;
#define FROM_LOADER extern "C" __declspec(dllimport)
FROM_LOADER void scriptRegister(HMODULE mod, void (*script)());
FROM_LOADER void scriptUnregister(HMODULE mod);
FROM_LOADER void scriptWait(DWORD milliseconds);
FROM_LOADER void unloadHandlerRegister(HMODULE mod, void (*beforeUnload)());
FROM_LOADER void keyboardHandlerRegister(void (*onKey)(DWORD, WORD, BYTE, BOOL, BOOL, BOOL, BOOL));
FROM_LOADER void keyboardHandlerUnregister(void (*onKey)(DWORD, WORD, BYTE, BOOL, BOOL, BOOL, BOOL));
FROM_LOADER BOOL getPadState(Pad* pad);
FROM_LOADER void drawText(const char* text, float x, float y, float size, uint32_t color, int align);
FROM_LOADER int hudNotice(int kind, const char* text, float seconds);
FROM_LOADER void logLine(const char* text);
FROM_LOADER uint32_t getGameVersion();
FROM_LOADER void* getGameBase();
FROM_LOADER BOOL memRead(const void* from, void* to, size_t size);
FROM_LOADER BOOL memWrite(void* to, const void* from, size_t size);
FROM_LOADER int worldGetAll(int kind, Entity* list, int room);
FROM_LOADER BOOL nativeExists(uint64_t question);
FROM_LOADER void nativeInit(uint64_t question);
FROM_LOADER void nativePush64(uint64_t cell);
FROM_LOADER uint64_t* nativeCall();
#undef FROM_LOADER

// ---- Questions To The Game ----
class Question {
    uint64_t* answer = nullptr;
    static void give(const Entity& e) { nativePush64(e.cells[0]), nativePush64(e.cells[1]); }
    static void give(uint32_t number) { nativePush64(number); }
    static void give(int number) { give(uint32_t(number)); }
    static void give(bool yes) { give(uint32_t(yes)); }
    static void give(float number) { uint32_t bits; memcpy(&bits, &number, sizeof bits), give(bits); }
    template <typename T> T as() const { T out{}; if (answer) memcpy(&out, answer, sizeof out); return out; }

public:
    template <typename... Given> explicit Question(uint64_t id, const Given&... given) { nativeInit(id), (give(given), ...), answer = nativeCall(); }
    int number() const { return as<int>(); }
    bool yes() const { return number() != 0; }
    uint64_t name() const { return as<uint64_t>(); }
    Entity entity() const { return as<Entity>(); }
    Vector vector() const { return as<Vector>(); }
};

constexpr uint64_t kLastCarriage = 0x5E32AF5A98E5F836, kCarriageCount = 0x3CED96829F482E23, kCarriageBehind = 0xB3246CD32F04F6C5, kVelocity = 0x95BE623A0D24F67E,
                   kModel = 0x6DEF2C9A2589560C, kTrainSpeed = 0x0833504420459440, kStationStops = 0x55E0FF6EBE7D3FC8, kLeaveStation = 0x88B978908781BCB8,
                   kHorn = 0x9CA33D4D301EDD13, kInSeat = 0x8F49AC9944BF22DD, kIntoSeat = 0x61E3F9C208A4F29D, kSeatFree = 0x355B131B1FAD3E4E,
                   kPassengerSeats = 0xEA19D1F9563AA0E3, kVehicleOf = 0xE5D157829F6B52FE, kGetOut = 0xC090DDB8AFB2AB20;
constexpr uint64_t kNeeded[] = {kLastCarriage, kCarriageCount, kCarriageBehind, kVelocity, kModel, kTrainSpeed, kStationStops, kLeaveStation, kHorn, kInSeat, kIntoSeat,
                                kSeatFree, kPassengerSeats, kVehicleOf, kGetOut};

inline Entity thePlayer() { return Question(0x6471F11FF69D8A77).entity(); }
inline bool exists(const Entity& e) { return e.valid() && Question(0xD1F0E9882BD42914, e).yes(); }
inline bool isDead(const Entity& e) { return Question(0x18AFB44582A4E077, e).yes(); }
inline Vector placeOf(const Entity& e) { return Question(0x6C660BB25792A0F9, e, true).vector(); }
inline float forwardSpeed(const Entity& e) { return Question(kVelocity, e, true).vector().y; }
inline uint64_t modelOf(const Entity& e) { return Question(kModel, e).name(); }

inline Entity lastCarriage(const Entity& car) { return Question(kLastCarriage, car).entity(); }
inline int carriageCount(const Entity& car) { return Question(kCarriageCount, car).number(); }
inline Entity carriageBehind(const Entity& front, int howMany) { return Question(kCarriageBehind, front, howMany).entity(); }
inline void setTrainSpeed(const Entity& front, float speed) { Question(kTrainSpeed, front, speed); }
inline void setStationStops(const Entity& front, bool stops) { Question(kStationStops, front, stops); }
inline void leaveStation(const Entity& front) { Question(kLeaveStation, front); }
inline void blowHorn(const Entity& front) { Question(kHorn, front, 0x6F0783F5u, false, false); }

inline Entity inSeat(const Entity& car, int seat) { return Question(kInSeat, car, seat).entity(); }
inline bool isSeatFree(const Entity& car, int seat) { return Question(kSeatFree, car, seat).yes(); }
inline int passengerSeats(const Entity& car) { return Question(kPassengerSeats, car).number(); }
inline Entity vehicleOf(const Entity& who) { return Question(kVehicleOf, who, false).entity(); }
inline void putInSeat(const Entity& who, const Entity& car, int seat) { Question(kIntoSeat, who, car, seat); }
inline void getOut(const Entity& who) { Question(kGetOut, who, 0, 0); }