#include <windows.h>
#include <cstdint>
#include <cstring>
#include <string>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

static fs::path g_ModFolder;
static fs::path g_ModDataPath;

void WriteLog(const std::string& msg) {
    if (g_ModFolder.empty()) return;
    std::ofstream logFile(g_ModFolder / "debug_mod.txt", std::ios::app);
    if (logFile.is_open()) {
        logFile << msg << "\n";
    }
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
        g_ModFolder = fs::path(dllPath).parent_path();
        g_ModDataPath = g_ModFolder / L"Data";
    }

    WriteLog("DLL iniciada. Pasta Data esperada: " + g_ModDataPath.string());
    WriteLog(fs::exists(g_ModDataPath) ? "Pasta Data ENCONTRADA!" : "ERRO: Pasta Data NAO existe nesse caminho!");

    // Testa assinaturas comuns da RSDKv5U LoadFile no Sonic Origins 2.0.2
    const uint8_t sig1[] = { 0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x74, 0x24, 0x10, 0x57, 0x48, 0x83, 0xEC, 0x30, 0x41, 0x0F, 0xB6, 0xF8 };
    const uint8_t sig2[] = { 0x40, 0x53, 0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x81, 0xEC };

    void* addr1 = FindPattern(sig1, "xxxxxxxxxxxxxxxxxxx");
    void* addr2 = FindPattern(sig2, "xxxxxxxxxxxxxxxx");

    WriteLog(addr1 ? "Sig1 encontrada!" : "Sig1 NAO encontrada.");
    WriteLog(addr2 ? "Sig2 encontrada!" : "Sig2 NAO encontrada.");

    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, InitThread, hModule, 0, nullptr);
    }
    return TRUE;
}
