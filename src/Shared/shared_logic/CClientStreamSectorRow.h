#ifndef __CClientStreamSectorRow_H
#define __CClientStreamSectorRow_H

class CClientStreamSectorRow
{
public:
    CClientStreamSectorRow ( unsigned int uiCount );
    ~CClientStreamSectorRow ( void );

    CClientStreamSector* Get ( unsigned int uiColumn ) { return m_ppSectors [ uiColumn ]; }
    void Set ( unsigned int uiColumn, CClientStreamSector* pSector ) { m_ppSectors [ uiColumn ] = pSector; }

private:
    CClientStreamSector** m_ppSectors;
    unsigned int m_uiCount;
};

#endif
