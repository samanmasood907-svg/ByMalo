#include <windows.h>
#include <string>
#include <vector>
#include <cstdlib>

typedef DWORD Void;
typedef DWORD Any;
typedef DWORD uint;
typedef DWORD Hash;
typedef int Entity;
typedef int Player;
typedef int FireId;
typedef int Ped;
typedef int Vehicle;
typedef int Cam;
typedef int CarGenerator;
typedef int Group;
typedef int Train;
typedef int Pickup;
typedef int Object;
typedef int Weapon;
typedef int Interior;
typedef int Blip;
typedef int Texture;
typedef int TextureDict;
typedef int CoverPoint;
typedef int Camera;
typedef int TaskSequence;
typedef int ColourIndex;
typedef int Sphere;
typedef int ScrHandle;

struct Vector3 {
    float x;
    DWORD _paddingx;
    float y;
    DWORD _paddingy;
    float z;
    DWORD _paddingz;
};

typedef void(*KeyboardHandler)(DWORD, WORD, BYTE, BOOL, BOOL, BOOL, BOOL);
typedef void(*ScriptMainFn)();

HMODULE hScriptHookV = NULL;
typedef void(*tScriptRegister)(HMODULE, ScriptMainFn);
typedef void(*tScriptUnregister)(HMODULE);
typedef void(*tKeyboardHandlerRegister)(KeyboardHandler);
typedef void(*tKeyboardHandlerUnregister)(KeyboardHandler);
typedef void(*tScriptWait)(DWORD);
typedef void(*tNativeInit)(UINT64);
typedef void(*tNativePush64)(UINT64);
typedef PUINT64(*tNativeCall)();
typedef int(*tWorldGetAllVehicles)(int*, int);
typedef int(*tWorldGetAllPeds)(int*, int);

tScriptRegister fnScriptRegister = NULL;
tScriptUnregister fnScriptUnregister = NULL;
tKeyboardHandlerRegister fnKeyboardHandlerRegister = NULL;
tKeyboardHandlerUnregister fnKeyboardHandlerUnregister = NULL;
tScriptWait fnScriptWait = NULL;
tNativeInit fnNativeInit = NULL;
tNativePush64 fnNativePush64 = NULL;
tNativeCall fnNativeCall = NULL;
tWorldGetAllVehicles fnWorldGetAllVehicles = NULL;
tWorldGetAllPeds fnWorldGetAllPeds = NULL;

void InitScriptHook() {
    hScriptHookV = GetModuleHandleA("ScriptHookV.dll");
    if (hScriptHookV) {
        fnScriptRegister = (tScriptRegister)GetProcAddress(hScriptHookV, "?scriptRegister@@YAXPEAUHINSTANCE__@@P6AXXZ@Z");
        fnScriptUnregister = (tScriptUnregister)GetProcAddress(hScriptHookV, "?scriptUnregister@@YAXPEAUHINSTANCE__@@@Z");
        fnKeyboardHandlerRegister = (tKeyboardHandlerRegister)GetProcAddress(hScriptHookV, "?keyboardHandlerRegister@@YAXP6AXKGEHHHH@Z@Z");
        fnKeyboardHandlerUnregister = (tKeyboardHandlerUnregister)GetProcAddress(hScriptHookV, "?keyboardHandlerUnregister@@YAXP6AXKGEHHHH@Z@Z");
        fnScriptWait = (tScriptWait)GetProcAddress(hScriptHookV, "?scriptWait@@YAXK@Z");
        fnNativeInit = (tNativeInit)GetProcAddress(hScriptHookV, "?nativeInit@@YAX_K@Z");
        fnNativePush64 = (tNativePush64)GetProcAddress(hScriptHookV, "?nativePush64@@YAX_K@Z");
        fnNativeCall = (tNativeCall)GetProcAddress(hScriptHookV, "?nativeCall@@YAPEA_KXZ");
        fnWorldGetAllVehicles = (tWorldGetAllVehicles)GetProcAddress(hScriptHookV, "?worldGetAllVehicles@@YAHPEAHH@Z");
        fnWorldGetAllPeds = (tWorldGetAllPeds)GetProcAddress(hScriptHookV, "?worldGetAllPeds@@YAHPEAHH@Z");
    }
}

void WAIT(DWORD time) { if (fnScriptWait) fnScriptWait(time); }
int worldGetAllVehicles(int* arr, int arrSize) { return fnWorldGetAllVehicles ? fnWorldGetAllVehicles(arr, arrSize) : 0; }
int worldGetAllPeds(int* arr, int arrSize) { return fnWorldGetAllPeds ? fnWorldGetAllPeds(arr, arrSize) : 0; }

template <typename T>
void nativePush(T val) {
    UINT64 val64 = 0;
    *(T*)(&val64) = val;
    if (fnNativePush64) fnNativePush64(val64);
}

