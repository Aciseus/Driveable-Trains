// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Required Notice: Copyright (c) 2026 Aciseus#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <utility>
#include <vector>
#include "game.h"

static const uint32_t kBuild = 1794606036;
static const uintptr_t kCharacters = 0xA94B7A8;

struct Target { uintptr_t at; int moved, size; std::array<unsigned char, 24> start; };

static const Target kJudge = {0x28493D0, 6, 19, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81, 0xEC, 0x98, 0x01, 0x00, 0x00}};
static const Target kCount = {0x2848910, 6, 19, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81, 0xEC, 0x58, 0x01, 0x00, 0x00}};
static std::atomic<unsigned> blocked;
static void judge(void*, const uint32_t*, const void*) { ++blocked; }
static void count(void*, uint32_t, float) { ++blocked; }

static const Target kSetValue = {0x450FB70, 10, 14, {0x48, 0x83, 0xEC, 0x38, 0xC5, 0xF8, 0x29, 0x74, 0x24, 0x20, 0xC5, 0xF8, 0x28, 0xF1}};
static const Target kSetStage = {0x450FBE0, 5, 7, {0x56, 0x48, 0x83, 0xEC, 0x20, 0x89, 0xD6}};

static const Target kMessageText = {0x1BCEF20, 6, 17, {0x56, 0x57, 0x48, 0x83, 0xEC, 0x48, 0x31, 0xC0, 0x48, 0x85, 0xC9, 0x0F, 0x84, 0xB5, 0x00, 0x00, 0x00}};
static const Target kQueueMessage = {0x1CA1CD0, 8, 20, {0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x38, 0x4C, 0x89, 0xC6, 0x45, 0x8B, 0x40, 0x34, 0x89, 0xD3, 0x48, 0x89, 0xCF}};
static const Target kMakeGraphic = {0x14C4EC0, 5, 21, {0x41, 0x57, 0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x60, 0x4C, 0x8B, 0xB9, 0x08, 0x01, 0x00, 0x00, 0x4C, 0x89, 0xCF}};
static const uintptr_t kTextTable = 0x6501920;
static const uintptr_t kScripts = 0x9DD7BC8;

static const uint32_t kProfileLabels[] = {
    0x0236ab1d, 0x034c7489, 0x04c7a60a, 0x05ebceae, 0x0ae3e954, 0x0afdc8d6, 0x0b257e21, 0x0ed11475, 0x130e4380,
    0x13c8a703, 0x1524db0d, 0x15c91306, 0x18f1b257, 0x1ab9d9bf, 0x20f9f07f, 0x2536196c, 0x259fa52e, 0x28958f75,
    0x2b21d0b0, 0x2ba88075, 0x32198f68, 0x3493a44f, 0x387f7de4, 0x39722dcc, 0x3b54fe09, 0x3de37d27, 0x3eb8eb28,
    0x3f1b2707, 0x3f260b31, 0x416fbbe5, 0x44f2a550, 0x459b69bb, 0x487dc64a, 0x48b28e86, 0x4c548771, 0x4dc0cd68,
    0x4e4770d4, 0x4e6c00af, 0x4ec6fab7, 0x510cd70d, 0x527e66a5, 0x52b87568, 0x53504a70, 0x53507f16, 0x55331bb7,
    0x59cdfe2b, 0x5dbe2526, 0x5e4a7449, 0x5e9035f2, 0x5f2ac14f, 0x607ed588, 0x616afef3, 0x63771e96, 0x642c2768,
    0x66b3f0fb, 0x682a342d, 0x69e37f77, 0x6ae92c7c, 0x6c07da76, 0x6d448fa3, 0x6fd440c6, 0x71c31a94, 0x7528db0d,
    0x7555135b, 0x7855de88, 0x7a6d3ce8, 0x7c5c7dda, 0x7c889544, 0x7cb6c196, 0x7f95e99f, 0x80da2eba, 0x80e43468,
    0x82ab5f69, 0x83e8a573, 0x873b1c4c, 0x8c8d24f7, 0x8d648f44, 0x8f00c09a, 0x90a36d4f, 0x91e458ed, 0x954ac006,
    0x98f4c231, 0x990a6d31, 0x9a936633, 0x9ad95cc8, 0x9b0c6d1c, 0x9cc27427, 0x9fc16787, 0xa73c025b, 0xa9531045,
    0xac26ea9e, 0xae1c3b8a, 0xaeb09881, 0xb0cc9a4f, 0xb1aab156, 0xb2d4cac8, 0xb5c4a9cf, 0xb97f0c8d, 0xb9ba4664,
    0xc1f20546, 0xc83fb5aa, 0xc939a960, 0xc968fae3, 0xcc0366c6, 0xd47bdc2a, 0xd65832fd, 0xd86f3cc9, 0xd9417f72,
    0xdbbcbd8e, 0xdd1c7248, 0xe28f8e6d, 0xe4796c8c, 0xe4b2450c, 0xe4bd127a, 0xe592688f, 0xe5a76bc9, 0xe5bae8fc,
    0xe727c9f5, 0xec0315ad, 0xf54e6b8e, 0xf89186c3, 0xfc93ce19, 0xfceda9fb, 0xfd65835c,
};

