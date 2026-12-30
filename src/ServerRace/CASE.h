/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CASE.h
*  PURPOSE:     All Seeing Eye server listing
*
*****************************************************************************/

#ifndef __CASE_H
#define __CASE_H

class CMainConfig;
class CPlayerManager;
class CRemoteAdmin;

class CASE
{
public:
                            CASE                        ( void )                                                    { m_pMainConfig = NULL; m_pPlayerManager = NULL; m_pRemoteAdmin = NULL; };
                            CASE                        ( CMainConfig* pMainConfig, CPlayerManager* pPlayerManager, CRemoteAdmin* pRemoteAdmin, int iPort, char* szAddress );
                            ~CASE                       ( void );

    void                    DoPulse                     ( void );

    static CASE*            GetInstance                 ( void );

    CMainConfig*            m_pMainConfig;
    CPlayerManager*         m_pPlayerManager;
    CRemoteAdmin*           m_pRemoteAdmin;

private:
    static CASE*            ms_pInstance;
};

#endif