template <typename R>
R invoke(UINT64 hash) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1>
R invoke(UINT64 hash, T1 p1) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1, typename T2>
R invoke(UINT64 hash, T1 p1, T2 p2) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1); nativePush(p2);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1, typename T2, typename T3>
R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1, typename T2, typename T3, typename T4>
R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1, typename T2, typename T3, typename T4, typename T5>
R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4, T5 p5) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4); nativePush(p5);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4, T5 p5, T6 p6) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4); nativePush(p5); nativePush(p6);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4, T5 p5, T6 p6, T7 p7) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4); nativePush(p5); nativePush(p6); nativePush(p7);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7, typename T8>
R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4, T5 p5, T6 p6, T7 p7, T8 p8) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4); nativePush(p5); nativePush(p6); nativePush(p7); nativePush(p8);
    return *(R*)(fnNativeCall());
}

template <typename R, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7, typename T8, typename T9, typename T10, typename T11>
R invoke(UINT64 hash, T1 p1, T2 p2, T3 p3, T4 p4, T5 p5, T6 p6, T7 p7, T8 p8, T9 p9, T10 p10, T11 p11) {
    if (!fnNativeInit || !fnNativeCall) return R();
    fnNativeInit(hash); nativePush(p1); nativePush(p2); nativePush(p3); nativePush(p4); nativePush(p5); nativePush(p6); nativePush(p7); nativePush(p8); nativePush(p9); nativePush(p10); nativePush(p11);
    return *(R*)(fnNativeCall());
}
const int KEYS_SIZE = 255;
struct {
    DWORD time;
    BOOL isWithAlt;
    BOOL wasDownBefore;
    BOOL isUpNow;
} keyStates[KEYS_SIZE];

void OnKeyboardMessage(DWORD key, WORD repeats, BYTE scanCode, BOOL isExtended, BOOL isWithAlt, BOOL wasDownBefore, BOOL isUpNow) {
    if (key < KEYS_SIZE) {
        keyStates[key].time = GetTickCount();
        keyStates[key].isWithAlt = isWithAlt;
        keyStates[key].wasDownBefore = wasDownBefore;
        keyStates[key].isUpNow = isUpNow;
    }
}

void ResetKeyState(DWORD key) {
    if (key < KEYS_SIZE) memset(&keyStates[key], 0, sizeof(keyStates[0]));
}

bool IsKeyJustUp(DWORD key, bool exclusive = true) {
    bool b = (key < KEYS_SIZE) ? (GetTickCount() < keyStates[key].time + 100 && keyStates[key].isUpNow) : false;
    if (b && exclusive) ResetKeyState(key);
    return b;
}

std::vector<std::string> mainOptions = {
    "1. Kalapcha Krdn (Handcuff)",
    "2. Dzikrdn / Pshknin (Robbery)",
    "3. Xstna Naw Sayara (Put in Vehicle)",
    "4. Henana Darawa la Sayara (Take out Vehicle)"
};

struct LootItem {
    std::string label;
    int type;
    int amount;
    Hash weaponHash;
    bool taken;
};

std::vector<LootItem> targetLoot;
bool menuOpen = false;
bool inRobberyMenu = false;
int selectedIndex = 0;

Ped arrestedPed = 0;
bool isCuffed = false;
bool targetIsPlayer = false;
bool iAmCuffedByOther = false;
bool decorRegistered = false;

void RegisterOnlineDecors() {
    if (!decorRegistered) {
        invoke<Void>(0x9FD90732F56403CE, (char*)"Malo_Cuff", 3);
        invoke<Void>(0x9FD90732F56403CE, (char*)"Malo_CopID", 3);
        invoke<Void>(0x9FD90732F56403CE, (char*)"Malo_RobCash", 3);
        invoke<Void>(0x9FD90732F56403CE, (char*)"Malo_RobWep", 3);
        invoke<Void>(0x9FD90732F56403CE, (char*)"Malo_VehAct", 3);
        invoke<Void>(0x9FD90732F56403CE, (char*)"Malo_VehID", 3);
        decorRegistered = true;
    }
}

void ShowNotification(const std::string& text) {
    invoke<Void>(0x202709F4C58A0424, (char*)"STRING");
    invoke<Void>(0x6C188BE134E074AA, (char*)text.c_str());
    invoke<int>(0x2ED7843F8F801023, false, false);
}

void DrawMenuText(const std::string& text, float x, float y, float scale, int r, int g, int b, int a, bool center = false) {
    invoke<Void>(0x66E0276CC5F6B9DA, 0);
    invoke<Void>(0x038C1F517D7FDCF8, 1);
    invoke<Void>(0x07C837F9A01C34C9, scale, scale);
    invoke<Void>(0xBE6B23FFA53FB442, r, g, b, a);
    invoke<Void>(0xC02F4DBFB51D988B, center);
    invoke<Void>(0x25FBB336DF1804CB, (char*)"STRING");
    invoke<Void>(0x6C188BE134E074AA, (char*)text.c_str());
    invoke<Void>(0xCD015E5BB0D96A57, x, y);
}

bool IsInOnlineMode() {
    return invoke<BOOL>(0x1077788E268557C2);
}

