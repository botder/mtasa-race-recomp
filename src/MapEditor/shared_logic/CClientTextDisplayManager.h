#ifndef __CClientTextDisplayManager_H
#define __CClientTextDisplayManager_H

class CClientTextDisplayManager
{
    friend class CClientTextDisplay;

public:
    CClientTextDisplayManager ( void );
    ~CClientTextDisplayManager ( void );

    void RemoveAll ( void );
    void DoPulse ( void );

    CClientTextDisplay* Create ( void );
    CClientTextDisplay* Create ( const char* szCaption );

private:
    void RemoveFromList ( CClientTextDisplay* pTextDisplay );

    list < CClientTextDisplay* > m_List;
    bool m_bCanRemoveFromList;
};

#endif
