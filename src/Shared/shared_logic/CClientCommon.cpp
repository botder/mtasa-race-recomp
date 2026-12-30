#include "StdInc.h"

// Returns how many characters were replaced
unsigned int StripUnprintable ( char* szText, char cReplacement )
{
    unsigned int uiReplaced = 0;
    for ( ; *szText != 0; szText++ )
    {
        unsigned char ucCharacter = *szText;
        if ( ucCharacter < 32 || ucCharacter > 126 )
        {
            *szText = cReplacement;
            uiReplaced++;
        }
    }

    return uiReplaced;
}