struct Character { const char* name; Hash hash; unsigned undone, refused; };
static Character characters[] = {{"Jason", 629037996}, {"Lucia", 803581780}};

static HMODULE self;
static bool noWitnesses = true;
static bool hideUi = true;
static bool witnessesOff;

template <typename... A>
static void log(const char* format, A... args) {
    char text[256];
    std::snprintf(text, sizeof text, format, args...);
    logLine(text);
}

static bool charactersLoaded() {
    uint64_t table = 0;
    return memRead(static_cast<const char*>(getGameBase()) + kCharacters, &table, sizeof table) && table;
}

static struct Jump { LONG64* at; LONG64 was, is; } jumps[8];
static int jumpCount;
static SRWLOCK jumpLock = SRWLOCK_INIT;
static std::atomic<bool> leaving;
static std::atomic<int> inside;
struct Inside { Inside() { ++inside; } ~Inside() { --inside; } };

static char* pageNear(char* at) {
    const intptr_t step = 0x10000, reach = 0x7FF00000 - 0x10000000;
    char* const from = at - uintptr_t(at) % step;
    for (const int way : {-1, 1}) {
        MEMORY_BASIC_INFORMATION i;
        for (char* p = from; (p - from) * way < reach && p > reinterpret_cast<char*>(step) && VirtualQuery(p, &i, sizeof i);) {
            if (i.State == MEM_FREE) {
                if (void* page = VirtualAlloc(p, 4096, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE)) return static_cast<char*>(page);
                p += way * step;
            } else {
                char* const end = static_cast<char*>(i.BaseAddress) + i.RegionSize + step - 1;
                p = way < 0 ? static_cast<char*>(i.AllocationBase) - step : end - uintptr_t(end) % step;
            }
        }
    }
    return nullptr;
}

static std::vector<HANDLE> otherThreads() {
    typedef LONG(NTAPI * GetNextThread)(HANDLE process, HANDLE after, ACCESS_MASK access, ULONG attributes, ULONG flags, HANDLE * next);
    static const auto next = reinterpret_cast<GetNextThread>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtGetNextThread"));
    std::vector<HANDLE> threads;
    HANDLE own = nullptr;
    for (HANDLE t = nullptr; next && next(GetCurrentProcess(), t, THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_LIMITED_INFORMATION, 0, 0, &t) >= 0;)
        if (GetThreadId(t) == GetCurrentThreadId()) own = t;
        else threads.push_back(t);
    if (own) CloseHandle(own);
    return threads;
}

