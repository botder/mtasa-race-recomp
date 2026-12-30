/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        tracking/CTCPManager.h
*  PURPOSE:     TCP socket manager
*
*****************************************************************************/

#ifndef __CTCPMANAGER_H
#define __CTCPMANAGER_H

#include "CTCPSocket.h"

#define CSINGLETON_PATH "j:\\mta\\svn race\\mta10\\core\\tracking\\../CSingleton.h"
#include "../CSingleton.h"

// Only the functions that are in the original. The archive also has functions that create and destroy sockets.
class CTCPManager : public CSingleton < CTCPManager >
{
public:
                        CTCPManager     ( void );
                        ~CTCPManager    ( void );

    void                HandleEvent     ( unsigned int uiID, LPARAM lType );

private:
    unsigned int        m_uiID;
    bool                m_bInitialized;
    char                m_szLastError [ 128 ];
    CTCPSocket*         m_pSocket [ 255 ];
};

#endif
