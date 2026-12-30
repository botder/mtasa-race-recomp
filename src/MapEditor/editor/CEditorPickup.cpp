#include "StdInc.h"

unsigned int CEditorPickup::m_uiVehicleChangeCount = 0;
unsigned int CEditorPickup::m_uiNitroCount = 0;
unsigned int CEditorPickup::m_uiRepairCount = 0;


CEditorPickup::CEditorPickup ( CClientManager* pManager, CPickupManager* pPickupManager, list < CEditorElement* >* pList, CPickup* pPickup )
{
    char szName [ 48 ];

    m_iType = ELEMENT_PICKUP;
    m_pManager = pManager;
    m_pPickupManager = pPickupManager;
    m_pList = pList;
    m_ulRespawnTime = 0;
    m_lHiddenUntil = 0;
    m_pPickup = pPickup;

    if ( pPickup )
    {
        switch ( pPickup->GetType () )
        {
            case PICKUP_VEHICLECHANGE:
            {
                if ( m_uiVehicleChangeCount == 0 )
                {
                    SetName ( "vehicle change pickup" );
                }
                else
                {
                    sprintf ( szName, "vehicle change pickup (%u)", m_uiVehicleChangeCount );
                    SetName ( szName );
                }

                m_uiVehicleChangeCount++;
                break;
            }

            case PICKUP_NITRO:
            {
                if ( m_uiNitroCount == 0 )
                {
                    SetName ( "nitro pickup" );
                }
                else
                {
                    sprintf ( szName, "nitro pickup (%u)", m_uiNitroCount );
                    SetName ( szName );
                }

                m_uiNitroCount++;
                break;
            }

            case PICKUP_REPAIR:
            {
                if ( m_uiRepairCount == 0 )
                {
                    SetName ( "repair pickup" );
                }
                else
                {
                    sprintf ( szName, "repair pickup (%u)", m_uiRepairCount );
                    SetName ( szName );
                }

                m_uiRepairCount++;
                break;
            }

        }
    }
}


CPickup* CEditorPickup::GetPickup ( void )
{
    return m_pPickup;
}


void CEditorPickup::SetPosition ( const CVector& vecPosition )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pPickup->SetPosition ( vecPosition );
}


bool CEditorPickup::IsVisible ( void )
{
    return m_pPickup->IsVisible ();
}


bool CEditorPickup::IsHit ( const CVector& vecPosition )
{
    return m_pPickup->IsHit ( vecPosition );
}


void CEditorPickup::Use ( void )
{
    m_pPickup->Use ( 0 );
}


unsigned long CEditorPickup::GetRespawnTime ( void )
{
    return m_ulRespawnTime;
}


void CEditorPickup::SetRespawnTime ( unsigned long ulRespawnTime )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_ulRespawnTime = ulRespawnTime;
}


long CEditorPickup::GetHiddenUntil ( void )
{
    return m_lHiddenUntil;
}


void CEditorPickup::SetHiddenUntil ( long lHiddenUntil )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_lHiddenUntil = lHiddenUntil;
}


void CEditorPickup::ResetNames ( void )
{
    m_uiVehicleChangeCount = 0;
    m_uiNitroCount = 0;
    m_uiRepairCount = 0;
}


bool CEditorPickup::LoadType ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "type", 0 );
    if ( pSubNode )
    {
        char szType [ 128 ];
        pSubNode->GetTagContent ( szType, 128 );

        if ( stricmp ( szType, "vehiclechange" ) == 0 )
        {
            m_pPickup = m_pPickupManager->AddVehicleChange ( 0, CVector () );
            return true;
        }
        else if ( stricmp ( szType, "nitro" ) == 0 )
        {
            m_pPickup = m_pPickupManager->AddNitro ( 0, CVector () );
            return true;
        }
        else if ( stricmp ( szType, "repair" ) == 0 )
        {
            m_pPickup = m_pPickupManager->AddRepair ( 0, CVector () );
            return true;
        }
    }

    return false;
}


