#ifndef __CClient_H
#define __CClient_H

class CClient : public CClientBase
{
public:
    void ClientInitialize ( const char* szArguments, CCoreInterface* pCoreInterface );
    void ClientShutdown ( void );

    void PreFrameExecutionHandler ( void );
    void PostFrameExecutionHandler ( void );

    bool ProcessCommand ( const char* szCommandLine );
    bool HandleException ( CExceptionInformation* pExceptionInformation );
};

#endif
