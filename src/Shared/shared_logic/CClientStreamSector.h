#ifndef __CClientStreamSector_H
#define __CClientStreamSector_H

class CClientStreamElement;
class CClientStreamSectorManager;

class CClientStreamSector
{
public:
    CClientStreamSector ( CClientStreamSectorManager* pManager, unsigned int uiRow, unsigned int uiColumn );
    ~CClientStreamSector ( void );

    void DeleteAll ( void );

    unsigned int Activate ( void );
    unsigned int Deactivate ( void );
    bool IsActivated ( void ) { return m_bActivated; }

    void Remove ( CClientStreamElement* pElement );
    CClientStreamElement* Add ( CClientStreamElement* pElement );

    unsigned int GetRow ( void ) { return m_uiRow; }
    unsigned int GetColumn ( void ) { return m_uiColumn; }

private:
    list < CClientStreamElement* > m_Elements;
    bool m_bActivated;
    CClientStreamSectorManager* m_pManager;
    unsigned int m_uiRow;
    unsigned int m_uiColumn;
};

#endif
