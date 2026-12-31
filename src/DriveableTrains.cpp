// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Required Notice: Copyright (c) 2026 Aciseus
#define NOMINMAX
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include "game.h"

// ---- Settings ----
static struct {
    int take = 'T', faster = 'W', slower = 'S', stop = VK_SPACE, horn = 'H';
    float maxSpeed = 120 / 3.6f, maxReverse = 30 / 3.6f, acceleration = 2.5f, braking = 4;
    bool controller = true, gameControls = false, showSpeed = true;
} set;

static int keyNamed(const wchar_t* name, int otherwise) {
    static const struct { const wchar_t* name; int key; } names[] = {
        {L"none", 0}, {L"space", VK_SPACE}, {L"shift", VK_SHIFT}, {L"ctrl", VK_CONTROL}, {L"alt", VK_MENU}, {L"tab", VK_TAB}, {L"enter", VK_RETURN},
        {L"up", VK_UP}, {L"down", VK_DOWN}, {L"left", VK_LEFT}, {L"right", VK_RIGHT}, {L"home", VK_HOME}, {L"end", VK_END},
        {L"insert", VK_INSERT}, {L"delete", VK_DELETE}, {L"pageup", VK_PRIOR}, {L"pagedown", VK_NEXT}};
    for (const auto& n : names) if (!_wcsicmp(name, n.name)) return n.key;
    const wchar_t c = towupper(name[0]);
    if (c && !name[1] && ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9'))) return c;
    if (c == L'F' && _wtoi(name + 1) >= 1 && _wtoi(name + 1) <= 24) return VK_F1 + _wtoi(name + 1) - 1;
    if (!_wcsnicmp(name, L"num", 3) && name[3] >= L'0' && name[3] <= L'9' && !name[4]) return VK_NUMPAD0 + name[3] - L'0';
    return otherwise;
}

static std::string keyName(int key) {
    if (key >= VK_F1 && key <= VK_F24) return "F" + std::to_string(key - VK_F1 + 1);
    if (key >= VK_NUMPAD0 && key <= VK_NUMPAD9) return "Num " + std::to_string(key - VK_NUMPAD0);
    if (key == VK_SPACE) return "Space";
    if ((key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9')) return std::string(1, char(key));
    return "the key you chose";
}

static void readSettings(HMODULE module) {
    wchar_t ini[MAX_PATH];
    const DWORD n = GetModuleFileNameW(module, ini, MAX_PATH);
    if (n <= 4 || n >= MAX_PATH) return;
    wcscpy_s(ini + n - 4, 5, L".ini");
    const auto text = [&](const wchar_t* section, const wchar_t* name) {
        wchar_t out[64];
        GetPrivateProfileStringW(section, name, L"", out, 64, ini);
        std::wstring s = out;
        if (const size_t comment = s.find(L';'); comment != s.npos) s.resize(comment);
        while (!s.empty() && iswspace(s.back())) s.pop_back();
        return s;
    };
    const auto key = [&](const wchar_t* name, int& to) { if (const std::wstring s = text(L"Keys", name); !s.empty()) to = keyNamed(s.c_str(), to); };
    const auto number = [&](const wchar_t* name, float& to, float low, float high, float scale) {
        if (const std::wstring s = text(L"Driving", name); !s.empty())
            if (const float f = float(_wtof(s.c_str())); f > 0) to = std::clamp(f, low, high) * scale;
    };
    const auto yes = [&](const wchar_t* name, bool& to) { if (const std::wstring s = text(L"Driving", name); !s.empty()) to = _wtoi(s.c_str()) != 0; };
    key(L"TakeOver", set.take), key(L"Faster", set.faster), key(L"Slower", set.slower), key(L"EmergencyBrake", set.stop), key(L"Horn", set.horn);
    number(L"MaxSpeed", set.maxSpeed, 10, 300, 1 / 3.6f), number(L"MaxReverseSpeed", set.maxReverse, 5, 300, 1 / 3.6f);
    number(L"Acceleration", set.acceleration, 0.2f, 20, 1), number(L"Braking", set.braking, 0.2f, 40, 1);
    yes(L"Controller", set.controller), yes(L"GameControls", set.gameControls), yes(L"ShowSpeed", set.showSpeed);
}

// ---- Keys, Controller And Text ----
static bool down[256], pressed[256], polled[256];
static Pad pad, padBefore;

static void onKey(DWORD key, WORD, BYTE, BOOL, BOOL, BOOL, BOOL up) {
    if (key >= 256) return;
    if (!up && !down[key]) pressed[key] = true;
    down[key] = !up;
}

static void readInput() {
    DWORD process = 0;
    const HWND front = GetForegroundWindow();
    if (front) GetWindowThreadProcessId(front, &process);
    const bool ours = process == GetCurrentProcessId();
    if (!ours) memset(down, 0, sizeof down), memset(pressed, 0, sizeof pressed);
    for (const int key : {set.take, set.faster, set.slower, set.stop, set.horn}) polled[key] = key && ours && GetAsyncKeyState(key) < 0;
    padBefore = pad;
    if (!ours || !set.controller || !getPadState(&pad)) pad = {};
}

static bool held(int key) { return key && (down[key] || polled[key]); }
static bool padHeld(WORD buttons) { return (pad.buttons & buttons) == buttons; }
static const WORD kLB = 0x0100, kRB = 0x0200, kLeftStick = 0x0040, kPadDown = 0x0002;

static bool takePressed() {
    static bool before;
    const bool key = set.take && (pressed[set.take] || held(set.take)) && !before;
    before = held(set.take);
    const bool combo = padHeld(kLB | kPadDown) && (padBefore.buttons & (kLB | kPadDown)) != (kLB | kPadDown);
    memset(pressed, 0, sizeof pressed);
    return key || combo;
}

template <typename... A>
static void log(const char* format, A... args) {
    char text[256];
    std::snprintf(text, sizeof text, format, args...);
    logLine((std::string("Driveable Trains: ") + text).c_str());
}

static void line(const char* text, float y, float size) {
    drawText(text, 0.5f + 0.0008f, y + 0.0015f, size, 0x000000C0, 1);
    drawText(text, 0.5f, y, size, 0xFFFFFFFF, 1);
}

static std::string shown;
static ULONGLONG shownUntil;

static void say(const std::string& text, float seconds) {
    shown.clear();
    if (hudNotice(kToast, text.c_str(), seconds)) return;
    shown = text, shownUntil = GetTickCount64() + ULONGLONG(seconds * 1000);
}

// ---- The Game's Trains ----
static int carriages(const Entity& car) { return std::clamp(carriageCount(car), 0, 64); }
static int passengers(const Entity& car) { return std::clamp(passengerSeats(car), 0, 64); }
static float distance(const Vector& a, const Vector& b) { return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z)); }

struct Code { uintptr_t at; unsigned char start[16]; };
static const uint32_t kBuild = 1794606036;
static const Code kEntityOf = {0xD35050, {0x56, 0x48, 0x83, 0xEC, 0x20, 0xE8, 0x76, 0x22, 0x70, 0xFF, 0x48, 0x85, 0xC0, 0x74, 0x1E, 0x48}};
static const Code kTrainOf = {0x830A60, {0x48, 0x83, 0xEC, 0x28, 0xE8, 0xB7, 0x98, 0x5F, 0x04, 0x48, 0x85, 0xC0, 0x74, 0x0C, 0x8B, 0x48}};
static const Code kHandleOf = {0x2A6520, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x38, 0xC5, 0xF8, 0x57, 0xC0, 0x48, 0x89, 0xD6}};
static const Code kVehicleAt = {0x830AC0, {0x81, 0xF9, 0xFF, 0xFF, 0x01, 0x00, 0x74, 0x38, 0x48, 0x8B, 0x15, 0xF9, 0xDD, 0x38, 0x0A, 0x89}};
static const uintptr_t kVehicles = 0xABBE8C8;

