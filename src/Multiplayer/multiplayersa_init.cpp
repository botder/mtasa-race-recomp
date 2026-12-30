/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/multiplayersa_init.cpp
*  PURPOSE:     Multiplayer module entry
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

CGame* pGameInterface = 0;
CMultiplayerSA* pMultiplayer = 0;

extern "C" _declspec(dllexport)
CMultiplayer* InitMultiplayerInterface ( CGame* pGame )
{
    // create an instance of our multiplayer class
    pMultiplayer = new CMultiplayerSA;
    pMultiplayer->InitHooks ();

    // set the internal pointer to the game class
    pGameInterface = pGame;

    // return the multiplayer class ptr
    return (CMultiplayer*) pMultiplayer;
}