int GetMyCash() {
    Ped playerPed = invoke<Ped>(0xD80958FC74E988A6);
    if (IsInOnlineMode()) {
        int wallet = 0;
        invoke<BOOL>(0x767FBC2AC802EF3D, invoke<Hash>(0xD24D37CC275948CC, (char*)"MP0_WALLET_BALANCE"), &wallet, -1);
        if (wallet <= 0) wallet = invoke<int>(0x3F69145BBA87BAE7, playerPed);
        return wallet;
    } else {
        Hash statName = invoke<Hash>(0xD24D37CC275948CC, (char*)"SP0_TOTAL_CASH");
        int cash = 0;
        invoke<BOOL>(0x767FBC2AC802EF3D, statName, &cash, -1);
        return cash;
    }
}

void ModifyMyCash(int delta) {
    Ped playerPed = invoke<Ped>(0xD80958FC74E988A6);
    if (IsInOnlineMode()) {
        Hash mpStat = invoke<Hash>(0xD24D37CC275948CC, (char*)"MP0_WALLET_BALANCE");
        int wallet = 0;
        invoke<BOOL>(0x767FBC2AC802EF3D, mpStat, &wallet, -1);
        int newWallet = (wallet + delta < 0) ? 0 : (wallet + delta);
        invoke<BOOL>(0xB3271D7AB655B441, mpStat, newWallet, true);
        invoke<Void>(0xA9C8960E8684C1B5, playerPed, newWallet);
    } else {
        Hash playerModel = invoke<Hash>(0x9F47B058362C84B5, playerPed);
        Hash statName = invoke<Hash>(0xD24D37CC275948CC, (char*)"SP0_TOTAL_CASH");
        if (playerModel == invoke<Hash>(0xD24D37CC275948CC, (char*)"player_one")) statName = invoke<Hash>(0xD24D37CC275948CC, (char*)"SP1_TOTAL_CASH");
        else if (playerModel == invoke<Hash>(0xD24D37CC275948CC, (char*)"player_two")) statName = invoke<Hash>(0xD24D37CC275948CC, (char*)"SP2_TOTAL_CASH");

        int currentCash = 0;
        invoke<BOOL>(0x767FBC2AC802EF3D, statName, &currentCash, -1);
        int newCash = (currentCash + delta < 0) ? 0 : (currentCash + delta);
        invoke<BOOL>(0xB3271D7AB655B441, statName, newCash, true);
    }
}
Ped GetClosestTarget(float maxDistance, bool& outIsPlayer) {
    Ped playerPed = invoke<Ped>(0xD80958FC74E988A6);
    Player myPlayer = invoke<Player>(0x4F8644AF03D0E0D6);
    Vector3 playerPos = invoke<Vector3>(0x3FEF770D40960D5A, playerPed, true);

    Ped closestPed = 0;
    float closestDist = maxDistance;
    outIsPlayer = false;

    for (int i = 0; i < 32; i++) {
        if (i != myPlayer && invoke<BOOL>(0xB8DFD30D6973E135, i)) {
            Ped targetPed = invoke<Ped>(0x43A66C31C68491C0, i);
            if (targetPed != 0 && targetPed != playerPed && invoke<BOOL>(0x7239B21A38F536BA, targetPed) && !invoke<BOOL>(0x3317DEDB88C95038, targetPed, true)) {
                Vector3 pedPos = invoke<Vector3>(0x3FEF770D40960D5A, targetPed, true);
                float dist = invoke<float>(0xF1B760881820C952, playerPos.x, playerPos.y, playerPos.z, pedPos.x, pedPos.y, pedPos.z, true);
                if (dist < closestDist) {
                    closestDist = dist;
                    closestPed = targetPed;
                    outIsPlayer = true;
                }
            }
        }
    }

    if (closestPed != 0) return closestPed;

    const int maxPeds = 100;
    Ped peds[maxPeds];
    int count = worldGetAllPeds(peds, maxPeds);

    for (int i = 0; i < count; i++) {
        if (peds[i] != playerPed && !invoke<BOOL>(0x3317DEDB88C95038, peds[i], true) && invoke<BOOL>(0xB980061DA992779D, peds[i])) {
            Vector3 pedPos = invoke<Vector3>(0x3FEF770D40960D5A, peds[i], true);
            float dist = invoke<float>(0xF1B760881820C952, playerPos.x, playerPos.y, playerPos.z, pedPos.x, pedPos.y, pedPos.z, true);
            if (dist < closestDist) {
                closestDist = dist;
                closestPed = peds[i];
                outIsPlayer = false;
            }
        }
    }
    return closestPed;
}

Vehicle GetClosestVehicle(float maxDistance) {
    Ped playerPed = invoke<Ped>(0xD80958FC74E988A6);
    Vector3 playerPos = invoke<Vector3>(0x3FEF770D40960D5A, playerPed, true);
    const int maxVehs = 100;
    Vehicle vehs[maxVehs];
    int count = worldGetAllVehicles(vehs, maxVehs);
    Vehicle closestVeh = 0;
    float closestDist = maxDistance;

    for (int i = 0; i < count; i++) {
        Vector3 vehPos = invoke<Vector3>(0x3FEF770D40960D5A, vehs[i], true);
        float dist = invoke<float>(0xF1B760881820C952, playerPos.x, playerPos.y, playerPos.z, vehPos.x, vehPos.y, vehPos.z, true);
        if (dist < closestDist) {
            closestDist = dist;
            closestVeh = vehs[i];
        }
    }
    return closestVeh;
}

