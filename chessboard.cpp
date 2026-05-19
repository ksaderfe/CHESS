#include"chessboard.h"



//=========================HASHING=========================//


U64 Chessboard::hash(){

U64 hash = 0;

for(int i=0; i<12; i++){

    U64 bb = stateStack[stackIndex].bitboards[i];
    while(bb){

        hash ^= boardHash[i][lsbIndex(bb)];
        bb &= bb - 1;
    }

    if(stateStack[stackIndex].passantTarget) hash ^= passantHash[lsbIndex(stateStack[stackIndex].passantTarget)];
    if(stateStack[stackIndex].turn == WHITE) hash ^= turnHash;

    if(stateStack[stackIndex].WKC) hash ^= WKChash;
    if(stateStack[stackIndex].WQC) hash ^= WQChash;
    if(stateStack[stackIndex].BKC) hash ^= BKChash;
    if(stateStack[stackIndex].BQC) hash ^= BQChash;

    
}

return hash;
}



//=========================GETTERS & SETTERS & HELPERS=========================//

void Chessboard::setPosition(std::string fen){

    stackIndex=0;

    for(int i=0; i<64; ++i) setPiece(EMPTY, i);

        stateStack[stackIndex].WKC           = false;
        stateStack[stackIndex].WQC           = false;
        stateStack[stackIndex].BKC           = false;
        stateStack[stackIndex].BQC           = false;
        stateStack[stackIndex].passantTarget = false;
        stateStack[stackIndex].turn          = WHITE;

        std::stringstream ss;
        ss.str(fen);

        std::string boardString;
        std::string turn;
        std::string castling;
        std::string passant;
        std::string halfMoves;
        std::string fullMoves;

        ss >> boardString;
        ss >> turn;
        ss >> castling;
        ss >> passant;
        ss >> halfMoves;
        ss >> fullMoves;

    
    int x=0, y=0;

    for(int i=0; i<boardString.length(); ++i){

        char c    = boardString[i];
        U8 square = (7-y)*8 + x;

        if(c == '/'){
            x=0;
            ++y;
        }
        else if(c >= '0' && c<='9')
            x += c - '0';



        //BLACK    

        else if(c == 'p'){

            setPiece(BLACK_PAWN, square);
            ++x;
        }
        else if(c == 'n'){

            setPiece(BLACK_KNIGHT, square);
            ++x;
        }
        else if(c == 'b'){

            setPiece(BLACK_BISHOP, square);
            ++x;
        }
        else if(c == 'r'){

            setPiece(BLACK_ROOK, square);
            ++x;
        }
        else if(c == 'q'){

            setPiece(BLACK_QUEEN, square);
            ++x;
        }
        else if(c == 'k'){

            setPiece(BLACK_KING, square);
            ++x;
        }
        
        //WHITE

        else if(c == 'P'){

            setPiece(WHITE_PAWN, square);
            ++x;
        }
        else if(c == 'N'){

            setPiece(WHITE_KNIGHT, square);
            ++x;
        }
        else if(c == 'B'){

            setPiece(WHITE_BISHOP, square);
            ++x;
        }
        else if(c == 'R'){

            setPiece(WHITE_ROOK, square);
            ++x;
        }
        else if(c == 'Q'){

            setPiece(WHITE_QUEEN, square);
            ++x;
        }
        else if(c == 'K'){

            setPiece(WHITE_KING, square);
            ++x;
        }
    }

         if(turn == "b") stateStack[stackIndex].turn=BLACK;
    else if(turn == "w") stateStack[stackIndex].turn=WHITE;




    for(int i=0; i< castling.length(); ++i){

        char c = castling[i];

             if(c == 'C') stateStack[stackIndex].WKC = true;
        else if(c == 'Q') stateStack[stackIndex].WQC = true;
        else if(c == 'c') stateStack[stackIndex].BKC = true;
        else if(c == 'q') stateStack[stackIndex].BQC = true;
    }

    if(passant.length() >= 2){

        U8 passant_square = (passant[1] - '1')*8 + (passant[0] - 'a');
        stateStack[stackIndex].passantTarget = 1ULL << passant_square;

    }

    stateStack[stackIndex].halfMoves = std::stoi(halfMoves);
    stateStack[stackIndex].hash = hash();
}





BoardState* Chessboard::getState() const{
    return stateStack + stackIndex;
}


U8 Chessboard::getTurn() const{
    return stateStack[stackIndex].turn;
}