static char* knownGame() {
    static char* const game = []() -> char* {
        if (getGameVersion() != kBuild) return nullptr;
        char* const base = static_cast<char*>(getGameBase());
        for (const Code& c : {kEntityOf, kTrainOf, kHandleOf, kVehicleAt}) {
            unsigned char now[sizeof c.start];
            if (!memRead(base + c.at, now, sizeof now) || memcmp(now, c.start, sizeof now)) return nullptr;
        }
        return base;
    }();
    return game;
}

static Entity all[2048];

struct Vehicles { char* first; uint32_t size, places, used, unknown[5]; const uint32_t* states; uint32_t inUse; };
static_assert(sizeof(Vehicles) == 0x38);

static int listTrains() {
    static uint32_t states[4096];
    char* const game = knownGame();
    Vehicles *at = nullptr, list;
    if (!game || !memRead(game + kVehicles, &at, sizeof at) || !at || !memRead(at, &list, sizeof list)) return -1;
    if (!list.first || list.size < 0x100 || !list.places || list.places > 4096 || !list.inUse || !memRead(list.states, states, list.places * sizeof *states)) return -1;
    int n = 0;
    for (uint32_t i = 0; i < list.places && n < 2048; ++i) {
        char* const vehicle = list.first + size_t(list.size) * i;
        unsigned char type;
        if ((states[i] & list.inUse) != list.inUse || !memRead(vehicle + 0xFA, &type, 1) || type < 12 || type > 14) continue;
        alignas(16) Entity handle{};
        reinterpret_cast<void (*)(char*, Entity*, int)>(game + kHandleOf.at)(vehicle, &handle, 2);
        if (handle.valid()) all[n++] = handle;
    }
    return n;
}

