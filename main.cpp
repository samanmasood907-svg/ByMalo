#include <windows.h>
#include <string>
#include <vector>
#include "inc\natives.h"
#include "inc\types.h"
#include "inc\enums.h"
#include "inc\main.h"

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

void ShowNotification(const std::string& text) {
    UI::_SET_NOTIFICATION_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text.c_str());
    UI::_DRAW_NOTIFICATION(false, false);
}

void DrawMenuText(const std::string& text, float x, float y, float scale, int r, int g, int b, int a, bool center = false) {
    UI::SET_TEXT_FONT(0);
    UI::SET_TEXT_PROPORTIONAL(1);
    UI::SET_TEXT_SCALE(scale, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_CENTRE(center);
    UI::_SET_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text.c_str());
    UI::_DRAW_TEXT(x, y);
}

void GivePlayerCash(int amount) {
    Ped playerPed = PLAYER::PLAYER_PED_ID();
    Hash playerModel = ENTITY::GET_ENTITY_MODEL(playerPed);
    Hash statName = GAMEPLAY::GET_HASH_KEY("SP0_TOTAL_CASH");

    if (playerModel == GAMEPLAY::GET_HASH_KEY("player_one")) {
        statName = GAMEPLAY::GET_HASH_KEY("SP1_TOTAL_CASH");
    } else if (playerModel == GAMEPLAY::GET_HASH_KEY("player_two")) {
        statName = GAMEPLAY::GET_HASH_KEY("SP2_TOTAL_CASH");
    }

    int currentCash = 0;
    STATS::STAT_GET_INT(statName, &currentCash, -1);
    STATS::STAT_SET_INT(statName, currentCash + amount, true);
}

Ped GetClosestPed(float maxDistance) {
    Ped playerPed = PLAYER::PLAYER_PED_ID();
    Vector3 playerPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);
    const int maxPeds = 100;
    Ped peds[maxPeds];
    int count = worldGetAllPeds(peds, maxPeds);
    Ped closestPed = 0;
    float closestDist = maxDistance;

    for (int i = 0; i < count; i++) {
        if (peds[i] != playerPed && !PED::IS_PED_DEAD_OR_DYING(peds[i], true) && PED::IS_PED_HUMAN(peds[i])) {
            Vector3 pedPos = ENTITY::GET_ENTITY_COORDS(peds[i], true);
            float dist = GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(playerPos.x, playerPos.y, playerPos.z, pedPos.x, pedPos.y, pedPos.z, true);
            if (dist < closestDist) {
                closestDist = dist;
                closestPed = peds[i];
            }
        }
    }
    return closestPed;
}
Vehicle GetClosestVehicle(float maxDistance) {
    Ped playerPed = PLAYER::PLAYER_PED_ID();
    Vector3 playerPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);
    const int maxVehs = 100;
    Vehicle vehs[maxVehs];
    int count = worldGetAllVehicles(vehs, maxVehs);
    Vehicle closestVeh = 0;
    float closestDist = maxDistance;

    for (int i = 0; i < count; i++) {
        Vector3 vehPos = ENTITY::GET_ENTITY_COORDS(vehs[i], true);
        float dist = GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(playerPos.x, playerPos.y, playerPos.z, vehPos.x, vehPos.y, vehPos.z, true);
        if (dist < closestDist) {
            closestDist = dist;
            closestVeh = vehs[i];
        }
    }
    return closestVeh;
}

void GenerateTargetLoot(Ped target) {
    targetLoot.clear();
    int targetCash = PED::GET_PED_MONEY(target);
    if (targetCash <= 0) {
        targetCash = (rand() % 450) + 50;
        PED::SET_PED_MONEY(target, targetCash);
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
        if (WEAPON::HAS_PED_GOT_WEAPON(target, w.second, false)) {
            int ammo = WEAPON::GET_AMMO_IN_PED_WEAPON(target, w.second);
            std::string labelText = std::to_string(itemNum++) + ". " + w.first;
            if (ammo > 0) labelText += " (" + std::to_string(ammo) + " Fishak)";
            targetLoot.push_back({labelText, 1, ammo, w.second, false});
        }
    }
}