U64 Chessboard::getBitboard(int id) const{

    return stateStack[stackIndex].bitboards[id];
}

U8 Chessboard::getPiece(U8 square) const{

    U64 mask = U64(1) << square;

    for(int i=0; i<12; i++)
        if(stateStack[stackIndex].bitboards[i] & mask) 
            return i;
  
            return EMPTY;
}

void Chessboard::setPiece(U8 piece, U8 square){

    U64 mask = U64(1) << square;

    for(int i=0; i<12; i++)
        if(i == piece) stateStack[stackIndex].bitboards[i] |= mask;
        else stateStack[stackIndex].bitboards[i] &= ~mask;
}

U8 Chessboard::whiteKingSquare(){
    return msbIndex(stateStack[stackIndex].bitboards[WHITE_KING]);
}

U8 Chessboard::blackKingSquare(){
    return msbIndex(stateStack[stackIndex].bitboards[BLACK_KING]);
}




bool Chessboard::softDraw(){

    if(stateStack[stackIndex].halfMoves >= 100 ) return true;

    int n=0;
    for(int i=stackIndex - 1; i >=0; --i){
        if(stateStack[stackIndex].hash == stateStack[i].hash){
            ++n;
            if(n>1)return true;
        }
    }

    if(stateStack[stackIndex].bitboards[WHITE_PAWN] || stateStack[stackIndex].bitboards[BLACK_PAWN] ||
       stateStack[stackIndex].bitboards[WHITE_ROOK] || stateStack[stackIndex].bitboards[BLACK_ROOK] ||
       stateStack[stackIndex].bitboards[WHITE_QUEEN] || stateStack[stackIndex].bitboards[BLACK_QUEEN]) return false;
    
    U8 white_bb = stateStack[stackIndex].bitboards[WHITE_BISHOP] | stateStack[stackIndex].bitboards[WHITE_KNIGHT];
    white_bb &= white_bb - 1;

    U8 black_bb = stateStack[stackIndex].bitboards[BLACK_BISHOP] | stateStack[stackIndex].bitboards[BLACK_KNIGHT];
    black_bb &= black_bb - 1;

    if(black_bb == 0 && white_bb == 0)
        return true;

    return false;
}

U8 Chessboard::isTerminal(){

    if(softDraw()) return DRAW;

    Move moves[218];
    int numMoves;
    pseudoMoves(moves, numMoves);

    for(int i=0; i<numMoves; i++){
        this->move(moves[i]);
        bool illegal = stateStack[stackIndex].turn == WHITE? isAttacked(blackKingSquare(), WHITE) : isAttacked(whiteKingSquare(), BLACK);
        undo();

        if(!illegal) return 0;
    }

    if(isAttacked(blackKingSquare(), WHITE)) return WHITE;
    if(isAttacked(whiteKingSquare(), BLACK)) return BLACK;
    return DRAW;
}



bool Chessboard::getIfCastledW(){
    return whiteCastled;
}

bool Chessboard::getIfCastledB(){
    return blackCastled;
}





int Chessboard::gamePhase(U64* bitboards){

    int phase=0;

    phase += cappedCount(bitboards[WHITE_QUEEN], 1)*4;
    phase += cappedCount(bitboards[BLACK_QUEEN], 1)*4;

    phase += cappedCount(bitboards[WHITE_ROOK], 2)*2;
    phase += cappedCount(bitboards[BLACK_ROOK], 2)*2;

    phase += cappedCount(bitboards[WHITE_KNIGHT], 2);
    phase += cappedCount(bitboards[BLACK_KNIGHT], 2);
    phase += cappedCount(bitboards[WHITE_BISHOP], 2);
    phase += cappedCount(bitboards[BLACK_BISHOP], 2);

    return phase;

}

GameStage Chessboard::getGameStage(U64* bitboards){


    int phase = gamePhase(bitboards);

    if(phase>=18)
        return EARLY_GAME;

    else if(phase>=8)
        return MIDGAME;

    else
        return ENDGAME;

}

bool Chessboard::protectedByWhitePawn(U64* bitboards, U8 square){

    U64 target = 1ULL << square;

    U64 attacks = ((bitboards[WHITE_PAWN] & ~0x0101010101010101ULL) << 7) | ((bitboards[WHITE_PAWN] & ~0x8080808080808080ULL) << 9);

    return attacks & target;
}

