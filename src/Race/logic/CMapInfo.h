/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CMapInfo.h
*  PURPOSE:     Map information
*
*****************************************************************************/

#ifndef __CMAPINFO_H
#define __CMAPINFO_H

class CMapInfo
{
public:
    CMapInfo ( CClientManager* pManager );
    ~CMapInfo ( void );

    void DoPulse ( void );

private:
    CClientManager* m_pManager;
    list < void* > m_List;
    unsigned long m_ulUnknown10;
};

#endif
