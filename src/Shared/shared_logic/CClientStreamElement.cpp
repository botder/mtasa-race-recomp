#include "StdInc.h"

CClientStreamElement::CClientStreamElement ( void )
{
    m_pSectorManager = NULL;
    m_pSector = NULL;
    m_bStreamedIn = false;
    m_bStreamable = true;
    m_fWorldSize = 0;
    m_fSectorSize = 0;
}


CClientStreamElement::~CClientStreamElement ( void )
{
    if ( m_pSector )
    {
        m_pSector->Remove ( this );
    }
}


void CClientStreamElement::UpdateStreamPosition ( const CVector& vecPosition )
{
    if ( m_pSectorManager && m_bStreamable )
    {
        float fInverse = 1.0f / m_fSectorSize;
        unsigned int uiRow = static_cast < unsigned int > ( ( vecPosition.fX + m_fWorldSize ) * fInverse );
        unsigned int uiColumn = static_cast < unsigned int > ( ( vecPosition.fY + m_fWorldSize ) * fInverse );

        if ( m_pSector )
        {
            if ( uiRow != m_pSector->GetRow () || uiColumn != m_pSector->GetColumn () )
            {
                bool bWasActivated = m_pSector->IsActivated ();
                m_pSector->Remove ( this );
                m_pSector = m_pSectorManager->FindOrCreate ( uiRow, uiColumn );
                m_pSector->Add ( this );

                if ( bWasActivated && !m_pSector->IsActivated () )
                {
                    StreamOut ();
                }
                else if ( !bWasActivated && m_pSector->IsActivated () )
                {
                    StreamIn ();
                }
            }
        }
        else
        {
            m_pSector = m_pSectorManager->FindOrCreate ( uiRow, uiColumn );
            if ( m_pSector )
            {
                m_pSector->Add ( this );
                if ( m_pSector->IsActivated () )
                {
                    StreamIn ();
                }
            }
        }
    }
}


void CClientStreamElement::SetStreamer ( CClientStreamSectorManager* pSectorManager )
{
    m_pSectorManager = pSectorManager;
    m_fWorldSize = pSectorManager->GetWorldSize ();
    m_fSectorSize = pSectorManager->GetSectorSize ();
}
