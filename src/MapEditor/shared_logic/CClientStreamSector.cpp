#include "StdInc.h"

CClientStreamSector::CClientStreamSector ( CClientStreamSectorManager* pManager, unsigned int uiRow, unsigned int uiColumn )
{
    m_bActivated = false;
    m_pManager = pManager;
    m_uiRow = uiRow;
    m_uiColumn = uiColumn;
}


CClientStreamSector::~CClientStreamSector ( void )
{
    DeleteAll ();
}


void CClientStreamSector::DeleteAll ( void )
{
    list < CClientStreamElement* > ::iterator iter = m_Elements.begin ();
    for ( ; iter != m_Elements.end (); iter++ )
    {
        delete *iter;
    }

    m_Elements.clear ();
}


unsigned int CClientStreamSector::Activate ( void )
{
    m_bActivated = true;

    list < CClientStreamElement* > ::iterator iter = m_Elements.begin ();
    for ( ; iter != m_Elements.end (); iter++ )
    {
        (*iter)->StreamIn ();
    }

    return m_Elements.size ();
}


unsigned int CClientStreamSector::Deactivate ( void )
{
    m_bActivated = false;

    list < CClientStreamElement* > ::iterator iter = m_Elements.begin ();
    for ( ; iter != m_Elements.end (); iter++ )
    {
        (*iter)->StreamOut ();
    }

    return m_Elements.size ();
}


void CClientStreamSector::Remove ( CClientStreamElement* pElement )
{
    m_Elements.remove ( pElement );
    pElement->m_pSector = NULL;

    // Nothing left in this sector?
    if ( m_Elements.size () == 0 )
    {
        m_pManager->Remove ( this );
        delete this;
    }
}


CClientStreamElement* CClientStreamSector::Add ( CClientStreamElement* pElement )
{
    m_Elements.push_back ( pElement );
    return pElement;
}
