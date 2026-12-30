/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        ClientCommands.h
*  PURPOSE:     Client commands
*
*****************************************************************************/

#ifndef __CLIENTCOMMANDS_H
#define __CLIENTCOMMANDS_H

void COMMAND_DebugPools         ( const char* szCmdLine );
void COMMAND_Help               ( const char* szCmdLine );
void COMMAND_Disconnect         ( const char* szCmdLine );
void COMMAND_Server             ( const char* szCmdLine );
void COMMAND_Say                ( const char* szCmdLine );
void COMMAND_PrivateMessage     ( const char* szCmdLine );
void COMMAND_Slap               ( const char* szCmdLine );
void COMMAND_Nick               ( const char* szCmdLine );
void COMMAND_Kill               ( const char* szCmdLine );
void COMMAND_Vote               ( const char* szCmdLine );
void COMMAND_Rcon               ( const char* szCmdLine );
void COMMAND_RconLogin          ( const char* szCmdLine );
void COMMAND_Races              ( const char* szCmdLine );
void COMMAND_Ignore             ( const char* szCmdLine );

#endif
