/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/xml/CXMLErrorCodes.h
*  PURPOSE:     XML error codes
*
*****************************************************************************/

#ifndef __CXMLERRORCODES_H
#define __CXMLERRORCODES_H

class CXMLErrorCodes
{
public:
    enum Code
    {
        NoError                            = 0,
        NoFileSpecified                    = 1,
        NoSuchFile                         = 2,
        OtherError                         = 3
    };
};

#endif
