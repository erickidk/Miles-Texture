#include <windows.h>
#include "Player.h"

struct ObjectPlayer : EntityBase {
    // Variáveis estáticas do Player
};

// Ponteiros internos da RSDKv5 ModAPI do Sonic Origins
struct ModFunctionTable {
    void (*RegisterStateHook)(void (*state)(void), bool32 (*hook)(bool32 skippedState), bool32 priority);
    void (*RegisterObjectHook)(void **staticVars, const char *staticName);
    void (*RegisterObjectOverload)(uint16 classID, void (*update)(void), void (*lateUpdate)(void), void (*staticUpdate)(void), void (*draw)(void), void (*create)(void *), void (*stageLoad)(void), void (*editorDraw)(void), void (*editorLoad)(void), void (*serialize)(void));
    void (*Super)(uint16 classID, int32 callback, void *data);
    void *(*GetModInfo)(const char *id, void *info);
};

struct RSDKFunctionTable {
    void *(*GetEntity)(uint16 slot);
    int32 (*GetEntitySlot)(void *entity);
    int32 (*GetEntityCount)(uint16 classID, bool32 isActive);
    uint16 (*GetDrawListRef)(uint8 drawGroup, uint16 listPos);
    void *(*GetDrawListRefPtr)(uint8 drawGroup, uint16 listPos);
    void (*ResetEntity)(void *entity, uint16 classID, void *data);
    void (*ResetEntitySlot)(uint16 slot, uint16 classID, void *data);
    void *(*CreateEntity)(uint16 classID, void *data, int32 x, int32 y);
    void (*CopyEntity)(void *destEntity, void *srcEntity, bool32 clearSrcEntity);
    bool32 (*CheckOnScreen)(void *entity, Vector2 *range);
    bool32 (*CheckPosOnScreen)(Vector2 *position, Vector2 *range);
    void (*AddDrawListRef)(uint8 drawGroup, uint16 entitySlot);
    void (*SwapDrawListEntries)(uint8 drawGroup, uint16 slot1, uint16 slot2, uint16 count);
    void (*SetDrawGroupProperties)(uint8 drawGroup, bool32 sorted, void (*hook)(void));
    void (*SetScene)(const char *categoryName, const char *sceneName);
    void (*SetEngineState)(uint8 state);
    void (*ForceHardReset)(bool32 skipMenu);
    bool32 (*CheckValidState)(void);
    void (*RegisterGlobalVariable)(const char *name, void *value, int32 size);
    void *(*GetGlobalVariable)(const char *name);
    void (*RegisterStaticVariables)(void **varClass, const char *name, uint32 size);
    bool32 (*GetConfirmButtonFlip)(void);
    void (*ExitGame)(void);
    void (*LaunchManual)(void);
    void (*SetActiveMenu)(int32 menu);
    int32 (*GetVideoSetting)(int32 id);
    void (*SetVideoSetting)(int32 id, int32 value);
    void (*UpdateWindow)(void);
    bool32 (*CheckSceneFolder)(const char *folderName);
    void (*SetCurrentSceneFolder)(const char *folderName);
    uint16 (*FindObject)(const char *name);
    void (*ClearCameras)(void);
    void (*AddCamera)(Vector2 *targetPos, int32 offsetX, int32 offsetY, bool32 worldRelative);
    void (*GetSceneInfo)(void *info);
    // O campo atual da entidade sendo executada fica no SceneInfo
};

struct SceneInfo {
    EntityBase *entity;
    void *listData;
    void *listCategory;
    int32 timeCounter;
    int32 currentDrawGroup;
    int32 currentScreenID;
    uint16 listPos;
    uint16 entitySlot;
    uint16 createSlot;
    uint16 classCount;
    bool32 inEditor;
    bool32 effectGizmo;
    bool32 debugMode;
    bool32 useGlobalScripts;
    bool32 timeEnabled;
    uint8 activeCategory;
    uint8 categoryCount;
    uint8 state;
    uint8 filter;
    uint8 milliseconds;
    uint8 seconds;
    uint8 minutes;
};

#define SUPER_UPDATE 0

ObjectPlayer *Player = nullptr;
ModFunctionTable *Mod = nullptr;
SceneInfo *SceneInfoPtr = nullptr;

void Player_Update_Hook()
{
    EntityPlayer *self = (EntityPlayer *)SceneInfoPtr->entity;

    if (self && self->characterID == ID_TAILS) {
        // Exemplo: faz o Tails correr mais rápido ou voar infinito
        // self->abilityTimer = 480; // Mantém o tempo de voo sempre cheio!
    }

    if (Mod && Player) {
        Mod->Super(Player->classID, SUPER_UPDATE, nullptr);
    }
}

// Estrutura de inicialização passada pelo Mod Loader do Sonic Origins
struct ModInfo {
    const void *functionTable;
    const void *APITable;
    const void *gameInfo;
    const char *currentModID;
};

extern "C" __declspec(dllexport) void LinkModLogic(ModInfo *info)
{
    if (!info) return;
    Mod = (ModFunctionTable *)info->APITable;
    RSDKFunctionTable *RSDK = (RSDKFunctionTable *)info->functionTable;
    if (RSDK && RSDK->GetSceneInfo) {
        RSDK->GetSceneInfo(&SceneInfoPtr);
    }
    if (Mod) {
        Mod->RegisterObjectHook((void **)&Player, "Player");
        Mod->RegisterObjectOverload(Player ? Player->classID : 0, Player_Update_Hook, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    return TRUE;
}
