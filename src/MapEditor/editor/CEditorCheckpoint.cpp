#include "StdInc.h"

unsigned int CEditorCheckpoint::m_uiCount = 0;


CEditorCheckpoint::CEditorCheckpoint ( CClientManager* pManager, CEditorData* pData )
{
    m_iType = ELEMENT_CHECKPOINT;
    m_pManager = pManager;
    m_pData = pData;
    m_pPrevious = NULL;
    m_pNext = NULL;
    m_bMarkerVisible = false;
    m_usVehicleID = 0;

    m_pCheckpoint = m_pManager->GetCheckpointManager ()->Create ( 0, -1 );
    m_pMarker = m_pManager->GetRadarMarkerManager ()->Create ( -1 );
    m_pMarker->AttachTo ( m_pCheckpoint );
    m_pMarker->SetColor ( 0, 0, 255, 255 );
    m_pMarker->SetVisible ( m_bMarkerVisible );
    m_pCheckpoint->SetIcon ( true );

    if ( m_uiCount == 0 )
    {
        SetName ( "checkpoint" );
    }
    else
    {
        char szName [ 48 ];
        sprintf ( szName, "checkpoint (%u)", m_uiCount );
        SetName ( szName );
    }

    m_uiCount++;
}


CEditorCheckpoint::~CEditorCheckpoint ( void )
{
    m_pData->Remove ( this );

    if ( m_pMarker )
    {
        delete m_pMarker;
    }

    if ( m_pCheckpoint )
    {
        delete m_pCheckpoint;
    }
}


bool CEditorCheckpoint::IsVisible ( void )
{
    return m_pCheckpoint->IsVisible ();
}


void CEditorCheckpoint::SetVisible ( bool bVisible )
{
    m_pCheckpoint->SetVisible ( bVisible );
    if ( bVisible )
    {
        m_pMarker->SetVisible ( m_bMarkerVisible );
    }
    else
    {
        m_pMarker->SetVisible ( false );
    }
}


void CEditorCheckpoint::SetMarkerVisible ( bool bVisible )
{
    if ( m_pCheckpoint->IsVisible () )
    {
        m_pMarker->SetVisible ( bVisible );
    }

    m_bMarkerVisible = bVisible;
}


unsigned long CEditorCheckpoint::GetCheckpointType ( void )
{
    return m_pCheckpoint->GetCheckpointType ();
}


void CEditorCheckpoint::SetCheckpointType ( unsigned long ulType )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pCheckpoint->SetCheckpointType ( ulType );
}


unsigned short CEditorCheckpoint::GetVehicle ( void )
{
    return m_usVehicleID;
}


void CEditorCheckpoint::SetVehicle ( unsigned short usVehicleID )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_usVehicleID = usVehicleID;
}


float CEditorCheckpoint::GetSize ( void )
{
    return m_pCheckpoint->GetSize ();
}


void CEditorCheckpoint::SetSize ( float fSize )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pCheckpoint->SetSize ( fSize );
}


void CEditorCheckpoint::GetColor ( unsigned char& ucRed, unsigned char& ucGreen, unsigned char& ucBlue )
{
    unsigned char ucAlpha;
    m_pCheckpoint->GetColor ( ucRed, ucGreen, ucBlue, ucAlpha );
}


void CEditorCheckpoint::SetColor ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pCheckpoint->SetColor ( ucRed, ucGreen, ucBlue, 255 );
    m_pMarker->SetColor ( ucRed, ucGreen, ucBlue, 255 );
}


void CEditorCheckpoint::SetIcon ( bool bIcon )
{
    m_pCheckpoint->SetIcon ( bIcon );
}


CEditorCheckpoint* CEditorCheckpoint::GetNext ( void )
{
    return m_pNext;
}


void CEditorCheckpoint::SetNext ( CEditorCheckpoint* pNext )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );

    CVector vecPosition;
    m_pNext = pNext;
    if ( pNext )
    {
        pNext->GetPosition ( vecPosition );
        m_pCheckpoint->SetNextPosition ( vecPosition );
    }
    else
    {
        m_pCheckpoint->SetNextPosition ( CVector () );
    }
}


void CEditorCheckpoint::SetNextPosition ( const CVector& vecPosition )
{
    m_pCheckpoint->SetNextPosition ( vecPosition );
}


