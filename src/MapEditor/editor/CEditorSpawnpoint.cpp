#include "StdInc.h"

unsigned int CEditorSpawnpoint::m_uiCount = 0;


CEditorSpawnpoint::CEditorSpawnpoint ( CClientManager* pManager, list < CEditorElement* >* pList, unsigned long ulVehicleID )
{
    m_iType = ELEMENT_SPAWNPOINT;
    m_pManager = pManager;
    m_pList = pList;

    m_pVehicle = m_pManager->GetVehicleManager ()->Create ( static_cast < unsigned short > ( ulVehicleID ), -1 );
    m_pVehicle->SetCollisionEnabled ( false );
    m_pVehicle->SetFrozen ( true );
    m_pVehicle->SetCanShootPetrolTank ( false );
    m_pVehicle->SetCanBeTargettedByHeatSeekingMissiles ( false );

    if ( m_uiCount == 0 )
    {
        SetName ( "spawnpoint" );
    }
    else
    {
        char szName [ 48 ];
        sprintf ( szName, "spawnpoint (%u)", m_uiCount );
        SetName ( szName );
    }

    m_uiCount++;
}


bool CEditorSpawnpoint::LoadPosition ( CXMLNode* pNode )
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


void CEditorSpawnpoint::GetRotation ( CVector& vecRotation )
{
    CVector vecTemp;
    m_pVehicle->GetRotationRadians ( vecTemp );
    vecRotation.fX = vecTemp.fZ;
}


void CEditorSpawnpoint::SetPosition ( const CVector& vecPosition )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pVehicle->SetPosition ( vecPosition );
}


void CEditorSpawnpoint::SetRotation ( const CVector& vecRotation )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );

    CVector vecTemp = vecRotation;
    vecTemp.fX = 0;
    vecTemp.fY = 0;
    vecTemp.fZ = vecRotation.fX;
    m_pVehicle->SetRotationRadians ( vecTemp );
}


int CEditorSpawnpoint::GetRotationDegrees ( void )
{
    CVector vecRotation;
    m_pVehicle->GetRotationDegrees ( vecRotation );
    return static_cast < int > ( vecRotation.fZ );
}


void CEditorSpawnpoint::SetRotationDegrees ( int iRotation )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pVehicle->SetRotationDegrees ( CVector ( 0, 0, static_cast < float > ( iRotation ) ) );
}


unsigned long CEditorSpawnpoint::GetVehicle ( void )
{
    return m_pVehicle->GetModel ();
}


void CEditorSpawnpoint::SetVehicle ( unsigned long ulVehicleID )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pVehicle->SetModel ( static_cast < unsigned short > ( ulVehicleID ), false );
}


void CEditorSpawnpoint::Save ( CXMLNode* pNode )
{
    CXMLNode* pSpawnpoint = pNode->CreateSubNode ( "spawnpoint" );
    if ( m_szName )
    {
        pSpawnpoint->GetAttributes ()->Create ( "name", m_szName );
    }

    CVector vecPosition;
    GetPosition ( vecPosition );
    pSpawnpoint->CreateSubNode ( "position" )->SetTagContentf ( "%f %f %f", vecPosition.fX, vecPosition.fY, vecPosition.fZ );

    pSpawnpoint->CreateSubNode ( "rotation" )->SetTagContent ( 360 - ( GetRotationDegrees () + 360 ) % 360 );

    unsigned short usVehicleID = static_cast < unsigned short > ( GetVehicle () );
    pSpawnpoint->CreateSubNode ( "vehicle" )->SetTagContent ( usVehicleID );
}


void CEditorSpawnpoint::ResetNames ( void )
{
    m_uiCount = 0;
}


bool CEditorSpawnpoint::LoadRotation ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "rotation", 0 );
    if ( pSubNode )
    {
        unsigned int uiRotation = 0;
        if ( pSubNode->GetTagContent ( uiRotation ) )
        {
            uiRotation %= 360;
            SetRotationDegrees ( 360 - uiRotation );
        }
        else
        {
            return false;
        }
    }

    return true;
}


bool CEditorSpawnpoint::LoadVehicle ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "vehicle", 0 );
    if ( pSubNode )
    {
        unsigned int uiVehicleID = 0;
        if ( pSubNode->GetTagContent ( uiVehicleID ) && CClientVehicleManager::IsValidModel ( uiVehicleID ) )
        {
            SetVehicle ( static_cast < unsigned short > ( uiVehicleID ) );
            return true;
        }
    }

    return false;
}


bool CEditorSpawnpoint::Load ( CXMLNode* pNode )
{
    CXMLAttribute* pAttribute = pNode->GetAttributes ()->Find ( "name" );
    if ( pAttribute )
    {
        char szName [ 128 ];
        pAttribute->GetValue ( szName, 128 );
        SetName ( szName );
    }

    if ( !LoadPosition ( pNode ) )
    {
        return false;
    }

    if ( !LoadRotation ( pNode ) )
    {
        return false;
    }

    if ( !LoadVehicle ( pNode ) )
    {
        return false;
    }

    return true;
}


CEditorSpawnpoint::~CEditorSpawnpoint ( void )
{
    if ( m_pVehicle )
    {
        delete m_pVehicle;
    }

    m_pList->remove ( this );
}
