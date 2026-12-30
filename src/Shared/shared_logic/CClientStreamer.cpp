#include "StdInc.h"

CClientStreamer::CClientStreamer ( float fWorldSize, float fSectorSize, unsigned int uiMaxElements )
{
    m_fWorldSize = fWorldSize;
    m_fSectorSize = fSectorSize;
    m_uiMaxElements = uiMaxElements;
    m_uiRow = 0;
    m_uiColumn = 0;
    m_pSectorManager = new CClientStreamSectorManager ( fWorldSize, fSectorSize, uiMaxElements );
}


CClientStreamer::~CClientStreamer ( void )
{
    delete m_pSectorManager;
}


void CClientStreamer::SetPosition ( const CVector& vecPosition )
{
    m_vecPosition = vecPosition;

    float fInverse = 1.0f / m_fSectorSize;
    m_uiRow = static_cast < unsigned int > ( ( vecPosition.fX + m_fWorldSize ) * fInverse );
    m_uiColumn = static_cast < unsigned int > ( ( vecPosition.fY + m_fWorldSize ) * fInverse );
}
