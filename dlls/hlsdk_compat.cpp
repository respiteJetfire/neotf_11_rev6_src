#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "gamerules.h"
#include "decals.h"

// Minimal set of HLSDK globals and helpers needed by NeoTF
// These are intentionally lightweight to satisfy linking with the legacy SDK.

DLL_GLOBAL CGameRules* g_pGameRules = nullptr;
DLL_GLOBAL int g_Language = 0;
DLL_GLOBAL short g_sModelIndexBloodSpray = 0;
DLL_GLOBAL short g_sModelIndexBloodDrop = 0;
DLL_GLOBAL short g_sModelIndexBubbles = 0;

int gmsgShake = 0;

// This table mirrors the stock HLSDK entries and keeps decal lookups working.
DLL_DECALLIST gDecals[] = {
    { "{shot1", 0 },    // DECAL_GUNSHOT1
    { "{shot2", 0 },    // DECAL_GUNSHOT2
    { "{shot3", 0 },    // DECAL_GUNSHOT3
    { "{shot4", 0 },    // DECAL_GUNSHOT4
    { "{shot5", 0 },    // DECAL_GUNSHOT5
    { "{lambda01", 0 }, // DECAL_LAMBDA1
    { "{lambda02", 0 }, // DECAL_LAMBDA2
    { "{lambda03", 0 }, // DECAL_LAMBDA3
    { "{lambda04", 0 }, // DECAL_LAMBDA4
    { "{lambda05", 0 }, // DECAL_LAMBDA5
    { "{lambda06", 0 }, // DECAL_LAMBDA6
    { "{scorch1", 0 },  // DECAL_SCORCH1
    { "{scorch2", 0 },  // DECAL_SCORCH2
    { "{blood1", 0 },   // DECAL_BLOOD1
    { "{blood2", 0 },   // DECAL_BLOOD2
    { "{blood3", 0 },   // DECAL_BLOOD3
    { "{blood4", 0 },   // DECAL_BLOOD4
    { "{blood5", 0 },   // DECAL_BLOOD5
    { "{blood6", 0 },   // DECAL_BLOOD6
    { "{yblood1", 0 },  // DECAL_YBLOOD1
    { "{yblood2", 0 },  // DECAL_YBLOOD2
    { "{yblood3", 0 },  // DECAL_YBLOOD3
    { "{yblood4", 0 },  // DECAL_YBLOOD4
    { "{yblood5", 0 },  // DECAL_YBLOOD5
    { "{yblood6", 0 },  // DECAL_YBLOOD6
    { "{break1", 0 },   // DECAL_GLASSBREAK1
    { "{break2", 0 },   // DECAL_GLASSBREAK2
    { "{break3", 0 },   // DECAL_GLASSBREAK3
    { "{bigshot1", 0 }, // DECAL_BIGSHOT1
    { "{bigshot2", 0 }, // DECAL_BIGSHOT2
    { "{bigshot3", 0 }, // DECAL_BIGSHOT3
    { "{bigshot4", 0 }, // DECAL_BIGSHOT4
    { "{bigshot5", 0 }, // DECAL_BIGSHOT5
    { "{spit1", 0 },    // DECAL_SPIT1
    { "{spit2", 0 },    // DECAL_SPIT2
    { "{bproof1", 0 },  // DECAL_BPROOF1
    { "{gargstomp", 0 },// DECAL_GARGSTOMP1
    { "{smscorch1", 0 },// DECAL_SMALLSCORCH1
    { "{smscorch2", 0 },// DECAL_SMALLSCORCH2
    { "{smscorch3", 0 },// DECAL_SMALLSCORCH3
    { "{mommablob", 0 },// DECAL_MOMMABIRTH
    { "{mommablob", 0 } // DECAL_MOMMASPLAT
};

edict_t* EHANDLE::Get()
{
    if (m_pent && m_pent->serialnumber == m_serialnumber)
        return m_pent;
    return nullptr;
}

edict_t* EHANDLE::Set(edict_t* pent)
{
    m_pent = pent;
    if (pent)
        m_serialnumber = pent->serialnumber;
    return pent;
}

EHANDLE::operator CBaseEntity*()
{
    return static_cast<CBaseEntity*>(GET_PRIVATE(Get()));
}

CBaseEntity* EHANDLE::operator=(CBaseEntity* pEntity)
{
    if (pEntity)
    {
        m_pent = ENT(pEntity->pev);
        if (m_pent)
            m_serialnumber = m_pent->serialnumber;
    }
    else
    {
        m_pent = nullptr;
        m_serialnumber = 0;
    }
    return pEntity;
}

EHANDLE::operator int()
{
    return Get() != nullptr;
}

CBaseEntity* EHANDLE::operator->()
{
    return static_cast<CBaseEntity*>(GET_PRIVATE(Get()));
}

void CBaseEntity::UpdateOnRemove()
{
    // NeoTF only needs the hook to exist; the world graph bookkeeping is
    // handled by the base game and isn't required here.
}

int SENTENCEG_Lookup(const char* sample, char* sentencenum)
{
    // Fallback implementation: fail the lookup so the engine plays the raw sample.
    if (sentencenum)
        sentencenum[0] = '\0';
    return -1;
}
