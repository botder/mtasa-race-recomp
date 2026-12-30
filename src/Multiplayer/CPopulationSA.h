/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/CPopulationSA.h
*  PURPOSE:     Ped world population class
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMULTIPLAYER_POPULATION
#define __CMULTIPLAYER_POPULATION

#define HOOKPOS_EndOf_CPopulation__Add      0x612C76
#define HOOKPOS_CPopulation__RemovePed      0x610F20

#define VTBL_CPlayerPed                     0x86D168

class CPopulationSA : public CPopulationMP
{
private:
    list < CCivilianPedSA* >                peds;
    list < CCivilianPedSA* > ::iterator     pedIter;
    DWORD                                   dwPedCount;

public:
                        CPopulationSA               ( );

    VOID                AddPed                      ( CPedSAInterface* ped );
    VOID                RemovePed                   ( CPedSAInterface* ped );

    DWORD               GetPedCount                 ( );
    CCivilianPed*       GetFirstPed                 ( );
    CCivilianPed*       GetNextPed                  ( );

    void                SetCivilianAddHandler       ( CivilianAddHandler* pCivilianAddHandler );
    void                SetCivilianRemoveHandler    ( CivilianRemoveHandler* pCivilianRemoveHandler );
};

#endif