void ToggleHandcuff() {
    if (!isCuffed) {
        Ped target = GetClosestPed(3.0f);
        if (target != 0 && ENTITY::DOES_ENTITY_EXIST(target)) {
            arrestedPed = target;
            isCuffed = true;
            GenerateTargetLoot(arrestedPed);

            AI::CLEAR_PED_TASKS_IMMEDIATELY(arrestedPed);
            PED::SET_ENABLE_HANDCUFFS(arrestedPed, true);
            PED::SET_PED_CAN_SWITCH_WEAPON(arrestedPed, false);
            WEAPON::SET_CURRENT_PED_WEAPON(arrestedPed, 0xA2719263, true);
            PED::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS(arrestedPed, true);

            STREAMING::REQUEST_ANIM_DICT("mp_arresting");
            int timeout = 0;
            while (!STREAMING::HAS_ANIM_DICT_LOADED("mp_arresting") && timeout < 500) {
                WAIT(10);
                timeout++;
            }
            AI::TASK_PLAY_ANIM(arrestedPed, "mp_arresting", "idle", 8.0f, -8.0f, -1, 49, 0.0f, false, false, false);
            ShowNotification("~b~Kasaka kalapcha kra! Esta datwanit dzi le bkayt.");
        } else {
            ShowNotification("~r~Hich kasik la nzikt niya!");
        }
    } else {
        if (ENTITY::DOES_ENTITY_EXIST(arrestedPed)) {
            PED::SET_ENABLE_HANDCUFFS(arrestedPed, false);
            PED::SET_PED_CAN_SWITCH_WEAPON(arrestedPed, true);
            PED::SET_BLOCKING_OF_NON_TEMPORARY_EVENTS(arrestedPed, false);
            AI::CLEAR_PED_TASKS_IMMEDIATELY(arrestedPed);
            ShowNotification("~g~Kalapchaka krayawa!");
        }
        isCuffed = false;
        inRobberyMenu = false;
        arrestedPed = 0;
        targetLoot.clear();
    }
}

void OpenRobberyList() {
    if (!isCuffed || !ENTITY::DOES_ENTITY_EXIST(arrestedPed)) {
        ShowNotification("~r~Sarata dabet kasaka kalapcha bkayt inja dzi le bkayt!");
        return;
    }
    Ped playerPed = PLAYER::PLAYER_PED_ID();
    Vector3 pPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);
    Vector3 tPos = ENTITY::GET_ENTITY_COORDS(arrestedPed, true);
    float dist = GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(pPos.x, pPos.y, pPos.z, tPos.x, tPos.y, tPos.z, true);
    if (dist > 3.5f) {
        ShowNotification("~r~Zor la kasaka durit, nzik bba bo pshknin!");
        return;
    }
    inRobberyMenu = true;
    selectedIndex = 0;
}

void TakeSelectedLoot(int index) {
    if (index < 0 || index >= targetLoot.size() || !ENTITY::DOES_ENTITY_EXIST(arrestedPed)) return;
    if (targetLoot[index].taken) {
        ShowNotification("~y~Am shtat peshtr brduwa!");
        return;
    }
    Ped playerPed = PLAYER::PLAYER_PED_ID();

    if (targetLoot[index].type == 0) {
        targetLoot[index].taken = true;
        int currentTargetCash = PED::GET_PED_MONEY(arrestedPed);
        int amountToTake = targetLoot[index].amount;
        int remainingCash = (currentTargetCash - amountToTake < 0) ? 0 : (currentTargetCash - amountToTake);
        PED::SET_PED_MONEY(arrestedPed, remainingCash);
        GivePlayerCash(amountToTake);
        ShowNotification("~g~$" + std::to_string(amountToTake) + " Cash zyad bu bo naw parakant!");
    } else if (targetLoot[index].type == 1) {
        Hash wHash = targetLoot[index].weaponHash;
        int ammoCount = targetLoot[index].amount;
        if (WEAPON::HAS_PED_GOT_WEAPON(playerPed, wHash, false)) {
            ShowNotification("~r~Am chakat peshtr peya, natwanit bibayt!");
            return;
        }
        targetLoot[index].taken = true;
        WEAPON::SET_PED_AMMO(arrestedPed, wHash, 0);
        WEAPON::REMOVE_WEAPON_FROM_PED(arrestedPed, wHash);
        WEAPON::GIVE_WEAPON_TO_PED(playerPed, wHash, ammoCount, false, true);
        ShowNotification("~g~Chak u (" + std::to_string(ammoCount) + ") fishak zyad bun bo naw ashyakant!");
    }
    if (PLAYER::GET_PLAYER_WANTED_LEVEL(PLAYER::PLAYER_ID()) < 1) {
        PLAYER::SET_PLAYER_WANTED_LEVEL(PLAYER::PLAYER_ID(), 1, false);
        PLAYER::SET_PLAYER_WANTED_LEVEL_NOW(PLAYER::PLAYER_ID(), false);
    }
}
void PutInVehicle() {
    if (isCuffed && ENTITY::DOES_ENTITY_EXIST(arrestedPed)) {
        Vehicle veh = GetClosestVehicle(6.0f);
        if (veh != 0 && ENTITY::DOES_ENTITY_EXIST(veh)) {
            int seatIndex = -2;
            if (VEHICLE::IS_VEHICLE_SEAT_FREE(veh, 2)) seatIndex = 2;
            else if (VEHICLE::IS_VEHICLE_SEAT_FREE(veh, 1)) seatIndex = 1;
            else if (VEHICLE::IS_VEHICLE_SEAT_FREE(veh, 0)) seatIndex = 0;

            if (seatIndex != -2) {
                AI::CLEAR_PED_TASKS_IMMEDIATELY(arrestedPed);
                PED::SET_PED_INTO_VEHICLE(arrestedPed, veh, seatIndex);
                ShowNotification("~g~Kasaka xraya naw sayara!");
            } else {
                ShowNotification("~r~Kushni batal la sayarakada niya!");
            }
        } else {
            ShowNotification("~r~Hich sayarayak la nzikt niya!");
        }
    } else {
        ShowNotification("~r~Sarata dabet kasik kalapcha bkayt!");
    }
}

