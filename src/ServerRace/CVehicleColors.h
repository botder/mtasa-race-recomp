/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        mods/deathmatch/logic/CVehicleColors.h
*  PURPOSE:     Vehicle entity color manager class
*  DEVELOPERS:  Christian Myhre Lundheim <>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CVEHICLECOLORS_H
#define __CVEHICLECOLORS_H

#include "CVehicleColor.h"
#include <list>
using namespace std;

class CVehicleColors
{
public:
                                        ~CVehicleColors                 ( void );

    void                         AddColor                        ( const CVehicleColor& colVehicle );
    inline unsigned int                 CountColors                     ( void )                            { return static_cast < unsigned int > ( m_Colors.size () ); };
    void                                RemoveAllColors                 ( void );

    CVehicleColor                       GetRandomColor                  ( void );

private:
    list < CVehicleColor >              m_Colors;
};

#endif
