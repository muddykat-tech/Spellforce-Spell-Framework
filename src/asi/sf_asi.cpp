#include "sf_asi.h"
#include <cstdio>
#include <cstdint>

namespace ASI
{
/// allows rewriting code in a given memory region by overwriting permissions for that memory region
bool BeginRewrite(MemoryRegion &mem_region)
{
    return VirtualProtect((LPVOID)mem_region.memory_offset,
                          (SIZE_T)mem_region.memory_length, 0x40, // 0x40 - enable everything?
                          &mem_region.old_reg_perm);
}

/// ends rewriting by restoring old permissions in a given memory region
bool EndRewrite(MemoryRegion &mem_region)
{
    DWORD tmp_old_region_permission;
    bool b = VirtualProtect((LPVOID)mem_region.memory_offset,
                            (SIZE_T)mem_region.memory_length,
                            mem_region.old_reg_perm,
                            &tmp_old_region_permission) != 0;
    if (b)
        FlushInstructionCache((HANDLE)0xFFFFFFFF, 0, 0);
    return b;
}

unsigned int GAME_BASE;
int WINDOW_OFFSET;
unsigned int APPMAIN_OFFSET;
void SetGameBase()
{
    // Use the process image itself instead of relying on its filename in Wine.
    GAME_BASE = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(GetModuleHandleW(NULL)));
}

/// Initialize safely under Wine/Proton; thread notification suppression is optional.
bool Init(HMODULE lib_module)
{
    (void)lib_module;
    // The DLL has static TLS. Do not disable its thread notifications, nor fail
    // initialization merely because that optimization is unavailable.
    OutputDebugStringA("[SFSF][Proton build] Looking up main process module");
    ASI::SetGameBase();
    if (!GAME_BASE)
    {
        OutputDebugStringA("[SFSF][Proton build] Main process module lookup failed");
        return false;
    }
    char message[128];
    std::snprintf(message, sizeof(message), "[SFSF][Proton build] Main image base: 0x%08x", GAME_BASE);
    OutputDebugStringA(message);
    if (CheckSFVersion(SF_154))
    {
        WINDOW_OFFSET = 0x97CB5C;
        APPMAIN_OFFSET = 0x9644D0;
    }
    if (CheckSFVersion(SF_BETA))
    {
        WINDOW_OFFSET = 0x93A25C;
        APPMAIN_OFFSET = 0x9229A8;
    }
    return true;
}

/// Keep the original version signatures, but safely check memory instead of
/// dereferencing a potentially invalid pointer during DLL_PROCESS_ATTACH.
bool __stdcall CheckSFVersion(SF_Version sf_version)
{
    if (!GAME_BASE)
        return false;
    uintptr_t offset;
    uint32_t expected;
    switch (sf_version)
    {
        case SF_154: offset = 0xEFF8; expected = 75000; break;
        case SF_161: offset = 0x1E6EE6; expected = 10180; break;
        case SF_BETA: offset = 0x177e63; expected = 11213; break;
        default: return false;
    }
    uint32_t actual = 0;
    SIZE_T bytes_read = 0;
    if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<LPCVOID>(static_cast<uintptr_t>(GAME_BASE) + offset),
                           &actual, sizeof(actual), &bytes_read) || bytes_read != sizeof(actual))
    {
        OutputDebugStringA("[SFSF][Proton build] Unable to read version signature safely");
        return false;
    }
    char message[128];
    std::snprintf(message, sizeof(message), "[SFSF][Proton build] Version signature: expected %lu, actual %lu",
                  static_cast<unsigned long>(expected), static_cast<unsigned long>(actual));
    OutputDebugStringA(message);
    return actual == expected;
}
}
