/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CRanking.h
*  PURPOSE:     Player ranking
*
*****************************************************************************/

#ifndef __CRANKING_H
#define __CRANKING_H

struct SRankingEntry
{
    CClientPlayer* pPlayer;
    unsigned char ucRank;
    unsigned long ulTime;
};

class CRanking
{
public:
    CRanking ( void );
    ~CRanking ( void );

    unsigned long GetStartTime ( void );
    void SetStartTime ( unsigned long ulStartTime );

    SRankingEntry* Get ( CClientPlayer* pPlayer );
    void Set ( CClientPlayer* pPlayer, unsigned char ucRank, unsigned long ulTime );
    void Remove ( CClientPlayer* pPlayer );
    void DeleteAll ( void );

    bool HasFinished ( CClientPlayer* pPlayer );

private:
    SRankingEntry* Add ( CClientPlayer* pPlayer );

    list < SRankingEntry* > m_List;
    unsigned long m_ulStartTime;
};

#endif