void GenerateTargetLoot(Ped target, bool isPlayer) {
    targetLoot.clear();
    int targetCash = invoke<int>(0x3F69145BBA87BAE7, target);
    if (targetCash <= 0 && !isPlayer) {
        targetCash = (rand() % 450) + 50;
        invoke<Void>(0xA9C8960E8684C1B5, target, targetCash);
    }
    targetLoot.push_back({"1. Para (Cash): $" + std::to_string(targetCash), 0, targetCash, 0, false});

    std::vector<std::pair<std::string, Hash>> weaponsToCheck = {
        {"Pistol", 0x1B06D571}, {"Combat Pistol", 0x5EF9FEC4}, {"Heavy Pistol", 0xD205520E},
        {"AP Pistol", 0x22D8FE39}, {"Micro SMG", 0x13532244}, {"SMG", 0x2BE6766B},
        {"Pump Shotgun", 0x1D073A89}, {"Sawed-Off Shotgun", 0x7846A318}, {"Assault Rifle", 0xBFEFFF6D},
        {"Carbine Rifle", 0x83BF0278}, {"Sniper Rifle", 0x05FC3C11}, {"Chaqo (Knife)", 0x99B507EA},
        {"Dar (Bat)", 0x958A4A8F}, {"Chakuji Asin", 0x84BD7BFD}
    };

    int itemNum = 2;
    for (auto& w : weaponsToCheck) {
        if (invoke<BOOL>(0x8DECB02F88F428BC, target, w.second, false)) {
            int ammo = invoke<int>(0x015A522136D7F951, target, w.second);
            std::string labelText = std::to_string(itemNum++) + ". " + w.first;
            if (ammo > 0) labelText += " (" + std::to_string(ammo) + " Fishak)";
            targetLoot.push_back({labelText, 1, ammo, w.second, false});
        }
    }
}

void ToggleHandcuff() {
    Player myPlayer = invoke<Player>(0x4F8644AF03D0E0D6);
    if (!isCuffed) {
        bool isPlr = false;
        Ped target = GetClosestTarget(4.0f, isPlr);
        if (target != 0 && invoke<BOOL>(0x7239B21A38F536BA, target)) {
            arrestedPed = target;
            isCuffed = true;
            targetIsPlayer = isPlr;
            GenerateTargetLoot(arrestedPed, targetIsPlayer);

            if (targetIsPlayer) {
                invoke<BOOL>(0x0CE934334642B46A, arrestedPed, (char*)"Malo_Cuff", 1);
                invoke<BOOL>(0x0CE934334642B46A, arrestedPed, (char*)"Malo_CopID", myPlayer);
                ShowNotification("~b~Hawrekaw dastgir kra! (Online Sync)");
            } else {
                invoke<Void>(0xAAA34F8A7CB32098, arrestedPed);
                invoke<Void>(0xDF1AF8B5D56542FA, arrestedPed, true);
                invoke<Void>(0xED7F7EFE9FABF340, arrestedPed, false);
                invoke<Void>(0xADF692B254977C0C, arrestedPed, 0xA2719263, true);
                invoke<Void>(0x9F8AA94D6D97DBF4, arrestedPed, true);

                invoke<Void>(0xD3BD40951412FEF6, (char*)"mp_arresting");
                int timeout = 0;
                while (!invoke<BOOL>(0xD031A9162D01088C, (char*)"mp_arresting") && timeout < 500) {
                    WAIT(10);
                    timeout++;
                }
                invoke<Void>(0xEA47FE3719165B94, arrestedPed, (char*)"mp_arresting", (char*)"idle", 8.0f, -8.0f, -1, 49, 0.0f, false, false, false);
                ShowNotification("~b~Kasaka kalapcha kra!");
            }
        } else {
            ShowNotification("~r~Hich kasik la nzikt niya!");
        }
    } else {
        if (invoke<BOOL>(0x7239B21A38F536BA, arrestedPed)) {
            if (targetIsPlayer) {
                invoke<BOOL>(0x0CE934334642B46A, arrestedPed, (char*)"Malo_Cuff", 0);
            } else {
                invoke<Void>(0xDF1AF8B5D56542FA, arrestedPed, false);
                invoke<Void>(0xED7F7EFE9FABF340, arrestedPed, true);
                invoke<Void>(0x9F8AA94D6D97DBF4, arrestedPed, false);
                invoke<Void>(0xAAA34F8A7CB32098, arrestedPed);
            }
            ShowNotification("~g~Kalapchaka krayawa!");
        }
        isCuffed = false;
        inRobberyMenu = false;
        targetIsPlayer = false;
        arrestedPed = 0;
        targetLoot.clear();
    }
}

void OpenRobberyList() {
    if (!isCuffed || !invoke<BOOL>(0x7239B21A38F536BA, arrestedPed)) {
        ShowNotification("~r~Sarata dabet kasaka kalapcha bkayt inja dzi le bkayt!");
        return;
    }
    Ped playerPed = invoke<Ped>(0xD80958FC74E988A6);
    Vector3 pPos = invoke<Vector3>(0x3FEF770D40960D5A, playerPed, true);
    Vector3 tPos = invoke<Vector3>(0x3FEF770D40960D5A, arrestedPed, true);
    float dist = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, tPos.x, tPos.y, tPos.z, true);
    if (dist > 4.0f) {
        ShowNotification("~r~Zor la kasaka durit, nzik bba bo pshknin!");
        return;
    }
    inRobberyMenu = true;
    selectedIndex = 0;
}

