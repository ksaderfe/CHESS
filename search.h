#pragma once

#include"chessboard.h"
#include"bitops.h"



class Search{

    private:

        U64 nodesSearched;

        int evaluate(Chessboard& board);

        int minimax(Chessboard&board, int depth, int alpha, int beta);

    public:

        Move bestMove(Chessboard& board, int depth);

        U64 getNodesSearched() const;

        const U64 CENTER = 0x0000181800000000ULL;
        const U64 NEAR_CENTER = 0x3C24243C0000ULL;

        const U64 CORNERS = 0x8100000000000081ULL;
        const U64 EDGES = 0xFF818181818181FFULL;

        const U64 RANK_1 = 0xFF00000000000000ULL;
        const U64 RANK_2 = 0xFF000000000000ULL;
        const U64 RANK_3 = 0xFF0000000000ULL;
        const U64 RANK_4 = 0xFF00000000ULL;
        const U64 RANK_5 = 0xFF000000ULL;
        const U64 RANK_6 = 0xFF0000ULL;
        const U64 RANK_7 = 0xFF00ULL;
        const U64 RANK_8 = 0xFFULL;

        const U64 FILE_A = 0x0101010101010101ULL;
        const U64 FILE_B = 0x0202020202020202ULL;
        const U64 FILE_C = 0x0404040404040404ULL;
        const U64 FILE_D = 0x0808080808080808ULL;
        const U64 FILE_E = 0x1010101010101010ULL;
        const U64 FILE_F = 0x2020202020202020ULL;
        const U64 FILE_G = 0x4040404040404040ULL;
        const U64 FILE_H = 0x8080808080808080ULL;



};