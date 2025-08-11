#include "zeoread.h"

////////////////////////////////////////////////////////////////////////////////////////
//
// getflag()  - retrieves fio struct flags array index based
//              upon package binary data type. Array is zero
//              based. This is the third mapping function to
//              transact upon the fio flags array. The other
//              two are bin2pos() and pos2bin().
//
uc getflag (uc data)
{
    uc retval       = 0;

    switch (data)
    {
        case 0x9D: // SLEEPSTAGE
            retval  = retval + 1;

        case 0x9C: // BADSIGNAL
            retval  = retval + 1;

        case 0x97: // IMPEDANCE
            retval  = retval + 1;

        case 0x8A: // TIMESTAMP
            retval  = retval + 1;

        case 0x84: // SQI
            retval  = retval + 1;

        case 0x83: // FREQBINS
            retval  = retval + 1;

        case 0x80: // WAVEFORM
            retval  = retval + 1;

        case 0x03: // VERSION
            retval  = retval + 1;

        case 0x02: // SLICE_END
            retval  = retval + 1;

        case 0x00: // EVENT
            retval  = retval + 0;
            break;

        default:
            retval  = UNKNOWN;
            break;
    }
    return (retval);
}
