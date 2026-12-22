#include <windows.h>
#include <MinHook.h>

static HHOOK (WINAPI *Real_SetWindowsHookExW)(
    int idHook, HOOKPROC lpfn, HINSTANCE hmod, DWORD tid) = nullptr;

HHOOK WINAPI Hooked_SetWindowsHookExW(
    int idHook, HOOKPROC lpfn, HINSTANCE hmod, DWORD tid) {
    if (idHook == WH_MOUSE_LL || idHook == WH_KEYBOARD_LL) {
        OutputDebugStringW(L"[Blocker] Blocked low-level hook.\n");
        SetLastError(ERROR_ACCESS_DENIED);
        return nullptr;
    }
    return Real_SetWindowsHookExW(idHook, lpfn, hmod, tid);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        if (MH_Initialize() != MH_OK) return FALSE;
        if (MH_CreateHook(
                GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetWindowsHookExW"),
                &Hooked_SetWindowsHookExW,
                reinterpret_cast<LPVOID*>(&Real_SetWindowsHookExW)) != MH_OK) return FALSE;
        if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK) return FALSE;
        break;
    case DLL_PROCESS_DETACH:
        MH_DisableHook(MH_ALL_HOOKS);
        MH_Uninitialize();
        break;
    }
    return TRUE;
}