bool CEditorPickup::LoadPosition ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "position", 0 );
    if ( pSubNode )
    {
        char szBuffer [ 128 ];
        pSubNode->GetTagContent ( szBuffer, 128 );

        char* szX = strtok ( szBuffer, " " );
        char* szY = strtok ( NULL, " " );
        char* szZ = strtok ( NULL, " " );
        char* szEnd = strtok ( NULL, " " );
        if ( szX && szY && szZ && !szEnd )
        {
            SetPosition ( CVector ( static_cast < float > ( atof ( szX ) ), static_cast < float > ( atof ( szY ) ), static_cast < float > ( atof ( szZ ) ) ) );
            return true;
        }

        return false;
    }

    return false;
}


bool CEditorPickup::LoadRespawnTime ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "respawn", 0 );
    if ( pSubNode )
    {
        unsigned int uiRespawnTime = 0;
        if ( pSubNode->GetTagContent ( uiRespawnTime ) )
        {
            SetRespawnTime ( uiRespawnTime );
        }
        else
        {
            return false;
        }
    }

    return true;
}


bool CEditorPickup::LoadData ( CXMLNode* pNode )
{
    switch ( m_pPickup->GetType () )
    {
        case PICKUP_VEHICLECHANGE:
        {
            CXMLNode* pSubNode = pNode->FindSubNode ( "vehicle", 0 );
            if ( pSubNode )
            {
                unsigned int uiVehicleID = 0;
                if ( pSubNode->GetTagContent ( uiVehicleID ) )
                {
                    static_cast < CVehicleChangePickup* > ( m_pPickup )->SetVehicle ( uiVehicleID );
                    return true;
                }
            }

            return false;
        }

        case PICKUP_NITRO:
        {
            return true;
        }

        case PICKUP_REPAIR:
        {
            return true;
        }
    }

    return true;
}


void CEditorPickup::SaveData ( CXMLNode* pNode )
{
    switch ( m_pPickup->GetType () )
    {
        case PICKUP_VEHICLECHANGE:
        {
            pNode->CreateSubNode ( "type" )->SetTagContent ( "vehiclechange" );

            unsigned int uiVehicleID = static_cast < CVehicleChangePickup* > ( m_pPickup )->GetVehicle ();
            pNode->CreateSubNode ( "vehicle" )->SetTagContent ( uiVehicleID );
            break;
        }

        case PICKUP_NITRO:
        {
            pNode->CreateSubNode ( "type" )->SetTagContent ( "nitro" );
            break;
        }

        case PICKUP_REPAIR:
        {
            pNode->CreateSubNode ( "type" )->SetTagContent ( "repair" );
            break;
        }
    }
}


bool CEditorPickup::Load ( CXMLNode* pNode )
{
    CXMLAttribute* pAttribute = pNode->GetAttributes ()->Find ( "name" );
    if ( pAttribute )
    {
        char szName [ 128 ];
        pAttribute->GetValue ( szName, 128 );
        SetName ( szName );
    }

    if ( m_pPickup )
    {
        delete m_pPickup;
        m_pPickup = NULL;
    }

    if ( !LoadType ( pNode ) )
    {
        return false;
    }

    if ( !LoadPosition ( pNode ) )
    {
        return false;
    }

    if ( !LoadRespawnTime ( pNode ) )
    {
        return false;
    }

    if ( !LoadData ( pNode ) )
    {
        return false;
    }

    return true;
}


void CEditorPickup::Save ( CXMLNode* pNode )
{
    if ( m_pPickup )
    {
        CXMLNode* pPickup = pNode->CreateSubNode ( "pickup" );
        if ( m_szName )
        {
            pPickup->GetAttributes ()->Create ( "name", m_szName );
        }

        CVector vecPosition;
        GetPosition ( vecPosition );
        pPickup->CreateSubNode ( "position" )->SetTagContentf ( "%f %f %f", vecPosition.fX, vecPosition.fY, vecPosition.fZ );

        unsigned int uiRespawnTime = GetRespawnTime ();
        if ( uiRespawnTime )
        {
            pPickup->CreateSubNode ( "respawn" )->SetTagContent ( uiRespawnTime );
        }

        SaveData ( pPickup );
    }
}


CEditorPickup::~CEditorPickup ( void )
{
    if ( m_pPickup )
    {
        delete m_pPickup;
    }

    m_pList->remove ( this );
}
