#ifndef __CClientManager_H
#define __CClientManager_H

struct SClientLists
{
    SClientLists ( void )
    {
        pObjects = NULL;
        pPlayers = NULL;
        pVehicles = NULL;
        pCivilians = NULL;
    }

    list < CClientObject* >* pObjects;
    list < CClientPlayer* >* pPlayers;
    list < CClientVehicle* >* pVehicles;
    list < CClientCivilian* >* pCivilians;
};

// Nothing in the binary shows what these two were for
class CClientUnknown24
{
public:
    CClientUnknown24 ( void ) {};
    ~CClientUnknown24 ( void ) {};
};


class CClientUnknown48
{
public:
    CClientUnknown48 ( void );

private:
    list < CClientEntity* > m_List;
};

class CClientManager
{
public:
    CClientManager ( void );
    ~CClientManager ( void );

    void DoPulse ( void );

    void InvalidateEntity ( CClientEntity* pEntity );
    void RestoreEntity ( CClientEntity* pEntity );
    void UnreferenceEntity ( CClientEntity* pEntity );

    void SetModelNames ( void* pModelNames ) { m_pModelNames = (CClientModelNames*) pModelNames; }
    void SetModelObjects ( void* pModelObjects ) { m_pModelObjects = (CClientModelObjects*) pModelObjects; }
    SClientLists* GetLists ( void ) { return m_pLists; }
    CClientModelNames* GetModelNames ( void ) { return m_pModelNames; }
    CClientModelObjects* GetModelObjects ( void ) { return m_pModelObjects; }
    CClientCamera* GetCamera ( void ) { return m_pCamera; }
    CClientCheckpointManager* GetCheckpointManager ( void ) { return m_pCheckpointManager; }
    CClientStreamer* GetStreamer ( void ) { return m_pStreamer; }
    CClientModelRequestManager* GetModelRequestManager ( void ) { return m_pModelRequestManager; }
    CClientObjectManager* GetObjectManager ( void ) { return m_pObjectManager; }
    CClientPlayerManager* GetPlayerManager ( void ) { return m_pPlayerManager; }
    CClientRadarMarkerManager* GetRadarMarkerManager ( void ) { return m_pRadarMarkerManager; }
    CClientStreamer* GetObjectStreamer ( void ) { return m_pObjectStreamer; }
    CClientTextDisplayManager* GetTextDisplayManager ( void ) { return m_pTextDisplayManager; }
    CClientVehicleManager* GetVehicleManager ( void ) { return m_pVehicleManager; }
    CClientStreamer* GetVehicleStreamer ( void ) { return m_pVehicleStreamer; }
    CClientVote* GetVote ( void ) { return m_pVote; }

private:
    CClientModelNames* m_pModelNames;
    CClientModelObjects* m_pModelObjects;
    SClientLists* m_pLists;
    CClientCamera* m_pCamera;
    CClientCheckpointManager* m_pCheckpointManager;
    CClientStreamer* m_pStreamer;
    CClientCivilianManager* m_pCivilianManager;
    CClientModelRequestManager* m_pModelRequestManager;
    CClientObjectManager* m_pObjectManager;
    CClientUnknown24* m_pUnknown24;
    CClientPathManager* m_pPathManager;
    CClientPlayerManager* m_pPlayerManager;
    CClientRadarMarkerManager* m_pRadarMarkerManager;
    CClientStreamer* m_pObjectStreamer;
    CClientTextDisplayManager* m_pTextDisplayManager;
    CClientVehicleManager* m_pVehicleManager;
    CClientStreamer* m_pVehicleStreamer;
    CClientVote* m_pVote;
    CClientUnknown48* m_pUnknown48;
};

#endif