void CEditorCheckpoint::Save ( CXMLNode* pNode )
{
    CXMLNode* pCheckpoint = pNode->CreateSubNode ( "checkpoint" );
    if ( m_szName )
    {
        pCheckpoint->GetAttributes ()->Create ( "name", m_szName );
    }

    CVector vecPosition;
    GetPosition ( vecPosition );
    pCheckpoint->CreateSubNode ( "position" )->SetTagContentf ( "%f %f %f", vecPosition.fX, vecPosition.fY, vecPosition.fZ );

    unsigned long ulType = GetCheckpointType ();
    if ( ulType != CClientCheckpoint::TYPE_NORMAL && ulType != CClientCheckpoint::TYPE_NONE )
    {
        pCheckpoint->CreateSubNode ( "type" )->SetTagContent ( "corona" );
    }

    float fSize = GetSize ();
    if ( fSize != 4.0f )
    {
        pCheckpoint->CreateSubNode ( "size" )->SetTagContent ( fSize * 0.25f );
    }

    unsigned short usVehicleID = GetVehicle ();
    if ( usVehicleID )
    {
        pCheckpoint->CreateSubNode ( "vehicle" )->SetTagContent ( static_cast < unsigned int > ( usVehicleID ) );
    }

    unsigned char ucRed = 0;
    unsigned char ucGreen = 0;
    unsigned char ucBlue = 255;
    GetColor ( ucRed, ucGreen, ucBlue );
    if ( ucRed != 0 || ucGreen != 0 || ucBlue != 255 )
    {
        pCheckpoint->CreateSubNode ( "color" )->SetTagContentf ( "%u %u %u", ucRed, ucGreen, ucBlue );
    }
}


void CEditorCheckpoint::ResetNames ( void )
{
    m_uiCount = 0;
}


bool CEditorCheckpoint::LoadType ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "type", 0 );
    if ( pSubNode )
    {
        char szType [ 32 ];
        pSubNode->GetTagContent ( szType, 32 );

        if ( stricmp ( szType, "normal" ) == 0 )
        {
            SetCheckpointType ( CClientCheckpoint::TYPE_NORMAL );
        }
        else if ( stricmp ( szType, "corona" ) == 0 )
        {
            SetCheckpointType ( CClientCheckpoint::TYPE_CORONA );
        }
        else
        {
            return false;
        }
    }

    return true;
}


bool CEditorCheckpoint::LoadSize ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "size", 0 );
    if ( pSubNode )
    {
        float fSize;
        if ( pSubNode->GetTagContent ( fSize ) )
        {
            if ( fSize < 0.05f )
            {
                fSize = 0.05f;
            }
            else if ( fSize > 3.95f )
            {
                fSize = 3.95f;
            }

            SetSize ( fSize * 4.0f );
        }
        else
        {
            return false;
        }
    }

    return true;
}


bool CEditorCheckpoint::LoadVehicle ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "vehicle", 0 );
    if ( pSubNode )
    {
        unsigned int uiVehicleID = 0;
        if ( pSubNode->GetTagContent ( uiVehicleID ) && ( CClientVehicleManager::IsValidModel ( uiVehicleID ) || uiVehicleID == 0 ) )
        {
            SetVehicle ( static_cast < unsigned short > ( uiVehicleID ) );
        }
        else
        {
            return false;
        }
    }

    return true;
}


bool CEditorCheckpoint::LoadColor ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "color", 0 );
    if ( pSubNode )
    {
        char szBuffer [ 128 ];
        pSubNode->GetTagContent ( szBuffer, 128 );

        char* szRed = strtok ( szBuffer, " " );
        char* szGreen = strtok ( NULL, " " );
        char* szBlue = strtok ( NULL, " " );
        char* szEnd = strtok ( NULL, " " );
        if ( szRed && szGreen && szBlue && !szEnd )
        {
            SetColor ( atoi ( szRed ), atoi ( szGreen ), atoi ( szBlue ) );
            return true;
        }

        return false;
    }

    return true;
}


bool CEditorCheckpoint::Load ( CXMLNode* pNode )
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

    if ( !LoadType ( pNode ) )
    {
        return false;
    }

    if ( !LoadSize ( pNode ) )
    {
        return false;
    }

    if ( !LoadVehicle ( pNode ) )
    {
        return false;
    }

    if ( !LoadColor ( pNode ) )
    {
        return false;
    }

    return true;
}


bool CEditorCheckpoint::LoadPosition ( CXMLNode* pNode )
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


CClientCheckpoint* CEditorCheckpoint::GetCheckpoint ( void )
{
    return m_pCheckpoint;
}


void CEditorCheckpoint::SetPosition ( const CVector& vecPosition )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pCheckpoint->SetPosition ( vecPosition );
}
