#include"search.h"

#include<cstdlib>
#include<algorithm>


/*





8    | 56 | 57 | 58 | 59 | 60 | 61 | 62 | 63 |
     -----------------------------------------
7    | 48 | 49 | 50 | 51 | 52 | 53 | 54 | 55 |
     -----------------------------------------
6    | 40 | 41 | 42 | 43 | 44 | 45 | 46 | 47 |
     -----------------------------------------
5    | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 39 |
     -----------------------------------------
4    | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 31 |
     -----------------------------------------
3    | 16 | 17 | 18 | 19 | 20 | 21 | 22 | 23 |
     -----------------------------------------
2    | 8  | 9  | 10 | 11 | 12 | 13 | 14 | 15 |
     -----------------------------------------
1    | 0  | 1  | 2  | 3  | 4  | 5  | 6  | 7  |

     _________________________________________
     | A  | B  | C  | D  | E  | F  | G  | H  |
*/





//===================BOARD EVALUATION===================//

const int pieceValue[] = { 100, 300, 300, 500, 900, 0, -100, -300, -300, -500, -900, 0, 0};


int Search::evaluate(Chessboard& board){

    U64* bitboards = board.getState()->bitboards;

    int score=0;


    for(int i=0; i<12; i++)
        score += popcount(bitboards[i]) * pieceValue[i];




    GameStage stage = board.getGameStage(bitboards);


    //WHITE KNIGHTS
    score += popcount(bitboards[1] & CENTER)*30;  
    score += popcount(bitboards[1] & NEAR_CENTER)*15; 
    score -= popcount(bitboards[1] & CORNERS)*30;
    score -= popcount(bitboards[1] & EDGES)*50;

   


    //BLACK KNIGHTS
    score -= popcount(bitboards[7] & CENTER)*30;  
    score -= popcount(bitboards[7] & NEAR_CENTER)*15; 
    score += popcount(bitboards[7] & CORNERS)*30;
    score += popcount(bitboards[7] & EDGES)*50;
    
    

U64 CENTRE_WHITE_PAWNS = bitboards[WHITE_PAWN] & CENTER;
    if(popcount(CENTRE_WHITE_PAWNS) != 0){
        int amount = board.protectedAreaByWhitePawn(bitboards, CENTRE_WHITE_PAWNS);

            score += 60*amount;
            score -= 20*(popcount(CENTRE_WHITE_PAWNS) - amount);
    }
    else
        score-=60;



U64 CENTRE_BLACK_PAWNS = bitboards[BLACK_PAWN] & CENTER;
    if(popcount(CENTRE_BLACK_PAWNS) != 0){
        int amount = board.protectedAreaByBlackPawn(bitboards, CENTRE_BLACK_PAWNS);

            score -= 60*amount;
            score += 20*(popcount(CENTRE_BLACK_PAWNS) - amount);
    }
    else
        score+=60;


    

    if(stage==EARLY_GAME || stage==MIDGAME){

        //KINGS
        score += board.getIfCastledW() == true? 100 : -40; 
        score -= board.getIfCastledB() == true? 100 : -40; 

        score -= popcount(bitboards[WHITE_KING] & NEAR_CENTER) == 0? 0 : 50;
        score -= popcount(bitboards[WHITE_KING] & CENTER)      == 0? 0 : 70;

        score += popcount(bitboards[BLACK_KING] & NEAR_CENTER) == 0? 0 : 50;
        score += popcount(bitboards[BLACK_KING] & CENTER)      == 0? 0 : 70;

        
        


    }




    //LOOK AT .TXT FILE

    //need to use masks to determine, squares attacked, possible moves etc.
    //need to find substitute for for loops to make more efficient





    return score;
}




//===================MINIMAX ALGORITHM WITH ALPHA-BETA PRUNING===================//


int Search::minimax(Chessboard& board, int depth, int alpha, int beta){

    ++nodesSearched;

    int terminal = board.isTerminal();

    if(terminal){

        if(terminal == WHITE) return 1000000;
        if(terminal == BLACK) return -1000000;
        return 0;
    }

    if(depth<=0) return evaluate(board);

    Move moves[218];

    int numMoves=0;;
    board.pseudoMoves(moves, numMoves);



    if(board.getTurn() == WHITE){

        int bestScore = -1000000;
        for(int i=0; i<numMoves; ++i){

            board.move(moves[i]);
            if(!board.isAttacked(board.whiteKingSquare(), BLACK)){

                int score = minimax(board, depth-1, alpha, beta); //recurrsion nerd emoji

                if(score > bestScore) bestScore = score;

                alpha = std::max(alpha, score);
            }
            board.undo();

            if(beta<=alpha)
                break;
        }
        return bestScore;
    }

    else{

        int bestScore = 1000000;
        for(int i=0; i<numMoves; ++i){

            board.move(moves[i]);
            if(!board.isAttacked(board.blackKingSquare(), WHITE)){

                int score = minimax(board, depth-1, alpha, beta);

                if(score < bestScore) bestScore = score;

                beta = std::min(beta, score);
            }
            board.undo();

            if(beta<=alpha)
                break;
        }
        return bestScore;
    }



}



//===================BEST MOVE FINDER INSANE BRO===================//

Move Search::bestMove(Chessboard& board, int depth){

    nodesSearched = 0;

    //IF TERMINAL RETURN GARBAGE
    if(board.isTerminal()){

        Move fallback = {0, 0, EMPTY};
        return fallback;
    }

    Move moves[218];
    int numMoves=0;;
    board.pseudoMoves(moves, numMoves);


    Move bestMove = moves[0];

    if(board.getTurn() == WHITE){

        int bestScore = -1000000;
        for(int i=0; i<numMoves; ++i){

            board.move(moves[i]);
            if(!board.isAttacked(board.whiteKingSquare(), BLACK)){
                int score = minimax(board, depth-1, -1000000, 1000000);
                if(score > bestScore){

                    bestScore = score;
                    bestMove = moves[i];
                }

            }
            board.undo();
        }

    }

    else{

        int bestScore = 1000000;
        for(int i=0; i<numMoves; ++i){

            board.move(moves[i]);
            if(!board.isAttacked(board.blackKingSquare(), WHITE)){
                int score = minimax(board, depth-1, -1000000, 1000000);
                if(score < bestScore){

                    bestScore = score;
                    bestMove = moves[i];
                }

            }
            board.undo();
        }

    }

return bestMove;

}




U64 Search::getNodesSearched() const{
    return nodesSearched;
}