void TakeSelectedLoot(int index) {
    if (index < 0 || index >= targetLoot.size() || !invoke<BOOL>(0x7239B21A38F536BA, arrestedPed)) return;
    if (targetLoot[index].taken) {
        ShowNotification("~y~Am shtat peshtr brduwa!");
        return;
    }
    Ped playerPed = invoke<Ped>(0xD80958FC74E988A6);

    if (targetLoot[index].type == 0) {
        targetLoot[index].taken = true;
        int amountToTake = targetLoot[index].amount;
        if (amountToTake <= 0) {
            ShowNotification("~r~Hich parayaki cashi pe niya!");
            return;
        }
        if (targetIsPlayer) {
            invoke<BOOL>(0x0CE934334642B46A, arrestedPed, (char*)"Malo_RobCash", amountToTake);
        } else {
            int currentTargetCash = invoke<int>(0x3F69145BBA87BAE7, arrestedPed);
            int remainingCash = (currentTargetCash - amountToTake < 0) ? 0 : (currentTargetCash - amountToTake);
            invoke<Void>(0xA9C8960E8684C1B5, arrestedPed, remainingCash);
        }
        ModifyMyCash(amountToTake);
        ShowNotification("~g~$" + std::to_string(amountToTake) + " Cash zyad bu bo naw parakant!");
    } else if (targetLoot[index].type == 1) {
        Hash wHash = targetLoot[index].weaponHash;
        int ammoCount = targetLoot[index].amount;
        if (invoke<BOOL>(0x8DECB02F88F428BC, playerPed, wHash, false)) {
            ShowNotification("~r~Am chakat peshtr peya, natwanit bibayt!");
            return;
        }
        targetLoot[index].taken = true;
        if (targetIsPlayer) {
            invoke<BOOL>(0x0CE934334642B46A, arrestedPed, (char*)"Malo_RobWep", (int)wHash);
        } else {
            invoke<Void>(0x14E56BC5B5DB6A19, arrestedPed, wHash, 0);
            invoke<Void>(0x4899CB088EDF59B8, arrestedPed, wHash);
        }
        invoke<Void>(0xBF0FD6E56C964FCB, playerPed, wHash, ammoCount, false, true);
        ShowNotification("~g~Chak u (" + std::to_string(ammoCount) + ") fishak zyad bun bo naw ashyakant!");
    }
}
void PutInVehicle() {
    if (isCuffed && invoke<BOOL>(0x7239B21A38F536BA, arrestedPed)) {
        Vehicle veh = GetClosestVehicle(6.0f);
        if (veh != 0 && invoke<BOOL>(0x7239B21A38F536BA, veh)) {
            if (targetIsPlayer) {
                int netVeh = invoke<int>(0xA11700682F3AD45C, veh);
                invoke<BOOL>(0x0CE934334642B46A, arrestedPed, (char*)"Malo_VehID", netVeh);
                invoke<BOOL>(0x0CE934334642B46A, arrestedPed, (char*)"Malo_VehAct", 1);
                ShowNotification("~g~Ferman nardra hawrekaw bcheta naw sayara!");
            } else {
                int seatIndex = -2;
                if (invoke<BOOL>(0x22AC59A870E6A669, veh, 2)) seatIndex = 2;
                else if (invoke<BOOL>(0x22AC59A870E6A669, veh, 1)) seatIndex = 1;
                else if (invoke<BOOL>(0x22AC59A870E6A669, veh, 0)) seatIndex = 0;

                if (seatIndex != -2) {
                    invoke<Void>(0xAAA34F8A7CB32098, arrestedPed);
                    invoke<Void>(0xF75B0D629E1C063D, arrestedPed, veh, seatIndex);
                    ShowNotification("~g~Kasaka xraya naw sayara!");
                } else {
                    ShowNotification("~r~Kushni batal la sayarakada niya!");
                }
            }
        } else {
            ShowNotification("~r~Hich sayarayak la nzikt niya!");
        }
    } else {
        ShowNotification("~r~Sarata dabet kasik kalapcha bkayt!");
    }
}

void TakeOutOfVehicle() {
    if (isCuffed && invoke<BOOL>(0x7239B21A38F536BA, arrestedPed)) {
        if (targetIsPlayer) {
            invoke<BOOL>(0x0CE934334642B46A, arrestedPed, (char*)"Malo_VehAct", 2);
            ShowNotification("~y~Ferman nardra hawrekaw la sayara darchet!");
        } else {
            if (invoke<BOOL>(0x997ABD671D25CA0B, arrestedPed, false)) {
                Vehicle veh = invoke<Vehicle>(0x9A9112A0FE9A4713, arrestedPed, false);
                invoke<Void>(0xD3DBCE61A490BE02, arrestedPed, veh, 256);
                WAIT(1500);
                invoke<Void>(0xEA47FE3719165B94, arrestedPed, (char*)"mp_arresting", (char*)"idle", 8.0f, -8.0f, -1, 49, 0.0f, false, false, false);
                ShowNotification("~y~Kasaka la sayara henraya darawa!");
            } else {
                ShowNotification("~r~Kasaka la naw sayarada niya!");
            }
        }
    } else {
        ShowNotification("~r~Hich kasiki kalapchakraw niya!");
    }
}