static bool canList = true;
static int listAll() {
    int n = worldGetAll(kVehicleList, all, 2048);
    if (n < 0) n = listTrains();
    canList = n >= 0;
    return std::clamp(n, 0, 2048);
}

static Entity frontOf(Entity car) {
    static Entity last, front;
    const Entity end = lastCarriage(car);
    if (!exists(end)) return {};
    const int behind = carriages(car) - 1;
    if (end == last && exists(front) && carriageBehind(front, behind) == end) return front;
    for (int i = 0, n = listAll(); i < n; ++i)
        if (lastCarriage(all[i]) == end && carriageBehind(all[i], behind) == end) return last = end, front = all[i];
    return {};
}

static float nearest;
static Entity trainNear(Entity me) {
    nearest = 10000;
    if (const Entity in = vehicleOf(me); exists(in)) return frontOf(in);
    const int n = listAll();
    const Vector here = placeOf(me);
    Entity best;
    for (int i = 0; i < n; ++i)
        if (const float d = distance(here, placeOf(all[i])); d < nearest && lastCarriage(all[i]).valid()) best = all[i], nearest = d;
    return best.valid() && nearest < 20 ? frontOf(best) : Entity{};
}

static char* record(Entity front) {
    char* const game = knownGame();
    if (!game || !exists(front)) return nullptr;
    alignas(16) Entity handle = front;
    const char* entity = reinterpret_cast<const char* (*)(const Entity*)>(game + kEntityOf.at)(&handle);
    uint32_t number = 0;
    if (!entity || !memRead(entity + 0x9C, &number, sizeof number)) return nullptr;
    return reinterpret_cast<char* (*)(uint32_t)>(game + kTrainOf.at)(number);
}

// ---- Driving ----
static struct {
    bool on, seated, leaving;
    Entity front;
    float speed;
    float backMost;
    float limitWas;
    bool stopsWere;
    int turned;
    ULONGLONG leaveBy, whistleAt, checkAt, stuckSince;
    Vector checked;
} now;

static struct { Entity ped, front; ULONGLONG since; } moved;
static Entity seatKnown;
static Entity told;

static bool waitFor(bool (*done)(Entity, Entity), Entity a, Entity b, DWORD ms) {
    for (const ULONGLONG end = GetTickCount64() + ms; !done(a, b); scriptWait(0)) if (GetTickCount64() >= end || !exists(a)) return false;
    return true;
}

static bool makeRoom(Entity front, Entity driver) {
    const auto put = [&](Entity car, int number) {
        if (!isSeatFree(car, number)) return false;
        putInSeat(driver, car, number);
        if (!waitFor([](Entity f, Entity d) { return inSeat(f, -1) != d; }, front, driver, 1000)) return false;
        moved = {driver, front, 0};
        return true;
    };
    for (int s = 0, n = passengers(front); s < n; ++s) if (put(front, s)) return true;
    const uint64_t same = modelOf(front);
    for (int i = carriages(front); i >= 0; --i) {
        const Entity car = carriageBehind(front, i);
        if (!exists(car) || car == front) continue;
        if (modelOf(car) == same && put(car, -1)) return true;
        for (int s = 0, n = passengers(car); s < n; ++s) if (put(car, s)) return true;
    }
    return false;
}

static void giveDriverBack() {
    if (!moved.ped.valid() || now.on) return;
    const ULONGLONG t = GetTickCount64();
    if (!moved.since) moved.since = t;
    if (t - moved.since < 1000) return;
    const bool aboard = exists(moved.ped) && exists(moved.front) && !isDead(moved.ped) && frontOf(vehicleOf(moved.ped)) == moved.front;
    if (aboard && inSeat(moved.front, -1).valid() && t - moved.since < 20000) return;
    if (aboard && !inSeat(moved.front, -1).valid()) putInSeat(moved.ped, moved.front, -1);
    moved = {};
}