bool Chessboard::protectedByBlackPawn(U64* bitboards, U8 square){

    U64 target = 1ULL << square;

    U64 attacks = ((bitboards[BLACK_PAWN] & ~0x0101010101010101ULL) >> 9) | ((bitboards[BLACK_PAWN] & ~0x8080808080808080ULL) >> 7);

    return attacks & target;
}

int Chessboard::protectedAreaByBlackPawn(U64* bitboards, U64 area){

    U8 square;
    int amount=0;

    while(area){
        square = lsbIndex(area);
        area &= area - 1;

        if(protectedByBlackPawn(bitboards, square)) amount++;
    }

    return amount;
}

int Chessboard::protectedAreaByWhitePawn(U64* bitboards, U64 area){

    U8 square;
    int amount=0;

    while(area){
        square = lsbIndex(area);
        area &= area - 1;

        if(protectedByWhitePawn(bitboards, square)) amount++;
    }

    return amount;
}

//=========================FOR MOVING=========================//


void Chessboard::move(const Move& move){

    stateStack[stackIndex + 1] = stateStack[stackIndex];
    ++stackIndex;

    ++stateStack[stackIndex].halfMoves;

    U64 fromBoard = U64(1) << move.from;
    U64 toBoard = U64(1) << move.to;
    U64 moveBoard = fromBoard | toBoard;

    U8 movedPiece = EMPTY;

    //move piece
    for(int i = stateStack[stackIndex].turn == WHITE ? 0 : 6; i<(stateStack[stackIndex].turn == WHITE? 6 : 12); ++i){

        if(stateStack[stackIndex].bitboards[i] & fromBoard){

            stateStack[stackIndex].bitboards[i] ^= moveBoard;
            movedPiece = i;
            break;
        }
    }
    if(movedPiece == WHITE_PAWN || movedPiece == BLACK_PAWN) stateStack[stackIndex].halfMoves = 0;

    //capture piece
    for(int i = stateStack[stackIndex].turn == WHITE ? 6 : 0; i<(stateStack[stackIndex].turn == WHITE? 12 : 6); ++i){

        if(stateStack[stackIndex].bitboards[i] & toBoard){

            stateStack[stackIndex].bitboards[i] ^= toBoard;
            stateStack[stackIndex].halfMoves = 0;
            break;
        }
    }

    //en passant capturing
    if(toBoard == stateStack[stackIndex].passantTarget){

        if(movedPiece == WHITE_PAWN) 
            stateStack[stackIndex].bitboards[BLACK_PAWN] ^= stateStack[stackIndex].passantTarget >> 8;
        else if(movedPiece == BLACK_PAWN)
            stateStack[stackIndex].bitboards[WHITE_PAWN] ^= stateStack[stackIndex].passantTarget << 8;
    }

    //en passant
    if((movedPiece == WHITE_PAWN && (move.to - move.from) == 16) || (movedPiece == BLACK_PAWN && (move.from - move.to) == 16))
        stateStack[stackIndex].passantTarget = U64(1) << int((move.from + move.to) * 0.5);
    else
        stateStack[stackIndex].passantTarget = 0;

    //castling
    if(movedPiece == BLACK_KING){

        if(moveBoard == 0x5000000000000000)
            stateStack[stackIndex].bitboards[BLACK_ROOK] ^= 0xa000000000000000;
        else if(moveBoard == 0x1400000000000000)
            stateStack[stackIndex].bitboards[BLACK_ROOK] ^= 0x0900000000000000;
    }
    else if(movedPiece == WHITE_KING){

        if(moveBoard == 0x0000000000000050)
            stateStack[stackIndex].bitboards[WHITE_ROOK] ^= 0x00000000000000a0;
        else if(moveBoard == 0x000000000000014)
            stateStack[stackIndex].bitboards[WHITE_ROOK] ^= 0x0000000000000009;
    }

    //update castling rights
    if(moveBoard & 0x9000000000000000) stateStack[stackIndex].BKC = false;
    if(moveBoard & 0x1100000000000000) stateStack[stackIndex].BQC = false;
    if(moveBoard & 0x0000000000000090) stateStack[stackIndex].WKC = false;
    if(moveBoard & 0x0000000000000011) stateStack[stackIndex].WQC = false;

    //promotion
    if(move.promotion != EMPTY){

        stateStack[stackIndex].bitboards[stateStack[stackIndex].turn == WHITE? WHITE_PAWN : BLACK_PAWN] ^= toBoard;
        stateStack[stackIndex].bitboards[move.promotion] ^= toBoard;
    }

    //switch turns
    if(stateStack[stackIndex].turn == WHITE) stateStack[stackIndex].turn = BLACK;
    else stateStack[stackIndex].turn = WHITE;


    //update hash
    stateStack[stackIndex].hash = hash();
}