void ProcessIncomingOnlineSync() {
    Ped myPed = invoke<Ped>(0xD80958FC74E988A6);
    if (!invoke<BOOL>(0x7239B21A38F536BA, myPed)) return;

    int myCash = GetMyCash();
    if (invoke<int>(0x3F69145BBA87BAE7, myPed) != myCash) {
        invoke<Void>(0xA9C8960E8684C1B5, myPed, myCash);
    }

    if (invoke<BOOL>(0x05661B80A8C9165F, myPed, (char*)"Malo_Cuff")) {
        int cuffState = invoke<int>(0xA06C969B02A97298, myPed, (char*)"Malo_Cuff");
        if (cuffState == 1) {
            if (!iAmCuffedByOther) {
                iAmCuffedByOther = true;
                menuOpen = false;
                invoke<Void>(0xDF1AF8B5D56542FA, myPed, true);
                invoke<Void>(0xED7F7EFE9FABF340, myPed, false);
                invoke<Void>(0xADF692B254977C0C, myPed, 0xA2719263, true);
                ShowNotification("~r~To kalapcha krayt la layan hawrekawa!");
            }
            invoke<Void>(0xFE99B66D079CF6BC, 0, 24, true);
            invoke<Void>(0xFE99B66D079CF6BC, 0, 25, true);
            invoke<Void>(0xFE99B66D079CF6BC, 0, 37, true);
            invoke<Void>(0xFE99B66D079CF6BC, 0, 75, true);

            if (!invoke<BOOL>(0x1F0B79228E461EC9, myPed, (char*)"mp_arresting", (char*)"idle", 3)) {
                invoke<Void>(0xD3BD40951412FEF6, (char*)"mp_arresting");
                if (invoke<BOOL>(0xD031A9162D01088C, (char*)"mp_arresting")) {
                    invoke<Void>(0xEA47FE3719165B94, myPed, (char*)"mp_arresting", (char*)"idle", 8.0f, -8.0f, -1, 49, 0.0f, false, false, false);
                }
            }

            if (!invoke<BOOL>(0x997ABD671D25CA0B, myPed, false) && invoke<BOOL>(0x05661B80A8C9165F, myPed, (char*)"Malo_CopID")) {
                Player copPlr = invoke<int>(0xA06C969B02A97298, myPed, (char*)"Malo_CopID");
                Ped copPed = invoke<Ped>(0x43A66C31C68491C0, copPlr);
                if (invoke<BOOL>(0x7239B21A38F536BA, copPed)) {
                    Vector3 pPos = invoke<Vector3>(0x3FEF770D40960D5A, myPed, true);
                    Vector3 cPos = invoke<Vector3>(0x3FEF770D40960D5A, copPed, true);
                    float dist = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, cPos.x, cPos.y, cPos.z, true);
                    if (dist > 3.0f && dist < 35.0f) {
                        invoke<Void>(0x6A071245EB0D1882, myPed, copPed, -1, 2.0f, 1.5f, 1073741824, 0);
                    }
                }
            }
        } else if (cuffState == 0 && iAmCuffedByOther) {
            iAmCuffedByOther = false;
            invoke<Void>(0xDF1AF8B5D56542FA, myPed, false);
            invoke<Void>(0xED7F7EFE9FABF340, myPed, true);
            invoke<Void>(0xAAA34F8A7CB32098, myPed);
            ShowNotification("~g~Kalapchakat krayawa!");
        }
    }

    if (invoke<BOOL>(0x05661B80A8C9165F, myPed, (char*)"Malo_RobCash")) {
        int robbedCash = invoke<int>(0xA06C969B02A97298, myPed, (char*)"Malo_RobCash");
        if (robbedCash > 0) {
            invoke<BOOL>(0x0CE934334642B46A, myPed, (char*)"Malo_RobCash", 0);
            ModifyMyCash(-robbedCash);
            ShowNotification("~r~$" + std::to_string(robbedCash) + " Cash la to brdra!");
        }
    }

    if (invoke<BOOL>(0x05661B80A8C9165F, myPed, (char*)"Malo_RobWep")) {
        int robbedWep = invoke<int>(0xA06C969B02A97298, myPed, (char*)"Malo_RobWep");
        if (robbedWep != 0) {
            invoke<BOOL>(0x0CE934334642B46A, myPed, (char*)"Malo_RobWep", 0);
            invoke<Void>(0x14E56BC5B5DB6A19, myPed, (Hash)robbedWep, 0);
            invoke<Void>(0x4899CB088EDF59B8, myPed, (Hash)robbedWep);
            ShowNotification("~r~Chakekt la layan hawrekawa brdra!");
        }
    }

    if (invoke<BOOL>(0x05661B80A8C9165F, myPed, (char*)"Malo_VehAct")) {
        int vehAct = invoke<int>(0xA06C969B02A97298, myPed, (char*)"Malo_VehAct");
        if (vehAct == 1) {
            invoke<BOOL>(0x0CE934334642B46A, myPed, (char*)"Malo_VehAct", 0);
            int netVeh = invoke<int>(0xA06C969B02A97298, myPed, (char*)"Malo_VehID");
            Vehicle veh = invoke<Vehicle>(0x367B936610BA660C, netVeh);
            if (invoke<BOOL>(0x7239B21A38F536BA, veh)) {
                int seat = invoke<BOOL>(0x22AC59A870E6A669, veh, 2) ? 2 : (invoke<BOOL>(0x22AC59A870E6A669, veh, 1) ? 1 : 0);
                invoke<Void>(0xF75B0D629E1C063D, myPed, veh, seat);
            }
        } else if (vehAct == 2) {
            invoke<BOOL>(0x0CE934334642B46A, myPed, (char*)"Malo_VehAct", 0);
            if (invoke<BOOL>(0x997ABD671D25CA0B, myPed, false)) {
                Vehicle veh = invoke<Vehicle>(0x9A9112A0FE9A4713, myPed, false);
                invoke<Void>(0xD3DBCE61A490BE02, myPed, veh, 256);
            }
        }
    }
}
void DrawMenus() {
    float menuX = 0.16f;
    float menuY = 0.12f;
    float width = 0.32f;
    float headerHeight = 0.05f;
    float itemHeight = 0.035f;

    if (!inRobberyMenu) {
        invoke<Void>(0x3A618A217E5154F0, menuX, menuY, width, headerHeight, 150, 0, 0, 220);
        DrawMenuText("MENUY POLICE W DZIKRDN", menuX, menuY - 0.015f, 0.42f, 255, 255, 255, 255, true);
        for (int i = 0; i < mainOptions.size(); i++) {
            float currentY = menuY + headerHeight / 2 + itemHeight / 2 + (i * itemHeight);
            if (i == selectedIndex) {
                invoke<Void>(0x3A618A217E5154F0, menuX, currentY, width, itemHeight, 255, 255, 255, 230);
                DrawMenuText(mainOptions[i], menuX - (width / 2) + 0.01f, currentY - 0.012f, 0.34f, 0, 0, 0, 255, false);
            } else {
                invoke<Void>(0x3A618A217E5154F0, menuX, currentY, width, itemHeight, 0, 0, 0, 180);
                DrawMenuText(mainOptions[i], menuX - (width / 2) + 0.01f, currentY - 0.012f, 0.34f, 255, 255, 255, 255, false);
            }
        }
        float footerY = menuY + headerHeight / 2 + itemHeight / 2 + (mainOptions.size() * itemHeight);
        invoke<Void>(0x3A618A217E5154F0, menuX, footerY, width, 0.03f, 0, 0, 0, 220);
        DrawMenuText("[Up/Down] Jula | [A] Dagrtin | [X] Daxstn", menuX, footerY - 0.01f, 0.25f, 200, 200, 200, 255, true);
    } else {
        invoke<Void>(0x3A618A217E5154F0, menuX, menuY, width, headerHeight, 0, 110, 40, 220);
        DrawMenuText("SHTAKANI NAW GIRFANI", menuX, menuY - 0.015f, 0.42f, 255, 255, 255, 255, true);
        Ped playerPed = invoke<Ped>(0xD80958FC74E988A6);
        for (int i = 0; i < targetLoot.size(); i++) {
            float currentY = menuY + headerHeight / 2 + itemHeight / 2 + (i * itemHeight);
            std::string displayLabel = targetLoot[i].label;
            bool alreadyHasWeapon = (targetLoot[i].type == 1 && invoke<BOOL>(0x8DECB02F88F428BC, playerPed, targetLoot[i].weaponHash, false));
            if (targetLoot[i].taken) displayLabel += " [Brdra]";
            else if (alreadyHasWeapon) displayLabel += " [Peta]";

            if (i == selectedIndex) {
                invoke<Void>(0x3A618A217E5154F0, menuX, currentY, width, itemHeight, 255, 255, 255, 230);
                DrawMenuText(displayLabel, menuX - (width / 2) + 0.01f, currentY - 0.012f, 0.33f, 0, 0, 0, 255, false);
            } else {
                invoke<Void>(0x3A618A217E5154F0, menuX, currentY, width, itemHeight, 0, 0, 0, 180);
                int textColor = (targetLoot[i].taken || alreadyHasWeapon) ? 130 : 255;
                DrawMenuText(displayLabel, menuX - (width / 2) + 0.01f, currentY - 0.012f, 0.33f, textColor, textColor, textColor, 255, false);
            }
        }
        float footerY = menuY + headerHeight / 2 + itemHeight / 2 + (targetLoot.size() * itemHeight);
        invoke<Void>(0x3A618A217E5154F0, menuX, footerY, width, 0.03f, 0, 0, 0, 220);
        DrawMenuText("[Up/Down] Jula | [A] Brdn | [X] Garanawa", menuX, footerY - 0.01f, 0.25f, 200, 200, 200, 255, true);
    }
}

