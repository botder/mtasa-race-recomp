#ifndef __CMatrix_H
#define __CMatrix_H

#include "CVector.h"

class CMatrix
{
public:
    CMatrix ( void ) {}

    CVector vRoll;
    CVector vDirection;
    CVector vWas;
    CVector vPos;
};

struct CBoundingBox
{
    CVector vecBoundMin;
    CVector vecBoundMax;
    CVector vecBoundOffset;
    float fRadius;
};

#endif
