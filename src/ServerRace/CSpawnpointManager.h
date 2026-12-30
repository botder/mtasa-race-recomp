/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CSpawnpointManager.h
*  PURPOSE:     Holds all spawnpoints
*
*****************************************************************************/

#ifndef __CSPAWNPOINTMANAGER_H
#define __CSPAWNPOINTMANAGER_H

#include "CSpawnpoint.h"
#include "sdk/xml/CXMLNode.h"

#include <list>

class CPlayerManager;

class CSpawnpointManager
{
public:
                                        ~CSpawnpointManager         ( void )                                        { DeleteAll (); };

    CSpawnpoint*                        Create                      ( void );
    bool                                Load                        ( CXMLNode* pNode );
    void                                Delete                      ( CSpawnpoint* pSpawnpoint );
    void                                DeleteAll                   ( void );

    unsigned int                        Count                       ( void )                                        { return m_List.size (); };
    list < CSpawnpoint* > ::iterator    IterBegin                   ( void )                                        { return m_List.begin (); };

    CSpawnpoint*                        GetLeastUsed                ( CPlayerManager* pPlayerManager );

private:
    bool                                ReadPosition                ( CXMLNode* pNode, CSpawnpoint* pSpawnpoint );
    bool                                ReadRotation                ( CXMLNode* pNode, CSpawnpoint* pSpawnpoint );
    bool                                ReadVehicle                 ( CXMLNode* pNode, CSpawnpoint* pSpawnpoint );

    list < CSpawnpoint* >               m_List;
};

#endif
