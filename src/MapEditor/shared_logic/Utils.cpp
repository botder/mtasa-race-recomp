#include "StdInc.h"

// Nothing calls this function, so the linker removes it. The original contains strncat and strncmp of the C library at
// the place of one of the last objects, although nothing uses them. What the original function did is not known.
void AppendIfDifferent ( char* szBuffer, const char* szText, size_t sizeLength )
{
    if ( strncmp ( szBuffer, szText, sizeLength ) != 0 )
    {
        strncat ( szBuffer, szText, sizeLength );
    }
}