void TakeOutOfVehicle() {
    if (isCuffed && ENTITY::DOES_ENTITY_EXIST(arrestedPed)) {
        if (PED::IS_PED_IN_ANY_VEHICLE(arrestedPed, false)) {
            Vehicle veh = PED::GET_VEHICLE_PED_IS_IN(arrestedPed, false);
            AI::TASK_LEAVE_VEHICLE(arrestedPed, veh, 256);
            WAIT(1500);
            AI::TASK_PLAY_ANIM(arrestedPed, "mp_arresting", "idle", 8.0f, -8.0f, -1, 49, 0.0f, false, false, false);
            ShowNotification("~y~Kasaka la sayara henraya darawa!");
        } else {
            ShowNotification("~r~Kasaka la naw sayarada niya!");
        }
    } else {
        ShowNotification("~r~Hich kasiki kalapchakraw niya!");
    }
}

void DrawMenus() {
    float menuX = 0.16f;
    float menuY = 0.12f;
    float width = 0.32f;
    float headerHeight = 0.05f;
    float itemHeight = 0.035f;

    if (!inRobberyMenu) {
        GRAPHICS::DRAW_RECT(menuX, menuY, width, headerHeight, 150, 0, 0, 220);
        DrawMenuText("MENUY POLICE W DZIKRDN", menuX, menuY - 0.015f, 0.42f, 255, 255, 255, 255, true);
        for (int i = 0; i < mainOptions.size(); i++) {
            float currentY = menuY + headerHeight / 2 + itemHeight / 2 + (i * itemHeight);
            if (i == selectedIndex) {
                GRAPHICS::DRAW_RECT(menuX, currentY, width, itemHeight, 255, 255, 255, 230);
                DrawMenuText(mainOptions[i], menuX - (width / 2) + 0.01f, currentY - 0.012f, 0.34f, 0, 0, 0, 255, false);
            } else {
                GRAPHICS::DRAW_RECT(menuX, currentY, width, itemHeight, 0, 0, 0, 180);
                DrawMenuText(mainOptions[i], menuX - (width / 2) + 0.01f, currentY - 0.012f, 0.34f, 255, 255, 255, 255, false);
            }
        }
        float footerY = menuY + headerHeight / 2 + itemHeight / 2 + (mainOptions.size() * itemHeight);
        GRAPHICS::DRAW_RECT(menuX, footerY, width, 0.03f, 0, 0, 0, 220);
        DrawMenuText("[Up/Down] Jula | [A] Dagrtin | [X] Daxstn", menuX, footerY - 0.01f, 0.25f, 200, 200, 200, 255, true);
    } else {
        GRAPHICS::DRAW_RECT(menuX, menuY, width, headerHeight, 0, 110, 40, 220);
        DrawMenuText("SHTAKANI NAW GIRFANI", menuX, menuY - 0.015f, 0.42f, 255, 255, 255, 255, true);
        Ped playerPed = PLAYER::PLAYER_PED_ID();
        for (int i = 0; i < targetLoot.size(); i++) {
            float currentY = menuY + headerHeight / 2 + itemHeight / 2 + (i * itemHeight);
            std::string displayLabel = targetLoot[i].label;
            bool alreadyHasWeapon = (targetLoot[i].type == 1 && WEAPON::HAS_PED_GOT_WEAPON(playerPed, targetLoot[i].weaponHash, false));
            if (targetLoot[i].taken) displayLabel += " [Brdra]";
            else if (alreadyHasWeapon) displayLabel += " [Peta]";

            if (i == selectedIndex) {
                GRAPHICS::DRAW_RECT(menuX, currentY, width, itemHeight, 255, 255, 255, 230);
                DrawMenuText(displayLabel, menuX - (width / 2) + 0.01f, currentY - 0.012f, 0.33f, 0, 0, 0, 255, false);
            } else {
                GRAPHICS::DRAW_RECT(menuX, currentY, width, itemHeight, 0, 0, 0, 180);
                int textColor = (targetLoot[i].taken || alreadyHasWeapon) ? 130 : 255;
                DrawMenuText(displayLabel, menuX - (width / 2) + 0.01f, currentY - 0.012f, 0.33f, textColor, textColor, textColor, 255, false);
            }
        }
        float footerY = menuY + headerHeight / 2 + itemHeight / 2 + (targetLoot.size() * itemHeight);
        GRAPHICS::DRAW_RECT(menuX, footerY, width, 0.03f, 0, 0, 0, 220);
        DrawMenuText("[Up/Down] Jula | [A] Brdn | [X] Garanawa", menuX, footerY - 0.01f, 0.25f, 200, 200, 200, 255, true);
    }
}

