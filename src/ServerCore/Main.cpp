/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        Main.cpp
*  PURPOSE:     Server entry point
*
*****************************************************************************/

#include "CServerImpl.h"

int main ( int iArgumentCount, char* szArguments [] )
{
    CServerImpl Server;
    Server.Run ( iArgumentCount, szArguments );
    return 0;
}
