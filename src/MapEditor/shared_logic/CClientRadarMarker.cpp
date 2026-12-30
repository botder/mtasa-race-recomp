#include "StdInc.h"

CClientRadarMarker::CClientRadarMarker ( list < CClientRadarMarker* >* pList, CSlotArray < CMarker >* pSlots, unsigned long ulID )
{
    m_pList = pList;
    m_pSlots = pSlots;
    m_ulID = ulID;
    m_pMarker = NULL;
    m_ulColor = 0x0000FFFF;
    m_pAttachedTo = NULL;

    pList->push_back ( this );
    Create ();
}


CClientRadarMarker::~CClientRadarMarker ( void )
{
    Destroy ();
    m_pList->remove ( this );
}


void CClientRadarMarker::DoPulse ( void )
{
    if ( m_pAttachedTo )
    {
        CVector vecPosition;
        m_pAttachedTo->GetPosition ( vecPosition );
        SetPosition ( vecPosition );
    }
}


void CClientRadarMarker::SetPosition ( const CVector& vecPosition )
{
    if ( m_pMarker )
    {
        m_pMarker->SetPosition ( const_cast < CVector* > ( &vecPosition ) );
    }

    m_vecPosition = vecPosition;
}


void CClientRadarMarker::GetPosition ( CVector& vecPosition )
{
    if ( m_pMarker )
    {
        vecPosition = *m_pMarker->GetPosition ();
    }
    else
    {
        vecPosition = m_vecPosition;
    }
}


void CClientRadarMarker::SetColor ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue, unsigned char ucAlpha )
{
    m_ulColor = ( ( ( ( ( ucRed << 8 ) | ucGreen ) << 8 ) | ucBlue ) << 8 ) | ucAlpha;
    if ( m_pMarker )
    {
        m_pMarker->SetColor ( m_ulColor );
    }
}


bool CClientRadarMarker::Create ( void )
{
    if ( !m_pMarker )
    {
        int iSlot = m_pSlots->FindFreeSlot ();
        if ( iSlot > -1 )
        {
            m_pMarker = g_pGame->GetRadar ()->CreateMarker ( &m_vecPosition );
            if ( m_pMarker )
            {
                m_pSlots->Set ( iSlot, m_pMarker );
                m_pMarker->SetPosition ( &m_vecPosition );
                m_pMarker->SetColor ( m_ulColor );
            }

            return true;
        }

        return false;
    }

    return true;
}


void CClientRadarMarker::SetVisible ( bool bVisible )
{
    if ( bVisible )
    {
        Create ();
    }
    else
    {
        Destroy ();
    }
}


void CClientRadarMarker::Destroy ( void )
{
    if ( m_pMarker )
    {
        m_pSlots->Remove ( m_pMarker, false );
        m_pMarker->Remove ();
        m_pMarker = NULL;
    }
}
