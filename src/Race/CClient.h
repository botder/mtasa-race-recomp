/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        CClient.h
*  PURPOSE:     Main client module class
*
*****************************************************************************/

#ifndef __CCLIENT_H
#define __CCLIENT_H

class CClient : public CClientBase
{
public:
    void        ClientInitialize                ( const char* szArguments, CCoreInterface* pCore );
    void        ClientShutdown                  ( void );

    void        PreFrameExecutionHandler        ( void );
    void        PostFrameExecutionHandler       ( void );

    bool        ProcessCommand                  ( const char* szCommandLine );
    bool        HandleException                 ( CExceptionInformation* pExceptionInformation );
};

#endif
