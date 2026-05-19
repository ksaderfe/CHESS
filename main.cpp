#include<string>
#include"frontend.h"


int main(){

//======IN MAIN FOR EASIER REPLACEMENT OF SPRITES======//
std::string location[12]={

    "./assets/Sprites/wp.png",    //WHITE PAWNS   ID=0
    "./assets/Sprites/wk.png",    //WHITE KNIGHTS ID=1
    "./assets/Sprites/wb.png",    //WHITE BISHOPS ID=2
    "./assets/Sprites/wr.png",    //WHITE ROOKS   ID=3
    "./assets/Sprites/wq.png",    //WHITE QUEEN   ID=4
    "./assets/Sprites/wking.png", //WHITE KING    ID=5

    "./assets/Sprites/bp.png",    //BLACK PAWNS   ID=6
    "./assets/Sprites/bk.png",    //BLACK KNIGHTS ID=7
    "./assets/Sprites/bb.png",    //BLACK BISHOPS ID=8
    "./assets/Sprites/br.png",    //BLACK ROOKS   ID=9
    "./assets/Sprites/bq.png",    //BLACK QUEEN   ID=10
    "./assets/Sprites/bking.png", //BLACK KING    ID=11
};

std::string Font = "./assets/Font/font.otf";




Frontend frontend(location, Font);
frontend.run();


return 0;
}

//======================LOG======================//
/*

14/04/26
--------
.Optimized frontend
.Seperated frontend and backend fully
.Fixed minor bugs with piece initialazation


15/04/26
--------
.Created bitboards
.Moving pieces now updates bitboards
.Fixed bugs with bitboard numbering


17/04/26
--------
.Added move struct
.Frontend fully updates chessboard
.Fixed incorrect lsb function


18/04/26
--------
.Just polishing
.Making code readable


19/04/26
--------
.Fixed all of frontned col/row confusion
.Made helper function to make code smaller
.Added moves for pawns


20/04/26
--------
.Added pawn attacks, promotions
.Board can be reseted


21/04/26
--------
.Fixed terminal not closing (dont use memcpy for string array)
.Fixed pieces moving while promoting
.Cleaning up code
.Re-sizing window now works <- worst thing ever


22/04/26
--------
.Made it so window has stable aspect ratio based on used screen
.Only problem is that maximizing screen doesnt take full screen, but fullscreen works so idc
.Added details on sides

25/04/26
--------
.Game works perfectly
.Added mate and draw



26/04/26
--------
.Implemented chess engine
.2 Gamemodes (need to add black pov)
.mini max with alpha-beta pruning added
.NEEDS TO TAKE PIECE POSITIONS INTO ACCOUNT!!!
.add open book and after json file to train!!!

.Important bug!!! AI moves before taking promotion into consideration!!!
*/



//GLITCH ON MAC -> RESIZING DOESNT WORK CORRECTLY