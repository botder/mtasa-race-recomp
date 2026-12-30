#include "StdInc.h"

unsigned int CEditorObject::m_uiCount = 0;


CEditorObject::CEditorObject ( CClientManager* pManager, list < CEditorElement* >* pList, unsigned short usModelID )
{
    m_iType = ELEMENT_OBJECT;
    m_pManager = pManager;
    m_pList = pList;
    m_pObject = m_pManager->GetObjectManager ()->Create ( usModelID, -1 );

    if ( m_uiCount == 0 )
    {
        SetName ( "object" );
    }
    else
    {
        char szName [ 48 ];
        sprintf ( szName, "object (%u)", m_uiCount );
        SetName ( szName );
    }

    m_uiCount++;
}


void CEditorObject::SetRotation ( const CVector& vecRotation )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pObject->SetRotationRadians ( vecRotation );
}


inline void CEditorObject::SetModel ( unsigned long ulModelID )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pObject->SetModel ( static_cast < unsigned short > ( ulModelID ) );
}


void CEditorObject::ReCreate ( void )
{
    m_pObject->ReCreate ();
}


void CEditorObject::Save ( CXMLNode* pNode )
{
    CXMLNode* pObject = pNode->CreateSubNode ( "object" );
    if ( m_szName )
    {
        pObject->GetAttributes ()->Create ( "name", m_szName );
    }

    CVector vecTemp;
    GetPosition ( vecTemp );
    pObject->CreateSubNode ( "position" )->SetTagContentf ( "%f %f %f", vecTemp.fX, vecTemp.fY, vecTemp.fZ );

    GetRotation ( vecTemp );
    pObject->CreateSubNode ( "rotation" )->SetTagContentf ( "%f %f %f", vecTemp.fX, vecTemp.fY, vecTemp.fZ );

    pObject->CreateSubNode ( "model" )->SetTagContent ( static_cast < unsigned int > ( m_pObject->GetModel () ) );
}


void CEditorObject::ResetNames ( void )
{
    m_uiCount = 0;
}


bool CEditorObject::LoadRotation ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "rotation", 0 );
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
            SetRotation ( CVector ( static_cast < float > ( atof ( szX ) ), static_cast < float > ( atof ( szY ) ), static_cast < float > ( atof ( szZ ) ) ) );
            return true;
        }

        return false;
    }

    return true;
}


bool CEditorObject::LoadModel ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "model", 0 );
    if ( pSubNode )
    {
        unsigned int uiModelID = 0;
        if ( pSubNode->GetTagContent ( uiModelID ) && uiModelID > 611 )
        {
            SetModel ( static_cast < unsigned short > ( uiModelID ) );
            return true;
        }
    }

    return false;
}


bool CEditorObject::Load ( CXMLNode* pNode )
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

    if ( !LoadModel ( pNode ) )
    {
        return false;
    }

    return true;
}


CEditorObject::~CEditorObject ( void )
{
    if ( m_pObject )
    {
        delete m_pObject;
        m_pObject = NULL;
    }

    m_pList->remove ( this );
}


bool CEditorObject::LoadPosition ( CXMLNode* pNode )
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


void CEditorObject::SetPosition ( const CVector& vecPosition )
{
    g_pEditor->GetRaceEditor ()->SetModified ( true );
    m_pObject->SetPosition ( vecPosition );
}
