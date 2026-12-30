#include "StdInc.h"

void CClientManager::DoPulse ( void )
{
    if ( g_pGame->GetSystemState () == 9 )
    {
        m_pModelRequestManager->DoPulse ();
        m_pCamera->DoPulse ();
        m_pPlayerManager->DoPulse ();
        m_pRadarMarkerManager->DoPulse ();
        m_pVehicleManager->DoPulse ();
        m_pVote->DoPulse ();
        m_pTextDisplayManager->DoPulse ();

        CVector vecPosition;
        m_pCamera->GetPosition ( vecPosition );
        m_pStreamer->SetPosition ( vecPosition );
        m_pStreamer->DoPulse ();
        m_pObjectStreamer->SetPosition ( vecPosition );
        m_pObjectStreamer->DoPulse ();
        m_pVehicleStreamer->SetPosition ( vecPosition );
        m_pVehicleStreamer->DoPulse ();
    }
}


void CClientManager::InvalidateEntity ( CClientEntity* pEntity )
{
    if ( m_pCamera )
    {
        m_pCamera->InvalidateEntity ( pEntity );
    }
}


void CClientManager::RestoreEntity ( CClientEntity* pEntity )
{
    if ( m_pCamera )
    {
        m_pCamera->RestoreEntity ( pEntity );
    }
}


void CClientManager::UnreferenceEntity ( CClientEntity* pEntity )
{
    if ( m_pCamera )
    {
        m_pCamera->UnreferenceEntity ( pEntity );
    }

    if ( m_pRadarMarkerManager )
    {
        m_pRadarMarkerManager->DeleteByEntity ( pEntity );
    }
}


CClientManager::~CClientManager ( void )
{
    delete m_pCamera;
    m_pCamera = NULL;

    delete m_pCivilianManager;
    m_pCivilianManager = NULL;

    delete m_pVote;
    m_pVote = NULL;

    delete m_pVehicleManager;
    m_pVehicleManager = NULL;

    delete m_pTextDisplayManager;
    m_pTextDisplayManager = NULL;

    delete m_pRadarMarkerManager;
    m_pRadarMarkerManager = NULL;

    delete m_pPlayerManager;
    m_pPlayerManager = NULL;

    delete m_pPathManager;
    m_pPathManager = NULL;

    delete m_pUnknown24;
    m_pUnknown24 = NULL;

    delete m_pObjectManager;
    m_pObjectManager = NULL;

    delete m_pCheckpointManager;
    m_pCheckpointManager = NULL;

    delete m_pLists;
    m_pLists = NULL;

    delete m_pVehicleStreamer;
    m_pVehicleStreamer = NULL;

    delete m_pObjectStreamer;
    m_pObjectStreamer = NULL;

    delete m_pStreamer;
    m_pStreamer = NULL;

    delete m_pModelRequestManager;
    m_pModelRequestManager = NULL;
}


CClientManager::CClientManager ( void )
{
    CClientTime::InitializeTime ();

    m_pStreamer = new CClientStreamer ( 10000.0f, 75.0f, 32 );
    m_pObjectStreamer = new CClientStreamer ( 10000.0f, 200.0f, 250 );
    m_pVehicleStreamer = new CClientStreamer ( 10000.0f, 200.0f, 110 );
    m_pModelRequestManager = new CClientModelRequestManager;
    m_pLists = new SClientLists;
    m_pCheckpointManager = new CClientCheckpointManager ( this );
    m_pObjectManager = new CClientObjectManager ( this, m_pLists );
    m_pUnknown24 = new CClientUnknown24;
    m_pPathManager = new CClientPathManager ( this );
    m_pPlayerManager = new CClientPlayerManager ( this, m_pLists );
    m_pRadarMarkerManager = new CClientRadarMarkerManager ( m_pLists );
    m_pTextDisplayManager = new CClientTextDisplayManager;
    m_pUnknown48 = new CClientUnknown48;
    m_pVehicleManager = new CClientVehicleManager ( this, m_pLists );
    m_pVote = new CClientVote;
    m_pCivilianManager = new CClientCivilianManager ( this, m_pLists );
    m_pCamera = new CClientCamera ( this );
    m_pModelNames = NULL;
    m_pModelObjects = NULL;
}
