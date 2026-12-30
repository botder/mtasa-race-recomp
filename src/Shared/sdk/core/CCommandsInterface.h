/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        sdk/core/CCommandsInterface.h
*  PURPOSE:     Command interface
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCOMMANDSINTERFACE_H
#define __CCOMMANDSINTERFACE_H

typedef void ( *PFNCOMMANDHANDLER ) ( const char* );

class CCommandsInterface
{
public:
    virtual void            Add                 ( const char* szCommand, PFNCOMMANDHANDLER pfnHandler ) = 0;
    virtual unsigned int    Count               ( void ) = 0;
    virtual bool            Exists              ( const char* szCommand ) = 0;
    // The compiler puts overloads in reverse order into the virtual function table
    virtual bool            Execute             ( const char* szCommandLine ) = 0;
    virtual bool            Execute             ( const char* szCommand, const char* szParameters ) = 0;
    virtual void            Delete              ( const char* szCommand ) = 0;
    virtual void            DeleteAll           ( void ) = 0;
};

#endif