static void take(Entity me, Entity front) {
    if (moved.ped.valid() && moved.front != front) moved = {};
    moved.since = 0;
    const Entity driver = inSeat(front, -1);
    bool hasSeat = driver.valid() || passengers(front) > 0 || seatKnown == front;
    if (hasSeat) seatKnown = front;
    if (driver.valid() && driver != me && !makeRoom(front, driver)) hasSeat = false, log("the driver has nowhere else to sit");
    if (!exists(front) || !exists(me)) return;
    bool seated = hasSeat && inSeat(front, -1) == me;
    if (hasSeat && !seated && isSeatFree(front, -1)) {
        putInSeat(me, front, -1);
        seated = waitFor([](Entity f, Entity p) { return inSeat(f, -1) == p; }, front, me, 1500);
    }
    if (!exists(front)) return;
    now = {};
    now.on = true, now.seated = seated, now.front = front, now.stopsWere = true;
    now.speed = forwardSpeed(front);
    if (!(std::fabs(now.speed) < 100)) now.speed = 0;
    now.turned = now.speed < 0 ? -1 : 1;
    now.backMost = carriages(front) > 1 && modelOf(lastCarriage(front)) == modelOf(front) ? set.maxSpeed : set.maxReverse;
    now.checkAt = GetTickCount64() + 1000, now.checked = placeOf(front);
    if (char* const train = record(front)) {
        uint32_t flags;
        float limit;
        if (memRead(train + 0x10, &flags, sizeof flags)) now.stopsWere = flags >> 8 & 1;
        const float wanted = std::max(set.maxSpeed, set.maxReverse);
        if (memRead(train + 0x1C, &limit, sizeof limit) && limit > 0.5f && limit < wanted && memWrite(train + 0x1C, &wanted, sizeof wanted)) now.limitWas = limit;
    }
    setStationStops(front, false);
    leaveStation(front);
    log("driving a train with %d carriages, %s, at %.0f km/h%s", carriages(front), seated ? "in the driver's seat" : "standing (it has no free driver's seat)", now.speed * 3.6f,
        now.limitWas > 0 ? ", its speed limit is raised" : "");
    say(seated && set.gameControls ? "You drive the train with the game's own controls. " + keyName(set.take) + ": get out"
                                   : keyName(set.faster) + " / " + keyName(set.slower) + ": faster / slower, " + keyName(set.stop) + ": emergency brake, " + keyName(set.horn) + ": horn, " +
                                         keyName(set.take) + (seated ? ": get out" : ": stop driving"), 8);
}

static void release(const char* text) {
    if (!now.on) return;
    if (exists(now.front)) {
        setStationStops(now.front, now.stopsWere);
        if (now.limitWas > 0) if (char* const train = record(now.front)) memWrite(train + 0x1C, &now.limitWas, sizeof now.limitWas);
    }
    told = now.front;
    now = {};
    log("%s", text);
    say(text, 4);
}

static void changeSpeed(float dt) {
    const float gas = std::max(held(set.faster) ? 1.0f : 0.0f, pad.rightTrigger > 25 ? pad.rightTrigger / 255.0f : 0.0f);
    const float brake = std::max(held(set.slower) ? 1.0f : 0.0f, pad.leftTrigger > 25 ? pad.leftTrigger / 255.0f : 0.0f);
    float& v = now.speed;
    if (held(set.stop) || padHeld(kRB)) {
        const float less = 2 * set.braking * dt;
        v = std::fabs(v) <= less ? 0 : v - std::copysign(less, v), now.turned = 0;
        return;
    }
    if (gas == 0 && brake == 0) {
        if (v == 0) now.turned = 0;
        return;
    }
    const int way = gas >= brake ? 1 : -1;
    const float much = way > 0 ? gas : brake;
    if (v == 0 && now.turned == 0) now.turned = way;
    if (v * way < 0) {
        const float less = set.braking * much * dt;
        if (std::fabs(v) <= less) v = 0, now.turned = -way;
        else v += way * less;
    } else if (v != 0 || now.turned == way) {
        const float most = way > 0 ? set.maxSpeed : now.backMost;
        if (std::fabs(v) < most) v = way * std::min(std::fabs(v) + set.acceleration * much * dt, most);
    }
}

static void compareWithGame(ULONGLONG t) {
    if (t < now.checkAt) return;
    const Vector here = placeOf(now.front);
    const float real = distance(here, now.checked) / (0.5f + (t - now.checkAt) / 1000.0f);
    now.checked = here, now.checkAt = t + 500;
    if (set.gameControls && now.seated) { now.speed = forwardSpeed(now.front); return; }
    if (std::fabs(now.speed) > real + 5) now.speed = std::copysign(real + 5, now.speed);
    if (std::fabs(now.speed) < 2 || real > 0.3f) { now.stuckSince = 0; return; }
    if (!now.stuckSince) now.stuckSince = t;
    if (t - now.stuckSince < 3000) return;
    now.speed = 0, now.turned = 0, now.stuckSince = 0;
    say("The train is blocked or off the rails", 4);
    log("the train does not move");
}

