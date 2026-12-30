/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/COffsets.h
*  PURPOSE:		Header file for game variable offsets class
*  DEVELOPERS:	Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_OFFSETS_H
#define __CGAMESA_OFFSETS_H

class COffsets
{
public:
    void                 Initialize10EU     ( void );
    void                 Initialize10US     ( void );
    void                 Initialize11       ( void );
    void                 Initialize20       ( void );

    // Weather
    unsigned char *      VAR_CurrentWeather;
    unsigned char *      VAR_CurrentWeather_b;
    unsigned char *      VAR_CurrentWeather_c;
    float *              VAR_AmountOfRain;
    DWORD                FUNC_IsRaining;
};

extern COffsets Offsets;

#endif