void Chessboard::undo(){

    if(stackIndex > 0)
        --stackIndex;
}



void Chessboard::pseudoMoves(Move* moves, int& numMoves){

    numMoves=0;

    //HELPER BITBOARDS!!!!

    U64 whiteBoard = 0;
    U64 blackBoard = 0;
    
    for(int i=0; i<6; ++i)  whiteBoard |= stateStack[stackIndex].bitboards[i];
    for(int i=6; i<12; ++i) blackBoard |= stateStack[stackIndex].bitboards[i];

    U64 piecesBoard = whiteBoard | blackBoard;

    //ALL FLIPPED BECAUSE IM RETARDED

    //WHITE MOVES
    if(stateStack[stackIndex].turn == WHITE){

        U64 bb = (stateStack[stackIndex].bitboards[WHITE_PAWN] << 8 ) & ~piecesBoard; //SHIFTING 8 BITS, MEANS GOING ONE RANK FORWARD
                                                                                      //IF PIECE IN FRONT, NOT LEGAL (~)

        U64 doubles = ((bb & 0x00000000000ff0000ULL) << 8) & ~piecesBoard;
        U8 square;

        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;
            U8 origin = square - 8;

            if(square >=56){
                moves[numMoves++] = {origin, square, WHITE_QUEEN};
                moves[numMoves++] = {origin, square, WHITE_ROOK};
                moves[numMoves++] = {origin, square, WHITE_BISHOP};
                moves[numMoves++] = {origin, square, WHITE_KNIGHT};
            }
            else moves[numMoves++] = {origin, square, EMPTY};
        }

        while(doubles){

            square = lsbIndex(doubles);
            doubles &= doubles - 1;
            U8 origin = square - 16;
            moves[numMoves++] = {origin, square, EMPTY};
        }

        //pawn attack
        bb= (((stateStack[stackIndex].bitboards[WHITE_PAWN] & 0xfefefefefefefefeULL) << 7) & (blackBoard | stateStack[stackIndex].passantTarget));

        while(bb){

            square = lsbIndex(bb);
            bb &= bb-1;
            U8 origin = square - 7;

            if(square >=56){
                moves[numMoves++] = {origin, square, WHITE_QUEEN};
                moves[numMoves++] = {origin, square, WHITE_ROOK};
                moves[numMoves++] = {origin, square, WHITE_BISHOP};
                moves[numMoves++] = {origin, square, WHITE_KNIGHT};
            }
            else moves[numMoves++] = {origin, square, EMPTY};
        }

        bb = (((stateStack[stackIndex].bitboards[WHITE_PAWN] & 0x7f7f7f7f7f7f7f7fULL) << 9) & (blackBoard | stateStack[stackIndex].passantTarget));

        while(bb){

            square = lsbIndex(bb);
            bb &= bb-1;
            U8 origin = square- 9;

            if(square >=56){
                moves[numMoves++] = {origin, square, WHITE_QUEEN};
                moves[numMoves++] = {origin, square, WHITE_ROOK};
                moves[numMoves++] = {origin, square, WHITE_BISHOP};
                moves[numMoves++] = {origin, square, WHITE_KNIGHT};
            }
            else moves[numMoves++] = {origin, square, EMPTY};
        }


        // white knight moves


        bb = stateStack[stackIndex].bitboards[WHITE_KNIGHT];
        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;

            U64 knightMoves = knightAttacks[square] &~whiteBoard;
            U8 target;

            while(knightMoves){

                target = lsbIndex(knightMoves);

                knightMoves &= knightMoves - 1;
                moves[numMoves++] = {square, target, EMPTY};
            }

        }


        //white king
        bb = stateStack[stackIndex].bitboards[WHITE_KING];
        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;

            U64 kingMoves = kingAttacks[square] &~whiteBoard;
            U8 target;

            while(kingMoves){

                target = lsbIndex(kingMoves);

                kingMoves &= kingMoves - 1;
                moves[numMoves++] = {square, target, EMPTY};
            }

        }

        //castling

        if(stateStack[stackIndex].WKC && !(piecesBoard & 0x0000000000000060) && !isAttacked(4, BLACK) && !isAttacked(5, BLACK)){
            moves[numMoves++] = {4, 6, EMPTY};
            whiteCastled = true;
        }
        if(stateStack[stackIndex].WQC && !(piecesBoard & 0x000000000000000e) && !isAttacked(4, BLACK) && !isAttacked(3, BLACK)){
            moves[numMoves++] = {4, 2, EMPTY};
            whiteCastled = true;
        }

        //diagonal moves white

        bb = stateStack[stackIndex].bitboards[WHITE_BISHOP] | stateStack[stackIndex].bitboards[WHITE_QUEEN];
        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;

            U64 diagonalMoves = 0;
            for(int i=0; i<4; ++i){
                diagonalMoves |= diagonalRays[square][i];

                U64 blockers = piecesBoard & diagonalRays[square][i];
                if(blockers){
                    U64 blockerIndex;
                    if(i==0 || i==3) blockerIndex = msbIndex(blockers);
                    else blockerIndex = lsbIndex(blockers);

                    diagonalMoves &= ~diagonalRays[blockerIndex][i];
                }
            }
            diagonalMoves &= ~whiteBoard;


            U8 target;
            while(diagonalMoves){

                target = lsbIndex(diagonalMoves);
                diagonalMoves &= diagonalMoves - 1;
                moves[numMoves++] = {square, target, EMPTY};
            }
        }



        //cardinal moves white

        bb = stateStack[stackIndex].bitboards[WHITE_ROOK] | stateStack[stackIndex].bitboards[WHITE_QUEEN];
        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;

            U64 cardinalMoves = 0;
            for(int i=0; i<4; ++i){
                cardinalMoves |= cardinalRays[square][i];

                U64 blockers = piecesBoard & cardinalRays[square][i];
                if(blockers){
                    U64 blockerIndex;
                    if(i==1 || i==2) blockerIndex = msbIndex(blockers);
                    else blockerIndex = lsbIndex(blockers);

                    cardinalMoves &= ~cardinalRays[blockerIndex][i];
                }
            }
            cardinalMoves &= ~whiteBoard;


            U8 target;
            while(cardinalMoves){

                target = lsbIndex(cardinalMoves);
                cardinalMoves &= cardinalMoves - 1;
                moves[numMoves++] = {square, target, EMPTY};
            }
        }
    }
    //================================BLACK MOVES============================================
    else{

        U64 bb = (stateStack[stackIndex].bitboards[BLACK_PAWN] >> 8 ) & ~piecesBoard;

        U64 doubles = ((bb & 0x0000ff0000000000ULL) >> 8) & ~piecesBoard;
        U8 square;

        while(bb){

            square=lsbIndex(bb);
            bb &= bb - 1;
            U8 origin = square + 8;

            if(square < 8){
                moves[numMoves++] = {origin, square, BLACK_QUEEN};
                moves[numMoves++] = {origin, square, BLACK_ROOK};
                moves[numMoves++] = {origin, square, BLACK_BISHOP};
                moves[numMoves++] = {origin, square, BLACK_KNIGHT};

            }
            else moves[numMoves++] = {origin, square, EMPTY};
        }

        while(doubles){

            square = lsbIndex(doubles);
            doubles &= doubles - 1;
            U8 origin = square + 16;
            moves[numMoves++] = {origin, square, EMPTY};
        }


        //pawn attack
        bb= (((stateStack[stackIndex].bitboards[BLACK_PAWN] & 0xfefefefefefefefeULL) >> 9) & (whiteBoard | stateStack[stackIndex].passantTarget));

        while(bb){

            square = lsbIndex(bb);
            bb &= bb-1;
            U8 origin = square + 9;

            if(square < 8){
                moves[numMoves++] = {origin, square, BLACK_QUEEN};
                moves[numMoves++] = {origin, square, BLACK_ROOK};
                moves[numMoves++] = {origin, square, BLACK_BISHOP};
                moves[numMoves++] = {origin, square, BLACK_KNIGHT};
            }
            else moves[numMoves++] = {origin, square, EMPTY};
        }

        bb = (((stateStack[stackIndex].bitboards[BLACK_PAWN] & 0x7f7f7f7f7f7f7f7fULL) >> 7) & (whiteBoard | stateStack[stackIndex].passantTarget));

        while(bb){

            square = lsbIndex(bb);
            bb &= bb-1;
            U8 origin = square + 7;

            if(square < 8){
                moves[numMoves++] = {origin, square, BLACK_QUEEN};
                moves[numMoves++] = {origin, square, BLACK_ROOK};
                moves[numMoves++] = {origin, square, BLACK_BISHOP};
                moves[numMoves++] = {origin, square, BLACK_KNIGHT};
            }
            else moves[numMoves++] = {origin, square, EMPTY};
        }

        // black knight moves


        bb = stateStack[stackIndex].bitboards[BLACK_KNIGHT];
        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;

            U64 knightMoves = knightAttacks[square] &~blackBoard;
            U8 target;

            while(knightMoves){

                target = lsbIndex(knightMoves);

                knightMoves &= knightMoves - 1;
                moves[numMoves++] = {square, target, EMPTY};
            }

        }


        //black king
        bb = stateStack[stackIndex].bitboards[BLACK_KING];
        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;

            U64 kingMoves = kingAttacks[square] &~blackBoard;
            U8 target;

            while(kingMoves){

                target = lsbIndex(kingMoves);

                kingMoves &= kingMoves - 1;
                moves[numMoves++] = {square, target, EMPTY};
            }

        }



        //castling

        if(stateStack[stackIndex].BKC && !(piecesBoard & 0x6000000000000000) && !isAttacked(60, WHITE) && !isAttacked(61, WHITE)){
            moves[numMoves++] = {60, 62, EMPTY};
            blackCastled = true;
        }
        if(stateStack[stackIndex].BQC && !(piecesBoard & 0x0e00000000000000) && !isAttacked(60, WHITE) && !isAttacked(59, WHITE)){
            moves[numMoves++] = {60, 58, EMPTY};
            blackCastled = true;
        }
        //diagonal moves black

        bb = stateStack[stackIndex].bitboards[BLACK_BISHOP] | stateStack[stackIndex].bitboards[BLACK_QUEEN];
        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;

            U64 diagonalMoves = 0;
            for(int i=0; i<4; ++i){
                diagonalMoves |= diagonalRays[square][i];

                U64 blockers = piecesBoard & diagonalRays[square][i];
                if(blockers){
                    U64 blockerIndex;
                    if(i==0 || i==3) blockerIndex = msbIndex(blockers);
                    else blockerIndex = lsbIndex(blockers);

                    diagonalMoves &= ~diagonalRays[blockerIndex][i];
                }
            }
            diagonalMoves &= ~blackBoard;


            U8 target;
            while(diagonalMoves){

                target = lsbIndex(diagonalMoves);
                diagonalMoves &= diagonalMoves - 1;
                moves[numMoves++] = {square, target, EMPTY};
            }
        }




        //cardinal moves black

        bb = stateStack[stackIndex].bitboards[BLACK_ROOK] | stateStack[stackIndex].bitboards[BLACK_QUEEN];
        while(bb){

            square = lsbIndex(bb);
            bb &= bb - 1;

            U64 cardinalMoves = 0;
            for(int i=0; i<4; ++i){
                cardinalMoves |= cardinalRays[square][i];

                U64 blockers = piecesBoard & cardinalRays[square][i];
                if(blockers){
                    U64 blockerIndex;
                    if(i==1 || i==2) blockerIndex = msbIndex(blockers);
                    else blockerIndex = lsbIndex(blockers);

                    cardinalMoves &= ~cardinalRays[blockerIndex][i];
                }
            }
            cardinalMoves &= ~blackBoard;


            U8 target;
            while(cardinalMoves){

                target = lsbIndex(cardinalMoves);
                cardinalMoves &= cardinalMoves - 1;
                moves[numMoves++] = {square, target, EMPTY};
            }
        }

    



    }

    



}