void ScriptMain() {
    while (true) {
        if (IsKeyJustUp(0x52) && !menuOpen) {
            menuOpen = true;
            inRobberyMenu = false;
            selectedIndex = 0;
            AUDIO::PLAY_SOUND_FRONTEND(-1, "SELECT", "HUD_FRONTEND_DEFAULT_SOUNDSET", false);
        }
        if (isCuffed && (!ENTITY::DOES_ENTITY_EXIST(arrestedPed) || PED::IS_PED_DEAD_OR_DYING(arrestedPed, true))) {
            isCuffed = false;
            inRobberyMenu = false;
            arrestedPed = 0;
            targetLoot.clear();
        }
        if (isCuffed && ENTITY::DOES_ENTITY_EXIST(arrestedPed)) {
            if (!PED::IS_PED_IN_ANY_VEHICLE(arrestedPed, false)) {
                Ped playerPed = PLAYER::PLAYER_PED_ID();
                Vector3 pPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);
                Vector3 tPos = ENTITY::GET_ENTITY_COORDS(arrestedPed, true);
                float dist = GAMEPLAY::GET_DISTANCE_BETWEEN_COORDS(pPos.x, pPos.y, pPos.z, tPos.x, tPos.y, tPos.z, true);
                if (dist > 3.0f && dist < 30.0f) {
                    AI::TASK_GO_TO_ENTITY(arrestedPed, playerPed, -1, 2.0f, 1.5f, 1073741824, 0);
                }
            }
        }
        if (menuOpen) {
            CONTROLS::DISABLE_CONTROL_ACTION(0, 34, true);
            CONTROLS::DISABLE_CONTROL_ACTION(0, 73, true);
            DrawMenus();
            int currentListSize = inRobberyMenu ? targetLoot.size() : mainOptions.size();

            if (IsKeyJustUp(VK_UP) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 172)) {
                selectedIndex--;
                if (selectedIndex < 0) selectedIndex = currentListSize - 1;
                AUDIO::PLAY_SOUND_FRONTEND(-1, "NAV_UP_DOWN", "HUD_FRONTEND_DEFAULT_SOUNDSET", false);
            }
            if (IsKeyJustUp(VK_DOWN) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 173)) {
                selectedIndex++;
                if (selectedIndex >= currentListSize) selectedIndex = 0;
                AUDIO::PLAY_SOUND_FRONTEND(-1, "NAV_UP_DOWN", "HUD_FRONTEND_DEFAULT_SOUNDSET", false);
            }
            if (IsKeyJustUp(0x41) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 201)) {
                AUDIO::PLAY_SOUND_FRONTEND(-1, "SELECT", "HUD_FRONTEND_DEFAULT_SOUNDSET", false);
                if (!inRobberyMenu) {
                    if (selectedIndex == 0) ToggleHandcuff();
                    else if (selectedIndex == 1) OpenRobberyList();
                    else if (selectedIndex == 2) PutInVehicle();
                    else if (selectedIndex == 3) TakeOutOfVehicle();
                } else {
                    TakeSelectedLoot(selectedIndex);
                }
            }
            if (IsKeyJustUp(0x58) || CONTROLS::IS_CONTROL_JUST_PRESSED(2, 202)) {
                AUDIO::PLAY_SOUND_FRONTEND(-1, "BACK", "HUD_FRONTEND_DEFAULT_SOUNDSET", false);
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
        scriptRegister(hInstance, ScriptMain);
        keyboardHandlerRegister(OnKeyboardMessage);
        break;
    case DLL_PROCESS_DETACH:
        scriptUnregister(hInstance);
        keyboardHandlerUnregister(OnKeyboardMessage);
        break;
    }
    return TRUE;
}
