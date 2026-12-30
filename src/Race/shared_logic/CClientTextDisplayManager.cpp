#include "StdInc.h"

void CClientTextDisplayManager::Draw ( const char* szCaption, const CVector& vecPosition, float fScale, unsigned long ulColor )
{
    float fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    float fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );

    g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( vecPosition.fX * fWidth ), static_cast < int > ( vecPosition.fY * fHeight ), static_cast < int > ( fWidth ), static_cast < int > ( fHeight ), ulColor, szCaption, fScale, 0 );
}


CClientTextDisplay* CClientTextDisplayManager::Create ( void )
{
    CClientTextDisplay* pTextDisplay = new CClientTextDisplay ( this, false );
    m_List.push_back ( pTextDisplay );
    return pTextDisplay;
}


CClientTextDisplay* CClientTextDisplayManager::Create ( const char* szCaption )
{
    CClientTextDisplay* pTextDisplay = Create ();
    pTextDisplay->SetCaption ( szCaption );
    return pTextDisplay;
}


void CClientTextDisplayManager::RemoveAll ( void )
{
    m_bCanRemoveFromList = false;

    list < CClientTextDisplay* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
    m_bCanRemoveFromList = true;
}


CClientTextDisplayManager::~CClientTextDisplayManager ( void )
{
    RemoveAll ();
}


void CClientTextDisplayManager::RemoveFromList ( CClientTextDisplay* pTextDisplay )
{
    if ( m_bCanRemoveFromList )
    {
        m_List.remove ( pTextDisplay );
    }
}


void CClientTextDisplayManager::DoPulse ( void )
{
    bool bRemoved = false;
    list < CClientTextDisplay* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( (*iter)->HasExpired () )
        {
            m_bCanRemoveFromList = false;
            delete *iter;
            *iter = NULL;
            m_bCanRemoveFromList = true;
            bRemoved = true;
        }
        else
        {
            (*iter)->Render ( true );
        }
    }

    if ( bRemoved )
    {
        m_List.remove ( NULL );
    }
}


CClientTextDisplayManager::CClientTextDisplayManager ( void )
{
    m_bCanRemoveFromList = true;
}