bool Chessboard::isLegal(const Move& move){


    if(softDraw()) return false;

    Move moves[218]; //max amount of moves possible i think
    int numMoves;
    
    pseudoMoves(moves, numMoves);

    for(int i=0; i<numMoves; ++i)
        if(move == moves[i]){

            this->move(moves[i]);
            bool illegal = stateStack[stackIndex].turn == WHITE?  isAttacked(blackKingSquare(), WHITE) : isAttacked(whiteKingSquare(), BLACK);
            undo();
            if(!illegal) return true;
        }
    return false;
}




bool Chessboard::isAttacked(U8 square, U8 color){

    if(color==BLACK){

        U64 board = 0;

        for(int i=0; i<12; ++i) board |= stateStack[stackIndex].bitboards[i];

        //cardinal attack

        U64 attackersC = stateStack[stackIndex].bitboards[BLACK_QUEEN] | stateStack[stackIndex].bitboards[BLACK_ROOK];
        
        for(int i=0; i<4; ++i){
            U64 blockers = cardinalRays[square][i] & board;
            
            if(blockers & attackersC){
                U8 blockerIndex;

                if(i==1 || i==2) blockerIndex = msbIndex(blockers);
                else blockerIndex = lsbIndex(blockers);

                if(attackersC & (U64(1) << blockerIndex)) return true;

            }
        }

        //diagonal attack

        U64 attackersD = stateStack[stackIndex].bitboards[BLACK_QUEEN] | stateStack[stackIndex].bitboards[BLACK_BISHOP];
        
        for(int i=0; i<4; ++i){
            U64 blockers = diagonalRays[square][i] & board;
            
            if(blockers & attackersD){
                U8 blockerIndex;

                if(i==0 || i==3) blockerIndex = msbIndex(blockers);
                else blockerIndex = lsbIndex(blockers);

                if(attackersD & (U64(1) << blockerIndex)) return true;

            }
        }

        //pawn attack

        if((((stateStack[stackIndex].bitboards[BLACK_PAWN] & 0xfefefefefefefefeULL) >> 9)  |
            ((stateStack[stackIndex].bitboards[BLACK_PAWN] & 0x7f7f7f7f7f7f7f7fULL) >> 7)) & 
             (U64(1) << square))
            return true;


        //knight attack

        if(knightAttacks[square] & stateStack[stackIndex].bitboards[BLACK_KNIGHT]) return true;

        //king attack

        if(kingAttacks[square] & stateStack[stackIndex].bitboards[BLACK_KING]) return true;



    }



    else if(color==WHITE){

        U64 board = 0;

        for(int i=0; i<12; ++i) board |= stateStack[stackIndex].bitboards[i];

        //cardinal attack

        U64 attackersC = stateStack[stackIndex].bitboards[WHITE_QUEEN] | stateStack[stackIndex].bitboards[WHITE_ROOK];
        
        for(int i=0; i<4; ++i){
            U64 blockers = cardinalRays[square][i] & board;
            
            if(blockers & attackersC){
                U8 blockerIndex;

                if(i==1 || i==2) blockerIndex = msbIndex(blockers);
                else blockerIndex = lsbIndex(blockers);

                if(attackersC & (U64(1) << blockerIndex)) return true;

            }
        }

        //diagonal attack   

        U64 attackersD = stateStack[stackIndex].bitboards[WHITE_QUEEN] | stateStack[stackIndex].bitboards[WHITE_BISHOP];
        
        for(int i=0; i<4; ++i){
            U64 blockers = diagonalRays[square][i] & board;
            
            if(blockers & attackersD){
                U8 blockerIndex;

                if(i==0 || i==3) blockerIndex = msbIndex(blockers);
                else blockerIndex = lsbIndex(blockers);

                if(attackersD & (U64(1) << blockerIndex)) return true;

            }
        }

        //pawn attack

        if((((stateStack[stackIndex].bitboards[WHITE_PAWN] & 0xfefefefefefefefeULL) << 9)  |
            ((stateStack[stackIndex].bitboards[WHITE_PAWN] & 0x7f7f7f7f7f7f7f7fULL) << 7)) & 
             (U64(1) << square))
            return true;



        //knight attack

        if(knightAttacks[square] & stateStack[stackIndex].bitboards[WHITE_KNIGHT]) return true;

        //king attack

        if(kingAttacks[square] & stateStack[stackIndex].bitboards[WHITE_KING]) return true;



    }

    return false;
}