static bool changeStart(const Jump& j) {
    DWORD protection;
    if (!VirtualProtect(j.at, sizeof j.is, PAGE_EXECUTE_READWRITE, &protection)) return false;
    bool done = false, again = true;
    for (int i = 0; i < 200 && again; ++i) {
        if (i) Sleep(1);
        std::vector<HANDLE> threads = otherThreads();
        again = false;
        for (HANDLE& t : threads) {
            if (SuspendThread(t) == DWORD(-1)) { CloseHandle(t), t = nullptr; continue; }
            CONTEXT c;
            c.ContextFlags = CONTEXT_CONTROL;
            again |= !GetThreadContext(t, &c) || (c.Rip > uintptr_t(j.at) && c.Rip < uintptr_t(j.at) + 5);
        }
        if (!again) done = InterlockedCompareExchange64(j.at, j.is, j.was) == j.was;
        for (const HANDLE t : threads) if (t) ResumeThread(t);
        for (const HANDLE t : threads) if (t) CloseHandle(t);
    }
    VirtualProtect(j.at, sizeof j.is, protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), j.at, sizeof j.is);
    return done;
}

static bool jumpInstall(const Target& f, void* with, void** original) {
    static char* page;
    static const unsigned char jump[] = {0xFF, 0x25, 0, 0, 0, 0};
    char* const at = static_cast<char*>(getGameBase()) + f.at;
    unsigned char now[sizeof f.start];
    if (!memRead(at, now, f.size) || memcmp(now, f.start.data(), f.size)) return false;
    bool done = false;
    AcquireSRWLockExclusive(&jumpLock);
    if (!leaving && jumpCount < int(std::size(jumps)) && (page || (page = pageNear(at)))) {
        char* const relay = page + 64 * jumpCount;
        char* const own = relay + 16;
        const char* const back = at + f.moved;
        memcpy(relay, jump, sizeof jump), memcpy(relay + sizeof jump, &with, sizeof with);
        memcpy(own, at, f.moved), memcpy(own + f.moved, jump, sizeof jump), memcpy(own + f.moved + sizeof jump, &back, sizeof back);
        FlushInstructionCache(GetCurrentProcess(), relay, 64);
        const ptrdiff_t distance = relay - (at + 5);
        const int32_t jumped = int32_t(distance);
        Jump& j = jumps[jumpCount];
        j.at = reinterpret_cast<LONG64*>(at);
        memcpy(&j.was, at, sizeof j.was);
        j.is = j.was;
        reinterpret_cast<unsigned char*>(&j.is)[0] = 0xE9, memcpy(reinterpret_cast<char*>(&j.is) + 1, &jumped, sizeof jumped);
        if (jumped == distance) {
            *original = own;
            if (changeStart(j)) ++jumpCount, done = true;
        }
    }
    ReleaseSRWLockExclusive(&jumpLock);
    return done;
}

static void jumpsRemove() {
    AcquireSRWLockExclusive(&jumpLock);
    leaving = true;
    const bool any = jumpCount > 0;
    while (jumpCount > 0) {
        const Jump& j = jumps[--jumpCount];
        DWORD protection;
        const bool open = VirtualProtect(j.at, sizeof j.was, PAGE_EXECUTE_READWRITE, &protection);
        HMODULE stays;
        if (!open || InterlockedCompareExchange64(j.at, j.was, j.is) != j.is)
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&jumpsRemove), &stays);
        if (open) VirtualProtect(j.at, sizeof j.was, protection, &protection);
        FlushInstructionCache(GetCurrentProcess(), j.at, sizeof j.was);
    }
    ReleaseSRWLockExclusive(&jumpLock);
    for (int i = 0; any && i < 300 && inside; ++i) Sleep(10);
    if (any) Sleep(50);
}

static bool block(const Target& f, void* with, void** original) {
    return hookInstall(self, static_cast<char*>(getGameBase()) + f.at, with, original, f.start.data(), f.size) > 0 || jumpInstall(f, with, original);
}

template <typename F>
static F own(void* const& function) {
    void* f;
    while (!(f = *const_cast<void* const volatile*>(&function))) SwitchToThread();
    return reinterpret_cast<F>(f);
}

// ---- The Lock ----
typedef void (*SetValue)(uint32_t, float);
typedef void (*SetStage)(uint32_t, int);
static void *setValue, *setStage;
static std::atomic<unsigned> kept;

static bool locked(uint32_t who) { return who == characters[0].hash || who == characters[1].hash; }

