#include <cstring>

#include "metamod_api.h"

extern "C" int GetEntityAPI(DLL_FUNCTIONS *pFunctionTable, int interfaceVersion);
extern "C" int GetEntityAPI2(DLL_FUNCTIONS *pFunctionTable, int *interfaceVersion);
extern "C" int GetNewDLLFunctions(NEW_DLL_FUNCTIONS *pFunctionTable, int *interfaceVersion);

plugin_info_t Plugin_info;
META_FUNCTIONS gMetaFunctionTable;
meta_globals_t *gpMetaGlobals = nullptr;
gamedll_funcs_t *gpGamedllFuncs = nullptr;
mutil_funcs_t *gpMetaUtilFuncs = nullptr;

static char g_PluginIfVersion[] = META_INTERFACE_VERSION;
static char g_PluginName[] = "NeoTF";
static char g_PluginVersion[] = "1.1 rev 6";
static char g_PluginDate[] = __DATE__;
static char g_PluginAuthor[] = "BillDoor & NeoTF Maintainers";
static char g_PluginURL[] = "https://github.com/respiteJetfire/neotf";
static char g_PluginLogTag[] = "NEOTF";

static META_FUNCTIONS CreateFunctionTable()
{
    META_FUNCTIONS table{};
    table.pfnGetEntityAPI = GetEntityAPI;
    table.pfnGetEntityAPI_Post = nullptr;
    table.pfnGetEntityAPI2 = GetEntityAPI2;
    table.pfnGetEntityAPI2_Post = nullptr;
    table.pfnGetNewDLLFunctions = GetNewDLLFunctions;
    table.pfnGetNewDLLFunctions_Post = nullptr;
    table.pfnGetEngineFunctions = nullptr;
    table.pfnGetEngineFunctions_Post = nullptr;
    return table;
}

static plugin_info_t CreatePluginInfo()
{
    plugin_info_t info{};
    info.ifvers = g_PluginIfVersion;
    info.name = g_PluginName;
    info.version = g_PluginVersion;
    info.date = g_PluginDate;
    info.author = g_PluginAuthor;
    info.url = g_PluginURL;
    info.logtag = g_PluginLogTag;
    info.loadable = PT_STARTUP;
    info.unloadable = PT_ANYTIME;
    return info;
}

extern "C" void DLLEXPORT Meta_Init(void)
{
    Plugin_info = CreatePluginInfo();
    gMetaFunctionTable = CreateFunctionTable();
}

extern "C" int DLLEXPORT Meta_Query(char *interfaceVersion, plugin_info_t **plinfo, mutil_funcs_t *pMetaUtilFuncs)
{
    if (!plinfo)
    {
        return FALSE;
    }

    if (!Plugin_info.ifvers)
    {
        Plugin_info = CreatePluginInfo();
    }

    *plinfo = &Plugin_info;

    if (!interfaceVersion || std::strcmp(interfaceVersion, META_INTERFACE_VERSION) != 0)
    {
        return FALSE;
    }

    gpMetaUtilFuncs = pMetaUtilFuncs;

    return TRUE;
}

extern "C" int DLLEXPORT Meta_Attach(PLUG_LOADTIME now, META_FUNCTIONS *pFunctionTable, meta_globals_t *pMGlobals, gamedll_funcs_t *pGamedllFuncs)
{
    if (!pFunctionTable || !pMGlobals)
    {
        return FALSE;
    }

    if (now > Plugin_info.loadable)
    {
        return FALSE;
    }

    if (!Plugin_info.ifvers)
    {
        Plugin_info = CreatePluginInfo();
    }

    if (!gMetaFunctionTable.pfnGetEntityAPI)
    {
        gMetaFunctionTable = CreateFunctionTable();
    }

    gpMetaGlobals = pMGlobals;
    gpGamedllFuncs = pGamedllFuncs;

    std::memcpy(pFunctionTable, &gMetaFunctionTable, sizeof(META_FUNCTIONS));

    return TRUE;
}

extern "C" int DLLEXPORT Meta_Detach(PLUG_LOADTIME now, PL_UNLOAD_REASON reason)
{
    if (now > Plugin_info.unloadable)
    {
        return FALSE;
    }

    return TRUE;
}