//=========================CONSTRUCTION :3=========================//


Chessboard::Chessboard(){

resetBoard();
}

Chessboard::~Chessboard(){

    delete[] stateStack;
}


void Chessboard::resetBoard(){

    //RNG
    std::random_device rd;
    std::mt19937_64 rng(rd());
    std::uniform_int_distribution<U64>dist(0, std::numeric_limits<U64>::max());
    

    for(int i=0; i<64; i++){

        passantHash[i]=dist(rng);
        for(int j=0; j<12; j++)
            boardHash[j][i] = dist(rng);
    }
    turnHash = dist(rng);
    WKChash = dist(rng);
    WQChash = dist(rng);
    BKChash = dist(rng);
    BQChash = dist(rng);



    stateStack = new BoardState[1000];
    stackIndex = 0;

    stateStack[0].bitboards[BLACK_PAWN]   = 0x00ff000000000000;
    stateStack[0].bitboards[BLACK_KNIGHT] = 0x4200000000000000;
    stateStack[0].bitboards[BLACK_BISHOP] = 0x2400000000000000;
    stateStack[0].bitboards[BLACK_ROOK]   = 0x8100000000000000;
    stateStack[0].bitboards[BLACK_QUEEN]  = 0x0800000000000000;
    stateStack[0].bitboards[BLACK_KING]   = 0x1000000000000000;

    stateStack[0].bitboards[WHITE_PAWN]   = 0x000000000000ff00;
    stateStack[0].bitboards[WHITE_KNIGHT] = 0x0000000000000042;
    stateStack[0].bitboards[WHITE_BISHOP] = 0x0000000000000024;
    stateStack[0].bitboards[WHITE_ROOK]   = 0x0000000000000081;
    stateStack[0].bitboards[WHITE_QUEEN]  = 0x0000000000000008;
    stateStack[0].bitboards[WHITE_KING]   = 0x0000000000000010;


    stateStack[0].WKC = true;
    stateStack[0].WQC = true;
    stateStack[0].BKC = true;
    stateStack[0].BQC = true;

    stateStack[0].passantTarget = 0;

    stateStack[0].turn = WHITE;

    stateStack[0].halfMoves = 0;
    stateStack[0].hash = hash();


    for(int x1=0; x1<8; ++x1){
        for(int y1=0; y1<8; ++y1){

            U8 squareIndex = (7-y1)*8 + x1;

            knightAttacks[squareIndex] = 0;
 
            int movesN[8][2] = {{1,2},{2,1},{1,-2},{2,-1},{-1,2},{-2,1},{-1,-2},{-2,-1}}; //ALL COMBINATIONS

            for(int i=0; i<8; i++){

                int x2 = x1 + movesN[i][0];
                int y2 = y1 + movesN[i][1];

                if(x2>=0 && x2< 8 && y2>=0 && y2<8){
                    U8 targetSquare = (7-y2)*8 + x2;
                    knightAttacks[squareIndex] |= U64(1) << targetSquare;
                }
            }



            kingAttacks[squareIndex] = 0;
 
            int movesK[8][2] = {{0,1},{1,0},{-1,0},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}}; //ALL COMBINATIONS

            for(int i=0; i<8; i++){

                int x2 = x1 + movesK[i][0];
                int y2 = y1 + movesK[i][1];

                if(x2>=0 && x2< 8 && y2>=0 && y2<8){
                    U8 targetSquare = (7-y2)*8 + x2;
                    kingAttacks[squareIndex] |= U64(1) << targetSquare;
                }
            }


            diagonalRays[squareIndex][0] = 0;
            for(int x2 = x1+1, y2 = y1+1;   x2<8 && y2<8; ++x2, ++y2) diagonalRays[squareIndex][0] |= U64(1) << ((7-y2)*8 + x2);
            
            diagonalRays[squareIndex][1] = 0;
            for(int x2 = x1+1, y2 = y1-1;  x2<8 && y2>=0; ++x2, --y2) diagonalRays[squareIndex][1] |= U64(1) << ((7-y2)*8 + x2);

            diagonalRays[squareIndex][2] = 0;
            for(int x2 = x1-1, y2 = y1-1; x2>=0 && y2>=0; --x2, --y2) diagonalRays[squareIndex][2] |= U64(1) << ((7-y2)*8 + x2);
            
            diagonalRays[squareIndex][3] = 0;
            for(int x2 = x1-1, y2 = y1+1;  x2>=0 && y2<8; --x2, ++y2) diagonalRays[squareIndex][3] |= U64(1) << ((7-y2)*8 + x2);


            cardinalRays[squareIndex][0] = 0;
            for(int x2 = x1+1;  x2<8; ++x2) cardinalRays[squareIndex][0] |= U64(1) << ((7-y1)*8 + x2);
            
            cardinalRays[squareIndex][1] = 0;
            for(int x2 = x1-1; x2>=0; --x2) cardinalRays[squareIndex][1] |= U64(1) << ((7-y1)*8 + x2);

            cardinalRays[squareIndex][2] = 0;
            for(int y2 = y1+1;  y2<8; ++y2) cardinalRays[squareIndex][2] |= U64(1) << ((7-y2)*8 + x1);
            
            cardinalRays[squareIndex][3] = 0;
            for(int y2 = y1-1; y2>=0; --y2) cardinalRays[squareIndex][3] |= U64(1) << ((7-y2)*8 + x1);
             
        }
    }
}