static void setValueSeen(uint32_t who, float to) {
    const Inside in;
    if (to != 0 && locked(who)) ++kept, to = 0;
    own<SetValue>(setValue)(who, to);
}

static void setStageSeen(uint32_t who, int to) {
    const Inside in;
    if (to != 0 && locked(who)) ++kept, to = 0;
    own<SetStage>(setStage)(who, to);
}

// ---- Popups ----
static bool aboutProfile(uint32_t label) { return std::binary_search(std::begin(kProfileLabels), std::end(kProfileLabels), label); }

typedef char* (*MessageText)(const void*, const uint32_t*, const void*);
typedef uint32_t (*QueueMessage)(void*, uint32_t, char*);
static void *messageText, *queueMessage;
static std::atomic<unsigned> popups;
static thread_local bool profileText;

static char* messageTextSeen(const void* type, const uint32_t* field, const void* message) {
    const Inside in;
    char* text = own<MessageText>(messageText)(type, field, message);
    const char* entry = text ? *reinterpret_cast<char**>(text + 0x10) : nullptr;
    if (entry && *reinterpret_cast<const char* const*>(entry) == static_cast<char*>(getGameBase()) + kTextTable)
        profileText |= aboutProfile(*reinterpret_cast<const uint32_t*>(entry + 0x28));
    return text;
}

static bool profilePopup(uint32_t type, const char* popup) {
    const auto label = [popup](int at) { return aboutProfile(*reinterpret_cast<const uint32_t*>(popup + at)); };
    switch (type) {
    case 0: return label(0xC8);
    case 2: case 3: case 4: case 6: case 11: return label(0x58);
    case 7: return label(0x58) || label(0x68);
    case 8: return label(0x70);
    case 12: return label(0x90) || label(0xA0);
    default: return false;
    }
}

static uint32_t queueMessageSeen(void* queue, uint32_t type, char* popup) {
    const Inside in;
    const bool profile = std::exchange(profileText, false) || profilePopup(type, popup);
    if (!profile) return own<QueueMessage>(queueMessage)(queue, type, popup);
    ++popups;
    (**reinterpret_cast<void (***)(void*, int)>(popup))(popup, 1);
    return 0;
}

// ---- Character Switch Display ----
typedef bool (*MakeGraphic)(void*, const char*, void*, void*, void*, void*);
static void* makeGraphic;
static std::atomic<unsigned> faces;

static bool makeGraphicSeen(void* movie, const char* name, void* domain, void* result, void* count, void* values) {
    const Inside in;
    if (name && !std::strcmp(name, "general.hud.TemperamentComp")) ++faces, name = "flash.display.MovieClip";
    return own<MakeGraphic>(makeGraphic)(movie, name, domain, result, count, values);
}

// ---- Lucia & Jason Statistics/Information Page ----
struct Edit { uint32_t at; unsigned char was[8], jump[3]; };
static const Hash kPageScript = 0x17CA1D94;
static const Edit pageEdits[] = {
    {0x1E61E7, {0x19, 0xB7, 0xF6, 0xC2, 0x8D, 0x10, 0x53, 0x36}, {0x69, 0x19, 0xA3}},
    {0x297274, {0xF6, 0xC2, 0x59, 0x73, 0x11, 0x2F, 0x1F, 0xCD}, {0x69, 0x19, 0xE3}},
    {0x297314, {0xF6, 0xC2, 0xA1, 0x9F, 0xFE, 0x3D, 0x1F, 0xCD}, {0x69, 0x19, 0xE3}},
};

template <typename T>
static T at(const char* where, uintptr_t offset) {
    T out{};
    return memRead(where + offset, &out, sizeof out) ? out : T{};
}

