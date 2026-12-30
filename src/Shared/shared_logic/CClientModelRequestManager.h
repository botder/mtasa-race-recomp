#ifndef __CClientModelRequestManager_H
#define __CClientModelRequestManager_H

struct SClientModelRequest
{
    unsigned short usModelID;
    CClientEntity* pEntity;
};

class CClientModelRequestManager
{
public:
    ~CClientModelRequestManager ( void );

    void DoPulse ( void );
    void Cancel ( CClientEntity* pEntity );
    bool Request ( unsigned short usModelID, CClientEntity* pEntity );

private:
    list < SClientModelRequest* > m_Requests;
};

#endif
