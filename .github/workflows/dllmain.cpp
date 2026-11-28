#include <windows.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

static fs::path g_ModDataPath;

using LoadFile_t = bool(__fastcall*)(void* info, const char* filename, uint8_t flags);
static LoadFile_t oLoadFile = nullptr;
static uint8_t g_OriginalBytes[14] = { 0 };
static void* g_TargetFunc = nullptr;

bool __fastcall hkLoadFile(void* info, const char* filename, uint8_t flags);

void PatchBytes(void* dst, const void* src, size_t size) {
    DWORD oldProtect;
    VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    std::memcpy(dst, src, size);
    VirtualProtect(dst, size, oldProtect, &oldProtect);
}

void EnableHook() {
    uint8_t jmp[14] = { 0xFF, 0x25, 0x00, 0x00, 0x00, 0x00, 0, 0, 0, 0, 0, 0, 0, 0 };
    uintptr_t addr = reinterpret_cast<uintptr_t>(&hkLoadFile);
    std::memcpy(&jmp[6], &addr, sizeof(addr));
    PatchBytes(g_TargetFunc, jmp, 14);
}

bool __fastcall hkLoadFile(void* info, const char* filename, uint8_t flags) {
    bool res = false;

    if (filename && !g_ModDataPath.empty()) {
        std::string relPath(filename);
        for (char& c : relPath) {
            if (c == '\\') c = '/';
        }

        if (relPath.rfind("Data/", 0) == 0 || relPath.rfind("data/", 0) == 0) {
            relPath = relPath.substr(5);
        }

        fs::path customFile = g_ModDataPath / relPath;
        if (fs::exists(customFile)) {
            PatchBytes(g_TargetFunc, g_OriginalBytes, 14);
            res = oLoadFile(info, customFile.string().c_str(), 0);
            EnableHook();
            return res;
        }
    }

    PatchBytes(g_TargetFunc, g_OriginalBytes, 14);
    res = oLoadFile(info, filename, flags);
    EnableHook();
    return res;
}

void* FindPattern(const uint8_t* pattern, const char* mask) {
    HMODULE hModule = GetModuleHandleA(nullptr);
    if (!hModule) return nullptr;

    auto dosHeader = reinterpret_cast<PIMAGE_DOS_HEADER>(hModule);
    auto ntHeaders = reinterpret_cast<PIMAGE_NT_HEADERS>(reinterpret_cast<uint8_t*>(hModule) + dosHeader->e_lfanew);
    uint8_t* base = reinterpret_cast<uint8_t*>(hModule);
    size_t size = ntHeaders->OptionalHeader.SizeOfImage;
    size_t maskLen = std::strlen(mask);

    for (size_t i = 0; i < size - maskLen; ++i) {
        bool found = true;
        for (size_t j = 0; j < maskLen; ++j) {
            if (mask[j] != '?' && pattern[j] != base[i + j]) {
                found = false;
                break;
            }
        }
        if (found) return &base[i];
    }
    return nullptr;
}

DWORD WINAPI InitThread(LPVOID lpParam) {
    HMODULE hSelf = static_cast<HMODULE>(lpParam);

    wchar_t dllPath[MAX_PATH];
    if (GetModuleFileNameW(hSelf, dllPath, MAX_PATH)) {
        g_ModDataPath = fs::path(dllPath).parent_path() / L"Data";
    }

    const uint8_t sig[] = {
        0x48, 0x89, 0x5C, 0x24, 0x08,
        0x48, 0x89, 0x74, 0x24, 0x10,
        0x57,
        0x48, 0x83, 0xEC, 0x30,
        0x41, 0x0F, 0xB6, 0xF8,
        0x48, 0x8B, 0xFA
    };
    const char* mask = "xxxxxxxxxxxxxxxxxxxxxx";

    for (int attempt = 0; attempt < 20; ++attempt) {
        g_TargetFunc = FindPattern(sig, mask);
        if (g_TargetFunc) break;
        Sleep(500);
    }

    if (g_TargetFunc) {
        oLoadFile = reinterpret_cast<LoadFile_t>(g_TargetFunc);
        std::memcpy(g_OriginalBytes, g_TargetFunc, 14);
        EnableHook();
    }

    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, InitThread, hModule, 0, nullptr);
    }
    return TRUE;
}
