#include <windows.h>
#include <iostream>
#include <string>
#include <tlhelp32.h>

DWORD GetProcessId(const std::wstring& name) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W e; e.dwSize = sizeof(e);
    if (Process32FirstW(snap, &e)) {
        do {
            if (_wcsicmp(e.szExeFile, name.c_str()) == 0) {
                CloseHandle(snap); return e.th32ProcessID;
            }
        } while (Process32NextW(snap, &e));
    }
    CloseHandle(snap); return 0;
}

bool InjectDLL(DWORD pid, const std::wstring& dll) {
    HANDLE h = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION |
        PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ, FALSE, pid);
    if (!h) return false;
    SIZE_T sz = (dll.length() + 1) * sizeof(wchar_t);
    LPVOID mem = VirtualAllocEx(h, nullptr, sz, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!mem) { CloseHandle(h); return false; }
    WriteProcessMemory(h, mem, dll.c_str(), sz, nullptr);
    LPVOID ll = reinterpret_cast<LPVOID>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW"));
    HANDLE t = CreateRemoteThread(h, nullptr, 0,
        reinterpret_cast<LPTHREAD_START_ROUTINE>(ll), mem, 0, nullptr);
    if (!t) { VirtualFreeEx(h, mem, 0, MEM_RELEASE); CloseHandle(h); return false; }
    WaitForSingleObject(t, INFINITE);
    DWORD code = 0; GetExitCodeThread(t, &code);
    CloseHandle(t); VirtualFreeEx(h, mem, 0, MEM_RELEASE); CloseHandle(h);
    return code != 0;
}

int wmain(int argc, wchar_t* argv[]) {
    if (argc != 3) { std::wcout << L"Usage: injector <proc> <dll>\n"; return 1; }
    DWORD pid = GetProcessId(argv[1]);
    if (!pid) { std::wcerr << L"Process not found\n"; return 1; }
    std::wcout << L"PID: " << pid << std::endl;
    return InjectDLL(pid, argv[2]) ? 0 : 1;
}