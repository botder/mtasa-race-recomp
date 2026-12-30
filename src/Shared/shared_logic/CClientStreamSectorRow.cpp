#include "StdInc.h"

CClientStreamSectorRow::CClientStreamSectorRow ( unsigned int uiCount )
{
    m_uiCount = uiCount;
    m_ppSectors = new CClientStreamSector* [ uiCount ];
    memset ( m_ppSectors, 0, uiCount * sizeof ( CClientStreamSector* ) );
}


CClientStreamSectorRow::~CClientStreamSectorRow ( void )
{
    for ( unsigned int i = 0; i < m_uiCount; i++ )
    {
        if ( m_ppSectors [ i ] )
        {
            delete m_ppSectors [ i ];
        }
    }

    delete [] m_ppSectors;
}
