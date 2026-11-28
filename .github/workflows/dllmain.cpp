#include <windows.h>

// Suas outras includes e código aqui...


BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        MessageBoxA(NULL, "PlayerTails.dll carregada com sucesso!", "Teste Mod", MB_OK);
    }
    return TRUE;
}


#include <windows.h>
#include "Player.h"

struct ObjectPlayer : EntityBase {
};

struct ModFunctionTable {
    void (*RegisterGlobals)(const char *globalsPath, void **globals, uint32 size);
    void (*RegisterObject)(void **staticVars, void **modStaticVars, const char *name, uint32 entityClassSize, uint32 staticClassSize, uint32 modClassSize, void (*update)(), void (*lateUpdate)(), void (*staticUpdate)(), void (*draw)(), void (*create)(void *), void (*stageLoad)(), void (*editorLoad)(), void (*editorDraw)(), void (*serialize)(), void (*staticLoad)(void *), const char *inherited);
    void (*RegisterObjectSTD)(void);
    void (*RegisterObjectHook)(void **staticVars, const char *staticName);
    uint16 (*FindObject)(const char *name);
    void *(*GetGlobals)(void);
    void (*Super)(uint16 classID, int32 callback, void *data);
    void *(*LoadModInfo)(void);
    void *(*GetModPath)(void);
    int32 (*GetModCount)(void);
    void *(*GetModIDByIndex)(void);
    void *(*ForeachModID)(void);
    void (*AddModCallback)(int32 callbackID, void (*callback)(void *data));
};

struct RSDKFunctionTable {
    void *(*GetEntity)(uint16 slot);
    int32 (*GetEntitySlot)(void *entity);
    int32 (*GetEntityCount)(uint16 classID, bool32 isActive);
};

struct EngineInfo {
    RSDKFunctionTable *functionTable;
    ModFunctionTable *modTable;
    void *gameInfo;
    const char *currentModID;
};

#define MODCB_ONUPDATE 3

RSDKFunctionTable *RSDK = nullptr;
ModFunctionTable *Mod = nullptr;
ObjectPlayer *Player = nullptr;

// Roda a cada frame dentro da fase
void OnUpdateCallback(void *data)
{
    if (!RSDK || !Mod) return;

    uint16 playerClassID = Mod->FindObject("Player");
    if (playerClassID == 0 || playerClassID == 0xFFFF) return;

    // Verifica os slots dos jogadores (P1 e P2)
    for (uint16 slot = 0; slot < 4; ++slot) {
        EntityPlayer *player = (EntityPlayer *)RSDK->GetEntity(slot);
        if (player && player->classID == playerClassID) {
            if (player->characterID == ID_TAILS) {
                // Efeito ativo: Tails voa infinito sem nunca cansar!
                player->abilityTimer = 480;
            }
        }
    }
}

extern "C" __declspec(dllexport) void InitModAPI(void)
{
    if (Mod) {
        Mod->RegisterObjectHook((void **)&Player, "Player");
        Mod->AddModCallback(MODCB_ONUPDATE, OnUpdateCallback);
    }
}

extern "C" __declspec(dllexport) bool LinkGameLogicDLL(EngineInfo *info)
{
    if (!info) return false;
    RSDK = info->functionTable;
    Mod = info->modTable;
    InitModAPI();
    return true;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    return TRUE;
}
