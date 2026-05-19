#pragma once


#include<cstdint>
#include<cstring> // for memcpy

using U64 = std::uint64_t; //no need to write allat
using U8 = std::uint8_t;


//========================MOST/LEAST SIGNIFACNT BIT=========================//

 //=========================SOME BULLLSHIT=========================//


 //include<bit> is too slow, this is the best alternative
inline U8 msbIndex(U64 bb){ //inline -> can be initialized in header

    double d = (double)bb;

    U64 bits;

    memcpy(&bits, &d, sizeof(bits));

    return ((bits >> 52) & 0x7ff) - 1023;

}

inline U8 lsbIndex(U64 bb){
//wtf rr mlk
//https://en.wikipedia.org/wiki/De_Bruijn_sequence

    static const int index[64] ={

         0,  1, 48,  2, 57, 49, 28,  3,
        61, 58, 50, 42, 38, 29, 17,  4,
        62, 55, 59, 36, 53, 51, 43, 22,
        45, 39, 33, 30, 24, 18, 12,  5,
        63, 47, 56, 27, 60, 41, 37, 16,
        54, 35, 52, 21, 44, 32, 23, 11,
        46, 26, 40, 15, 34, 20, 31, 10,
        25, 14, 19,  9, 13,  8,  7,  6
    };

    static const U64 debrujin = 0x03f79d71b4cb0a89ULL;
    return index[((bb & -(U64)bb) * debrujin) >> 58];

    
}

inline U8 popcount(U64 x){

    int count=0;

    while(x){

        x &= x - 1;
        ++count;
    }
    return count;
}

inline U8 cappedCount(U64 x, int max){

    int count = popcount(x);

    if(count>max)
        return max;

    else
        return count;
}