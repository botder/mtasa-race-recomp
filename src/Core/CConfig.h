/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CConfig.h
*  PURPOSE:     Reads mta/blue.conf
*
*****************************************************************************/

#ifndef __CCONFIG_H
#define __CCONFIG_H

class CConfig
{
public:
                        CConfig             ( const char* szFilename );
                        ~CConfig            ( void );

    bool                GetValue            ( const char* szName, char* szValue, int iIndex );
    bool                Exists              ( void );

private:
    char*               m_szFilename;
};

#endif
