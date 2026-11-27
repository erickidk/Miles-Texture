#include <windows.h>
#include "ModAPI.hpp" // ou "Game.hpp" (ele já puxa o ModAPI.hpp automaticamente)
#include "Player.h"

ObjectPlayer *Player = nullptr;

void Player_Update_Hook()
{
    RSDK_THIS(Player);

    if (self->characterID == ID_TAILS) {
        // Sua modificação no Tails vai aqui
    }

    Mod.Super(Player->classID, SUPER_UPDATE, nullptr);
}

extern "C" __declspec(dllexport) void InitModAPI(void)
{
    MOD_REGISTER_OBJECT_HOOK(Player);
    MOD_REGISTER_OBJ_OVERLOAD(Player, Player_Update_Hook, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    return TRUE;
}