void ScriptMain() {
    while (true) {
        RegisterOnlineDecors();
        ProcessIncomingOnlineSync();

        if (IsKeyJustUp(0x52) && !menuOpen && !iAmCuffedByOther) {
            menuOpen = true;
            inRobberyMenu = false;
            selectedIndex = 0;
            invoke<Void>(0x67C540AA08E4A6F5, -1, (char*)"SELECT", (char*)"HUD_FRONTEND_DEFAULT_SOUNDSET", false);
        }
        if (isCuffed && (!invoke<BOOL>(0x7239B21A38F536BA, arrestedPed) || invoke<BOOL>(0x3317DEDB88C95038, arrestedPed, true))) {
            isCuffed = false;
            inRobberyMenu = false;
            targetIsPlayer = false;
            arrestedPed = 0;
            targetLoot.clear();
        }
        if (isCuffed && !targetIsPlayer && invoke<BOOL>(0x7239B21A38F536BA, arrestedPed)) {
            if (!invoke<BOOL>(0x997ABD671D25CA0B, arrestedPed, false)) {
                Ped playerPed = invoke<Ped>(0xD80958FC74E988A6);
                Vector3 pPos = invoke<Vector3>(0x3FEF770D40960D5A, playerPed, true);
                Vector3 tPos = invoke<Vector3>(0x3FEF770D40960D5A, arrestedPed, true);
                float dist = invoke<float>(0xF1B760881820C952, pPos.x, pPos.y, pPos.z, tPos.x, tPos.y, tPos.z, true);
                if (dist > 3.0f && dist < 30.0f) {
                    invoke<Void>(0x6A071245EB0D1882, arrestedPed, playerPed, -1, 2.0f, 1.5f, 1073741824, 0);
                }
            }
        }
        if (menuOpen) {
            invoke<Void>(0xFE99B66D079CF6BC, 0, 21, true);
            invoke<Void>(0xFE99B66D079CF6BC, 0, 22, true);
            invoke<Void>(0xFE99B66D079CF6BC, 0, 34, true);
            invoke<Void>(0xFE99B66D079CF6BC, 0, 73, true);
            invoke<Void>(0xFE99B66D079CF6BC, 0, 99, true);

            DrawMenus();
            int currentListSize = inRobberyMenu ? targetLoot.size() : mainOptions.size();

            if (IsKeyJustUp(VK_UP) || invoke<BOOL>(0x580417101DDB492F, 2, 172) || invoke<BOOL>(0x580417101DDB492F, 2, 188)) {
                selectedIndex--;
                if (selectedIndex < 0) selectedIndex = currentListSize - 1;
                invoke<Void>(0x67C540AA08E4A6F5, -1, (char*)"NAV_UP_DOWN", (char*)"HUD_FRONTEND_DEFAULT_SOUNDSET", false);
            }
            if (IsKeyJustUp(VK_DOWN) || invoke<BOOL>(0x580417101DDB492F, 2, 173) || invoke<BOOL>(0x580417101DDB492F, 2, 187)) {
                selectedIndex++;
                if (selectedIndex >= currentListSize) selectedIndex = 0;
                invoke<Void>(0x67C540AA08E4A6F5, -1, (char*)"NAV_UP_DOWN", (char*)"HUD_FRONTEND_DEFAULT_SOUNDSET", false);
            }
            if (IsKeyJustUp(0x41) || invoke<BOOL>(0x580417101DDB492F, 2, 201) || invoke<BOOL>(0x91AEF906BCA88877, 0, 21)) {
                invoke<Void>(0x67C540AA08E4A6F5, -1, (char*)"SELECT", (char*)"HUD_FRONTEND_DEFAULT_SOUNDSET", false);
                if (!inRobberyMenu) {
                    if (selectedIndex == 0) ToggleHandcuff();
                    else if (selectedIndex == 1) OpenRobberyList();
                    else if (selectedIndex == 2) PutInVehicle();
                    else if (selectedIndex == 3) TakeOutOfVehicle();
                } else {
                    TakeSelectedLoot(selectedIndex);
                }
            }
            if (IsKeyJustUp(0x58) || invoke<BOOL>(0x580417101DDB492F, 2, 202) || invoke<BOOL>(0x91AEF906BCA88877, 0, 22) || invoke<BOOL>(0x91AEF906BCA88877, 0, 99)) {
                invoke<Void>(0x67C540AA08E4A6F5, -1, (char*)"BACK", (char*)"HUD_FRONTEND_DEFAULT_SOUNDSET", false);
                if (inRobberyMenu) {
                    inRobberyMenu = false;
                    selectedIndex = 1;
                } else {
                    menuOpen = false;
                }
            }
        }
        WAIT(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        InitScriptHook();
        if (fnScriptRegister) fnScriptRegister(hInstance, ScriptMain);
        if (fnKeyboardHandlerRegister) fnKeyboardHandlerRegister(OnKeyboardMessage);
        break;
    case DLL_PROCESS_DETACH:
        if (fnScriptUnregister) fnScriptUnregister(hInstance);
        if (fnKeyboardHandlerUnregister) fnKeyboardHandlerUnregister(OnKeyboardMessage);
        break;
    }
    return TRUE;
}
