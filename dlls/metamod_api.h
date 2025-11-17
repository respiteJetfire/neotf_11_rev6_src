#pragma once

#include "extdll.h"
#include "dll.h"

// Minimal Metamod API definitions needed to compile NeoTF as a Metamod plugin.
// Based on the Metamod SDK (https://github.com/Bots-United/metamod-p).

#define META_INTERFACE_VERSION "5:13"

typedef enum
{
    PT_NEVER = 0,
    PT_STARTUP,
    PT_CHANGELEVEL,
    PT_ANYTIME,
    PT_ANYPAUSE
} PLUG_LOADTIME;

typedef enum
{
    PNL_NULL = 0,
    PNL_INI_DELETED,
    PNL_FILE_NEWER,
    PNL_COMMAND,
    PNL_CMD_FORCED,
    PNL_DELAYED,
    PNL_PLUGIN,
    PNL_PLG_FORCED,
    PNL_RELOAD
} PL_UNLOAD_REASON;

typedef enum
{
    MRES_UNSET = 0,
    MRES_IGNORED,
    MRES_HANDLED,
    MRES_OVERRIDE,
    MRES_SUPERCEDE
} META_RES;

struct meta_globals_s
{
    META_RES mres;
    META_RES prev_mres;
    META_RES status;
    void *orig_ret;
    void *override_ret;
};

typedef struct meta_globals_s meta_globals_t;

struct mutil_funcs_s;
typedef struct mutil_funcs_s mutil_funcs_t;

struct gamedll_funcs_s
{
    DLL_FUNCTIONS *dllapi_table;
    NEW_DLL_FUNCTIONS *newapi_table;
};

typedef struct gamedll_funcs_s gamedll_funcs_t;

typedef int (*GETENGINEFUNCTIONS_FN)(enginefuncs_t *, int *);

typedef int (*GETENTITYAPI_FN)(DLL_FUNCTIONS *, int);
typedef int (*GETENTITYAPI2_FN)(DLL_FUNCTIONS *, int *);
typedef int (*GETNEWDLLFUNCTIONS_FN)(NEW_DLL_FUNCTIONS *, int *);

typedef struct
{
    GETENTITYAPI_FN pfnGetEntityAPI;
    GETENTITYAPI_FN pfnGetEntityAPI_Post;
    GETENTITYAPI2_FN pfnGetEntityAPI2;
    GETENTITYAPI2_FN pfnGetEntityAPI2_Post;
    GETNEWDLLFUNCTIONS_FN pfnGetNewDLLFunctions;
    GETNEWDLLFUNCTIONS_FN pfnGetNewDLLFunctions_Post;
    GETENGINEFUNCTIONS_FN pfnGetEngineFunctions;
    GETENGINEFUNCTIONS_FN pfnGetEngineFunctions_Post;
} META_FUNCTIONS;

typedef struct
{
    char *ifvers;
    char *name;
    char *version;
    char *date;
    char *author;
    char *url;
    char *logtag;
    PLUG_LOADTIME loadable;
    PLUG_LOADTIME unloadable;
} plugin_info_t;

extern plugin_info_t Plugin_info;
extern META_FUNCTIONS gMetaFunctionTable;
extern meta_globals_t *gpMetaGlobals;
extern gamedll_funcs_t *gpGamedllFuncs;
extern mutil_funcs_t *gpMetaUtilFuncs;
