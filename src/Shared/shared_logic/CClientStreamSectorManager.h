#ifndef __CClientStreamSectorManager_H
#define __CClientStreamSectorManager_H

class CClientStreamSectorManager
{
public:
    CClientStreamSectorManager ( float fWorldSize, float fSectorSize, unsigned int uiMaxElements );
    ~CClientStreamSectorManager ( void );

    float GetWorldSize ( void );
    float GetSectorSize ( void );

    void DeleteAll ( void );
    void Remove ( CClientStreamSector* pSector );

    CClientStreamSector* Find ( unsigned int uiRow, unsigned int uiColumn )
    {
        if ( uiRow < m_uiCount && uiColumn < m_uiCount && m_ppRows [ uiRow ] )
        {
            return m_ppRows [ uiRow ]->Get ( uiColumn );
        }

        return NULL;
    }

    CClientStreamSector* FindOrCreate ( unsigned int uiRow, unsigned int uiColumn );
    void SetCurrentSector ( unsigned int uiRow, unsigned int uiColumn );

    void AddStreamedIn ( void ) { m_uiStreamedIn++; }
    void RemoveStreamedIn ( void ) { m_uiStreamedIn--; }

private:
    float m_fWorldSize;
    float m_fSectorSize;
    unsigned int m_uiMaxElements;
    unsigned int m_uiCurrentRow;
    unsigned int m_uiCurrentColumn;
    unsigned int m_uiCount;
    CClientStreamSectorRow** m_ppRows;
    unsigned int m_uiStreamedIn;
    list < CClientStreamSector* > m_ActiveSectors;
};

#endif
