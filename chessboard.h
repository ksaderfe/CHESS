#pragma once //instead of define



#include<random>
#include"bitops.h"

#include<sstream>


#define WHITE_PAWN 0
#define WHITE_KNIGHT 1
#define WHITE_BISHOP 2
#define WHITE_ROOK 3
#define WHITE_QUEEN 4
#define WHITE_KING 5

#define BLACK_PAWN 6
#define BLACK_KNIGHT 7
#define BLACK_BISHOP 8
#define BLACK_ROOK 9
#define BLACK_QUEEN 10
#define BLACK_KING 11

#define EMPTY 12

#define WHITE 13
#define BLACK 14
#define DRAW 15

enum GameStage{

    EARLY_GAME,
    MIDGAME,
    ENDGAME

};
struct Move{

    //coordinates
    U8 from;
    U8 to;

    //promotion
    U8 promotion;

    //operator overload to check equality
    //basically we are telling the compiler how to determine if they are equal (in chessboard.cpp in isLegal())
    bool operator== (const Move& rhs) const{

        return from      == rhs.from   && 
               to        == rhs.to     &&
               promotion == rhs.promotion;
    }
    
};

struct BoardState{

    //bitboards for each piece type
    U64 bitboards[12];

    U64 helperBitboards[3];

    //castling rights
    bool WKC, BKC, WQC, BQC;

    //bitboard representing en-passant target
    U64 passantTarget;

    //whose turn its
    U8 turn;

    //half-move counter (50 move rule)
    U8 halfMoves;

    U64 hash;
};

class Chessboard{

    private:

        //stack of board states, managed in heap. Easier memory managment, 
        //and can eaasily go back and forth
        BoardState* stateStack;
        int stackIndex;

        U64 knightAttacks[64];
        U64 diagonalRays[64][4];
        U64 cardinalRays[64][4];
        U64 kingAttacks[64];


        //for hashing

        U64 boardHash[12][64];
        U64 passantHash[64];
        U64 turnHash;
        U64 WKChash, WQChash, BKChash, BQChash;


        bool whiteCastled = false;
        bool blackCastled = false;

    public:

        //hash method
        U64 hash();

        U64 getBitboard(int id) const;
        U8 getTurn() const;
        U8 getPiece(U8 square) const;
        BoardState* getState() const;
        void setPiece(U8 piece, U8 square);

        void pseudoMoves(Move* moves, int& numMoves); //Mapping before (wow smart)
        bool isLegal(const Move& move);

        bool isAttacked(U8 square, U8 color);
        U8 whiteKingSquare();
        U8 blackKingSquare();



        bool protectedByWhitePawn(U64* bitboards, U8 square);
        bool protectedByBlackPawn(U64* bitboards, U8 square);

        int protectedAreaByWhitePawn(U64* bitboards, U64 area); //will check if slows engine down too much.
        int protectedAreaByBlackPawn(U64* bitboards, U64 area);

        bool getIfCastledW();
        bool getIfCastledB();

        void move(const Move& move); //sending address of move. cant change.
        void undo();

        bool isLegal();

        bool softDraw();
        U8 isTerminal();


        int gamePhase(U64* bitboards);
        GameStage getGameStage(U64* bitboards);

        void setPosition(std::string fen);

        Chessboard();
        ~Chessboard();
        void resetBoard();

};