static char* scriptCode(Hash name) {
    const char* list = static_cast<char*>(getGameBase()) + kScripts;
    const auto links = at<const char*>(list, 0x80), chains = at<const char*>(list, 0x90), used = at<const char*>(list, 0x60), entries = at<const char*>(list, 0x38);
    const uint32_t count = at<uint32_t>(list, 0x98);
    if (!links || !chains || !used || !entries || !count) return nullptr;
    uint32_t link = 0;
    if (!memRead(chains + 4 * uintptr_t(name % count), &link, sizeof link)) return nullptr;
    for (int i = 0; i < 1000 && link != ~0u; ++i) {
        uint32_t node[3]; 
        if (!memRead(links + 12 * uintptr_t(link), node, sizeof node)) return nullptr;
        if (node[0] != name) { link = node[2]; continue; }
        const uint32_t number = node[1] & 0x3FFFFF;
        if (number == 0x3FFFFF || !(at<unsigned char>(used, number >> 3) >> (number & 7) & 1)) return nullptr;
        const char* script = at<const char*>(entries, uintptr_t(number) * at<uint32_t>(list, 0x40));
        return script && at<Hash>(script, 0x10) == name ? at<char*>(script, 0xE8) : nullptr;
    }
    return nullptr;
}

static bool edit(char* code, const Edit& e, bool jump) {
    unsigned char now[8], want[8];
    if (!memRead(code + e.at, now, sizeof now)) return false;
    memcpy(want, e.was, sizeof want);
    if (jump) memcpy(want, e.jump, sizeof e.jump);
    if (!memcmp(now, want, sizeof now)) return true;
    unsigned char other[8];
    memcpy(other, e.was, sizeof other);
    if (!jump) memcpy(other, e.jump, sizeof e.jump);
    if (memcmp(now, other, sizeof now)) return false;
    if (!memWrite(code + e.at, now, 4)) return false;
    LONG four;
    memcpy(&four, want, sizeof four);
    InterlockedExchange(reinterpret_cast<LONG*>(code + e.at), four);
    return true;
}

static void editPage(bool jump) {
    static SRWLOCK lock = SRWLOCK_INIT;
    static int state;
    AcquireSRWLockExclusive(&lock);
    if (!jump) leaving = true;
    char* code = leaving && jump ? nullptr : scriptCode(kPageScript);
    if (code) {
        bool known = true;
        for (const Edit& e : pageEdits) {
            unsigned char now[8];
            known &= memRead(code + e.at, now, sizeof now) && (!memcmp(now, e.was, 3) || !memcmp(now, e.jump, 3)) && !memcmp(now + 3, e.was + 3, 5);
        }
        bool done = known;
        for (const Edit& e : pageEdits) done = done && edit(code, e, jump);
        if (!done && known) for (const Edit& e : pageEdits) edit(code, e, false);
        if (jump && state != (done ? 1 : -1)) log("Disable Criminal Profile: %s the Jason & Lucia page", done ? "taken off" : "could not be taken off");
        state = done ? 1 : -1;
    } else {
        state = 0;
    }
    ReleaseSRWLockExclusive(&lock);
}

// ---- Both At Work ----
static HANDLE early;
static bool queueOff, popupsOff, facesOff;
static void hideInterface() {
    static SRWLOCK lock = SRWLOCK_INIT;
    AcquireSRWLockExclusive(&lock);
    if (hideUi && getGameVersion() == kBuild) {
        if (!facesOff) facesOff = block(kMakeGraphic, reinterpret_cast<void*>(&makeGraphicSeen), &makeGraphic);
        if (!queueOff) queueOff = block(kQueueMessage, reinterpret_cast<void*>(&queueMessageSeen), &queueMessage);
        if (queueOff && !popupsOff) popupsOff = block(kMessageText, reinterpret_cast<void*>(&messageTextSeen), &messageText);
    }
    ReleaseSRWLockExclusive(&lock);
}

static bool hold(Character& c) {
    const float was = profileValue(c.hash);
    const int at = profileStage(c.hash);
    if (was == 0 && at == 0) return true;
    if (was != 0) setProfileValue(c.hash, 0.0f);
    if (at != 0) setProfileStage(c.hash, 0);
    if (profileValue(c.hash) != 0 || profileStage(c.hash) != 0) return ++c.refused < 300;
    c.refused = 0;
    if (!c.undone++) log("Disable Criminal Profile: %s was at %.1f (stage %d), put back to 0", c.name, was, at);
    return true;
}

