/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        mods/deathmatch/logic/CVehicleColors.cpp
*  PURPOSE:     Vehicle entity color manager class
*  DEVELOPERS:  Christian Myhre Lundheim <>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"

void CVehicleColors::RemoveAllColors ( void )
{
    m_Colors.clear ();
}


CVehicleColor CVehicleColors::GetRandomColor ( void )
{
    // Grab a random index
    unsigned int uiSize = CountColors ();
    if ( uiSize > 0 )
    {
        // Create a random index
        unsigned int uiRandomIndex = rand () % uiSize;

        // Grab the random color we got off the list
        unsigned int uiIndex = 0;
        list < CVehicleColor > ::iterator iter = m_Colors.begin ();
        for ( ; iter != m_Colors.end (); iter++ )
        {
            if ( uiIndex == uiRandomIndex )
            {
                return *iter;
            }

            ++uiIndex;
        }
    }

    // No items, return default color (black)
    return CVehicleColor ( 0, 0, 0, 0 );
}


CVehicleColors::~CVehicleColors ( void )
{
    RemoveAllColors ();
}


void CVehicleColors::AddColor ( const CVehicleColor& colVehicle )
{
    m_Colors.push_back ( colVehicle );
}