static void drive(Entity me, float dt, bool take) {
    const ULONGLONG t = GetTickCount64();
    if (!exists(now.front)) return release("The train is gone");
    if (isDead(me)) return release("The AI drives the train again");
    if (now.seated && inSeat(now.front, -1) != me) return release("You got out. The AI drives the train again");
    if (!now.seated) {
        const Vector here = placeOf(me);
        float away = distance(here, placeOf(now.front));
        for (int i = carriages(now.front); i >= 0 && away > 40; --i)
            if (const Entity car = carriageBehind(now.front, i); exists(car)) away = std::min(away, distance(here, placeOf(car)));
        if (away > 40) return release("You left the train. The AI drives it again");
    }
    if (take && !now.leaving) {
        if (std::fabs(now.speed) > 3) say("Stop the train first", 3);
        else if (!now.seated) return release("The AI drives the train again");
        else now.leaving = true, now.leaveBy = t + 6000, now.speed = 0, getOut(me);
    }
    if (now.leaving && t > now.leaveBy) now.leaving = false, say("You cannot get out here. Drive on a little and try again", 4);
    if (!now.leaving && !(set.gameControls && now.seated)) changeSpeed(dt);
    compareWithGame(t);
    if (now.leaving || !(set.gameControls && now.seated)) setTrainSpeed(now.front, now.speed);
    if ((held(set.horn) || padHeld(kLeftStick)) && t >= now.whistleAt) {
        blowHorn(now.front);
        now.whistleAt = t + 250;
    }
    if (set.showSpeed) {
        char text[32];
        std::snprintf(text, sizeof text, "%.0f km/h%s", std::fabs(now.speed) * 3.6f, now.speed < -0.05f ? "  R" : "");
        line(text, 0.90f, 0.035f);
    }
}

static void look(Entity me, bool take_) {
    static ULONGLONG next;
    const ULONGLONG t = GetTickCount64();
    if (!take_ && t < next) return;
    next = t + 300;
    const Entity front = isDead(me) ? Entity{} : trainNear(me);
    if (!front.valid()) {
        told = {};
        if (!take_) return;
        log(!canList ? "no list of vehicles from this mod loader on this game build" : nearest < 10000 ? "the nearest train is %.0f m away" : "there is no train around", nearest);
        if (!canList) say("Driveable Trains cannot find trains with this mod loader on this game build", 5);
        else if (nearest < 20) say("This train cannot be driven", 3);
        else if (nearest < 60) say("Get closer to the train", 3);
        return;
    }
    if (take_) return take(me, front);
    if (told == front) return;
    told = front;
    say("Press " + keyName(set.take) + " to drive this train", 4);
}

static void run() {
    for (const uint64_t id : kNeeded)
        if (!nativeExists(id)) {
            log("this game build has no function %016llX. Doing nothing.", static_cast<unsigned long long>(id));
            for (;;) scriptWait(60000);
        }
    log("1.0.1 by Aciseus (built " __DATE__ " " __TIME__ ") is running. %s beside a train: drive it", keyName(set.take).c_str());
    LARGE_INTEGER rate, before, after;
    QueryPerformanceFrequency(&rate), QueryPerformanceCounter(&before);
    for (;; scriptWait(0)) {
        QueryPerformanceCounter(&after);
        const float dt = std::min(float(after.QuadPart - before.QuadPart) / float(rate.QuadPart), 0.1f);
        before = after;
        readInput();
        const bool take_ = takePressed();
        if (!shown.empty()) { if (GetTickCount64() < shownUntil) line(shown.c_str(), 0.80f, 0.03f); else shown.clear(); }
        const Entity me = thePlayer();
        if (!exists(me)) { release("The AI drives the train again"); continue; }
        giveDriverBack();
        if (now.on) drive(me, dt, take_);
        else look(me, take_);
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        readSettings(module);
        unloadHandlerRegister(module, [] { release("Driveable Trains was unloaded"); });
        keyboardHandlerRegister(onKey);
        scriptRegister(module, run);
    } else if (reason == DLL_PROCESS_DETACH) {
        keyboardHandlerUnregister(onKey);
        scriptUnregister(module);
    }
    return TRUE;
}