static void setWitnessReports(bool allowed) {
    const Entity me = thePlayer();
    if (exists(me)) stopWitnessReports(me, !allowed), witnessesOff = !allowed;
}

static void run() {
    if (getGameVersion() != kBuild) {
        log("Disable Criminal Profile: made for game build 1.0.2.1 (%u), this is %u. Doing nothing.", kBuild, getGameVersion());
        for (;;) scriptWait(60000);
    }
    void* original = nullptr;
    const bool judging = block(kJudge, reinterpret_cast<void*>(&judge), &original);
    const bool counting = block(kCount, reinterpret_cast<void*>(&count), &original);
    const bool values = block(kSetValue, reinterpret_cast<void*>(&setValueSeen), &setValue);
    const bool stages = block(kSetStage, reinterpret_cast<void*>(&setStageSeen), &setStage);
    hideInterface();
    log("Disable Criminal Profile 1.0.2 by Aciseus: running, the profile is %s, its popups are %s, witness reports %s",
        judging && counting && values && stages ? "locked at Professional" : "put back to Professional every frame (it could not be locked)",
        !hideUi ? "left as they are" : popupsOff ? "off" : "on (they could not be switched off)",
        noWitnesses ? "off" : "left as they are");
    if (hideUi && !facesOff) log("Disable Criminal Profile: could not be taken off the character switch display");
    ULONGLONG witnessAt = 0, reportAt = 0, editAt = 0;
    bool facesTold = false;
    unsigned reported = 0;
    for (;; scriptWait(0)) {
        if (const ULONGLONG now = GetTickCount64(); hideUi && now >= editAt) editPage(true), editAt = now + 500;
        if (faces && !std::exchange(facesTold, true)) log("Disable Criminal Profile: taken off the character switch display");
        if (!charactersLoaded()) continue;
        for (Character& c : characters)
            if (!hold(c)) {
                log("Disable Criminal Profile: the game did not keep %s at 0 (%.1f, stage %d). Stopped putting it back.", c.name, profileValue(c.hash), profileStage(c.hash));
                if (witnessesOff) setWitnessReports(true);
                for (;;) scriptWait(60000);
            }
        const ULONGLONG now = GetTickCount64();
        if (noWitnesses && now >= witnessAt) setWitnessReports(false), witnessAt = now + 250;
        const unsigned stopped = blocked, held = kept, refused = popups, seen = stopped + held + refused + characters[0].undone + characters[1].undone;
        if (seen != reported && now >= reportAt) {
            log("Disable Criminal Profile: so far %u acts not counted, %u changes by scripts refused, %u popups not shown, put back to 0: Jason %u times, Lucia %u times", stopped, held, refused, characters[0].undone, characters[1].undone);
            reported = seen, reportAt = now + 60000;
        }
    }
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID ending) {
    if (reason == DLL_PROCESS_ATTACH) {
        self = module;
        DisableThreadLibraryCalls(module);
        wchar_t ini[MAX_PATH];
        const DWORD n = GetModuleFileNameW(module, ini, MAX_PATH);
        if (n > 4 && n < MAX_PATH) {
            wcscpy_s(ini + n - 4, 5, L".ini");
            noWitnesses = GetPrivateProfileIntW(L"Settings", L"NoWitnessReports", 1, ini) != 0;
            hideUi = GetPrivateProfileIntW(L"Settings", L"HideProfileUI", 1, ini) != 0;
        }
        unloadHandlerRegister(module, [] {
            if (early) WaitForSingleObject(early, 5000), CloseHandle(early), early = nullptr;
            if (witnessesOff) setWitnessReports(true);
            if (hideUi && getGameVersion() == kBuild) editPage(false);
            jumpsRemove();
        });
        scriptRegister(module, run);
        if (hideUi) early = CreateThread(nullptr, 0, [](void*) -> DWORD { hideInterface(); return 0; }, nullptr, 0, nullptr);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(self);
        if (!ending) jumpsRemove();
    }
    return TRUE;
}