/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/sdk/CMatrix_Pad.h
*  PURPOSE:     Matrix class with the padding that the game uses
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMATRIX_PAD_H
#define __CMATRIX_PAD_H

#include "CMatrix.h"

class CMatrix_Padded
{
public:
    CVector     vRoll;          // 0    RIGHT
    DWORD       dwPadRoll;      // 12
    CVector     vDirection;     // 16   FOREWARDS
    DWORD       dwPadDirection; // 28
    CVector     vWas;           // 32   UP
    DWORD       dwPadWas;       // 44
    CVector     vPos;           // 48   TRANSLATE
    DWORD       dwPadPos;       // 60

    CMatrix_Padded ( const CMatrix& Matrix )
    {
        SetFromMatrix ( Matrix );
    }

    void ConvertToMatrix ( CMatrix& Matrix ) const
    {
        Matrix.vPos = vPos;
        Matrix.vDirection = vDirection;
        Matrix.vWas = vWas;
        Matrix.vRoll = vRoll;
    }

    void SetFromMatrix ( const CMatrix& Matrix )
    {
        vPos = Matrix.vPos;
        dwPadPos = 0;
        vDirection = Matrix.vDirection;
        dwPadDirection = 0;
        vWas = Matrix.vWas;
        dwPadWas = 0;
        vRoll = Matrix.vRoll;
        dwPadRoll = 0;
    }
};

#endif
