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



};