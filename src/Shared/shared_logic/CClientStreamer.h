#ifndef __CClientStreamer_H
#define __CClientStreamer_H

class CClientStreamer
{
public:
    CClientStreamer ( float fWorldSize, float fSectorSize, unsigned int uiMaxElements );
    ~CClientStreamer ( void );

    void SetPosition ( const CVector& vecPosition );
    void DoPulse ( void ) { m_pSectorManager->SetCurrentSector ( m_uiRow, m_uiColumn ); }

    CClientStreamSectorManager* GetSectorManager ( void ) { return m_pSectorManager; }

private:
    float m_fWorldSize;
    float m_fSectorSize;
    unsigned int m_uiMaxElements;
    CVector m_vecPosition;
    unsigned int m_uiRow;
    unsigned int m_uiColumn;
    CClientStreamSectorManager* m_pSectorManager;
};

#endif
