#ifndef __CClient_H
#define __CClient_H

class CClientBase
{
public:
    virtual void ClientInitialize ( const char* szArguments, CCoreInterface* pCoreInterface ) = 0;
    virtual void ClientShutdown ( void ) = 0;

    virtual void PreFrameExecutionHandler ( void ) = 0;
    virtual void PostFrameExecutionHandler ( void ) = 0;

    virtual bool ProcessCommand ( const char* szCommandLine ) = 0;
    virtual bool HandleException ( CExceptionInformation* pExceptionInformation ) = 0;
};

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
