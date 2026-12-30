/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCommands.h
*  PURPOSE:     Command manager
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCOMMANDS_H
#define __CCOMMANDS_H

#include <core/CCommandsInterface.h>
#include "CLinkedList.h"
#include "CSingleton.h"

#define MAX_COMMAND_NAME_LENGTH     128

typedef struct tagCOMMANDENTRY
{
    char                szCommandName [ MAX_COMMAND_NAME_LENGTH ];
    PFNCOMMANDHANDLER   pfnCmdFunc;
} COMMANDENTRY;

class CCommands : public CCommandsInterface, public CSingleton < CCommands >
{
public:
                        CCommands           ( void );
                        ~CCommands          ( void );

    void                Add                 ( const char* szCommand, PFNCOMMANDHANDLER pfnHandler );
    unsigned int        Count               ( void );
    bool                Exists              ( const char* szCommand );
    bool                Execute             ( const char* szCommandLine );
    bool                Execute             ( const char* szCommand, const char* szParameters );
    void                Delete              ( const char* szCommand );
    void                DeleteAll           ( void );

private:
    COMMANDENTRY*       Get                 ( const char* szCommand );

    CLinkedList < COMMANDENTRY >    m_CommandList;
};

#endif
