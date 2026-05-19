#include"frontend.h"


//FIXES NEEDED: 
//              NEED TO ADD PRESSING TO MOVE
//              ADD STUFF TO INTERFACE





//===================================INITIALIZATION===================================//

void Frontend::initBoard(std::string Font){


    for (int col = 0; col < 8; col++){
        for (int row = 0; row < 8; row++){

            drawedSquares[col][row].setSize({tileSize, tileSize});
            drawedSquares[col][row].setPosition({startX + col * tileSize, startY + row * tileSize});

            legalSquares[col][row].setRadius(tileSize*0.25f);
            legalSquares[col][row].setPosition({startX + col * tileSize + tileSize/4.0f, startY + row * tileSize + tileSize/4.0f});
            legalSquares[col][row].setFillColor(sf::Color::Transparent);

            if((col+row) % 2 == 0)
                drawedSquares[col][row].setFillColor(sf::Color(232, 235, 239)); 
            else
                drawedSquares[col][row].setFillColor(sf::Color(125, 135, 150));

        }
    }

    promotionBox.setSize({tileSize, tileSize*4});
    promotionBox.setOutlineThickness(10.0f);
    promotionBox.setOutlineColor(sf::Color::Black);


    squareForOutline.setSize({tileSize*8, tileSize*8});
    squareForOutline.setPosition({startX, startY});
    squareForOutline.setOutlineColor(sf::Color::Black);
    squareForOutline.setOutlineThickness(tileSize/6.0f);


    outerBoxL.setSize({(width - tileSize*8) / 2, tileSize*8});
    outerBoxL.setFillColor(sf::Color(125, 135, 150));
    outerBoxL.setPosition({0.0f , startY});

    outerBoxR.setSize({(width - tileSize*8) / 2, tileSize*8});
    outerBoxR.setFillColor(sf::Color(125, 135, 150));
    outerBoxR.setPosition({startX + 8*tileSize, startY});


   


    modeBox.setSize({static_cast<float>(width), static_cast<float>(height)});
    
    modeBox.setPosition({0.0f, 0.0f});

    modeBox.setFillColor(sf::Color::Black);
    
    if (!font.openFromFile(Font)) {
        return;
    }

    modeText.emplace(font);
    modeText->setString("Press 1 -> Play Against AI\nPress 2 -> Play Against Human");
    modeText->setPosition({static_cast<float>(width)/2 - 2*tileSize, static_cast<float>(height)/2 - tileSize});


}


void Frontend::initPieces(std::string location[]){

    for(int i=0; i<12; i++){
        if(!textures[i].loadFromFile(location[i])) return; 
        else sprites.at(i).emplace(textures[i]);
    }

}


void Frontend::initMisc(){

//SETTINGS ICON
    if(!settingsT.loadFromFile("./assets/miscSprites/settings_icon.png")) return;
    else settingsS.emplace(settingsT);
    


}















//===================================RENDERING===================================//

void Frontend::render(){

    window->clear();


    window->draw(outerBoxL);
    window->draw(outerBoxR);

    if(settingsS.has_value())
        window->draw(*settingsS);

    window->draw(squareForOutline);



    for(int col=0; col<8; col++){
        for(int row=0; row<8; row++){

            window->draw(drawedSquares[col][row]);

            if(dragging && selectedSquare != -1){
                int to = (7 -row) * 8 + col;

                if(confirmLegality(selectedSquare, to))
                    legalSquares[col][row].setFillColor(sf::Color(255, 0, 0, 120));
            }
            else
                legalSquares[col][row].setFillColor(sf::Color::Transparent);

        }
    }

    for(int col=0; col<8; col++){
        for(int row=0; row<8; row++){
            window->draw(legalSquares[col][row]);
        }
    }

    for(int id=0; id<12; id++){

        U64 bb = chessboard.getBitboard(id);

        for(int square=0; square<64; square++){
            if(bb & (1ULL << square)){

            
                int row = 7 - (square / 8);
                int col = square % 8;
                
                if(sprites.at(id).has_value()){
                    sprites.at(id)->setPosition(drawedSquares[col][row].getPosition());
                    window->draw(*sprites.at(id));
                }
            }
        }
    }


    //highlight made move
    if(moveIndex>0){
        drawedSquares[moveStack[moveIndex - 1].from  % 8][7 - (moveStack[moveIndex - 1].from / 8)].setFillColor(sf::Color(186,202,68));
        drawedSquares[moveStack[moveIndex - 1].to % 8][7 - (moveStack[moveIndex - 1].to / 8)].setFillColor(sf::Color(186,202,68));
    } 

    //show checks and terminal states
    U8 terminal = chessboard.isTerminal();

    if(terminal == DRAW || chessboard.isAttacked(chessboard.whiteKingSquare(), BLACK)){
        int x= chessboard.whiteKingSquare() % 8;
        int y= 7 - (chessboard.whiteKingSquare() / 8);
        if(terminal == DRAW) drawedSquares[x][y].setFillColor(sf::Color::Blue);
        else if(terminal == BLACK) drawedSquares[x][y].setFillColor(sf::Color::Red);
        else drawedSquares[x][y].setFillColor(sf::Color::Magenta);
    }

    if(terminal == DRAW || chessboard.isAttacked(chessboard.blackKingSquare(), WHITE)){
        int x= chessboard.blackKingSquare() % 8;
        int y= 7 - (chessboard.blackKingSquare() / 8);
        if(terminal == DRAW) drawedSquares[x][y].setFillColor(sf::Color::Blue);
        else if(terminal == WHITE) drawedSquares[x][y].setFillColor(sf::Color::Red);
        else drawedSquares[x][y].setFillColor(sf::Color::Magenta);
    }


    //showing sprite moving 
    if(dragging && selectedPiece!=EMPTY){
            
        window->draw(drawedSquares[dissapearSprite.x][dissapearSprite.y]);

        auto bounds = sprites.at(selectedPiece)->getGlobalBounds();
            sprites.at(selectedPiece)->setPosition({
            dragPos.x - bounds.size.x / 2.f,
            dragPos.y - bounds.size.y / 2.f
            });
       
        window->draw(*sprites.at(selectedPiece));
    }


    //promotions
    if(promoteY == 7){ //FOR BLACK

        promotionBox.setFillColor(sf::Color(125, 135, 150));
        promotionBox.setPosition(drawedSquares[promoteX][promoteY - 3].getPosition());
        window->draw(promotionBox);


        sprites.at(7)->setPosition(drawedSquares[promoteX][promoteY - 3].getPosition()); //B KNIGHT
        window->draw(*sprites.at(7));

        sprites.at(8)->setPosition(drawedSquares[promoteX][promoteY - 2].getPosition()); //B BISHOP
        window->draw(*sprites.at(8));
    
        sprites.at(9)->setPosition(drawedSquares[promoteX][promoteY - 1].getPosition()); //B ROOK
        window->draw(*sprites.at(9));

        sprites.at(10)->setPosition(drawedSquares[promoteX][promoteY].getPosition()); //B QUEEN
        window->draw(*sprites.at(10));


    }
    else if(promoteY == 0){ //FOR WHITE

        promotionBox.setFillColor(sf::Color(232, 235, 239));
        promotionBox.setPosition(drawedSquares[promoteX][promoteY].getPosition());
        window->draw(promotionBox);

        sprites.at(1)->setPosition(drawedSquares[promoteX][promoteY + 3].getPosition()); //W KNIGHT
        window->draw(*sprites.at(1));

        sprites.at(2)->setPosition(drawedSquares[promoteX][promoteY + 2].getPosition()); //W BISHOP
        window->draw(*sprites.at(2));
    
        sprites.at(3)->setPosition(drawedSquares[promoteX][promoteY + 1].getPosition()); //W ROOK
        window->draw(*sprites.at(3));

        sprites.at(4)->setPosition(drawedSquares[promoteX][promoteY].getPosition()); //W QUEEN
        window->draw(*sprites.at(4));



    }



    if(mode==0){

        window->draw(modeBox);
        window->draw(*modeText);

    }

    if(mode==1){
        modeText->setString("Press W -> Play As White\nPress B -> Play As Black");
        window->draw(modeBox);
        window->draw(*modeText);
    }
    
    window->display();
}













//===================================EVENTS -> MOUSE CLICKS, KEY PRESSES etc.===================================//

void Frontend::events(){

    while(const std::optional event = window->pollEvent()){

        if(event->is<sf::Event::Closed>()){
            window->close();

        }

        if(const auto* resized = event->getIf<sf::Event::Resized>()){

                unsigned int w = resized->size.x;
                unsigned int h = resized->size.y;

                if(static_cast<float>(w) / h > aspectRatio){
                    w = static_cast<unsigned int>(h * aspectRatio);
                    window->setSize({w,h});
                }
                else if(static_cast<float>(w) / h < aspectRatio){
                    h = static_cast<unsigned int>(w / aspectRatio);
                    window->setSize({w,h});
                }

                 updateLayout();
        }

     

        if(const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()){ 
            if(keyPressed->scancode == sf::Keyboard::Scancode::Escape){ 
                if(isFullscreen)
                    toggleFullscreen();
                else
                    window->close();
            }  
            if(keyPressed->scancode == sf::Keyboard::Scancode::Backspace){
                if(dragging == false && moveIndex>0 && mode == 2){
                chessboard.undo();
                --moveIndex;
                refreshColors();
                }
                else if(dragging == false && moveIndex>1 && mode > 2){
                chessboard.undo();
                chessboard.undo();
                moveIndex -= 2;
                refreshColors();
                }
            }

            if(keyPressed->scancode == sf::Keyboard::Scancode::R){
                if(dragging == false && moveIndex>0){
                chessboard.resetBoard();
                resetScreen();
                }
            }

            if(keyPressed->scancode == sf::Keyboard::Scancode::F){
                toggleFullscreen();
            }

            if(keyPressed->scancode == sf::Keyboard::Scancode::Num1 && mode == 0){
                mode=1;
            }

            if(keyPressed->scancode == sf::Keyboard::Scancode::Num2 && mode == 0){
                mode=2;
            }
            if(keyPressed->scancode == sf::Keyboard::Scancode::W && mode == 1){
                mode=3;
                AI_turn=BLACK;
            }
            if(keyPressed->scancode == sf::Keyboard::Scancode::B && mode == 1){
                mode=4;
                AI_turn=WHITE;
            }
        } 

        if(mode != 0){ // i think there is a smarter way to do it but idk
    
            if(const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()){

                if(mousePressed->button == sf::Mouse::Button::Left){
                    
                    sf::Vector2f mousePos = window->mapPixelToCoords({mousePressed->position.x, mousePressed->position.y});


                    int square = mouseToSquare(mousePos);

                    if(promoteY == 7){
                        if(mouseToSquare(mousePos) != -1){
                            int chosenPieceY =  7 - (mouseToSquare(mousePos) / 8);
                            int chosenPieceX = mouseToSquare(mousePos) % 8;
                            U8 promotion = EMPTY;
                            if(chosenPieceX == promoteX){
                                if(chosenPieceY == 7)
                                    promotion = BLACK_QUEEN;
                                else if(chosenPieceY == 6)
                                    promotion = BLACK_ROOK;
                                else if(chosenPieceY == 5)
                                    promotion = BLACK_BISHOP;
                                else if(chosenPieceY == 4)
                                    promotion = BLACK_KNIGHT;
                            }

                            if(promotion != EMPTY){

                                moveStack[moveIndex - 1].promotion = promotion;
                                chessboard.undo();
                                chessboard.move(moveStack[moveIndex - 1]);

                                promoteX = -1;
                                promoteY = -1;
                            }
                        }
                    }

                    else if(promoteY == 0){
                        if(mouseToSquare(mousePos) != -1){
                            int chosenPieceY = 7 - (mouseToSquare(mousePos) / 8);
                            int chosenPieceX = mouseToSquare(mousePos) % 8;
                            U8 promotion = EMPTY;
                            if(chosenPieceX == promoteX){
                                if(chosenPieceY == 0)
                                    promotion = WHITE_QUEEN;
                                else if(chosenPieceY == 1)
                                    promotion = WHITE_ROOK;
                                else if(chosenPieceY == 2)
                                    promotion = WHITE_BISHOP;
                                else if(chosenPieceY == 3)
                                    promotion = WHITE_KNIGHT;
                            }

                            if(promotion != EMPTY){

                                moveStack[moveIndex - 1].promotion = promotion;
                                chessboard.undo();
                                chessboard.move(moveStack[moveIndex - 1]);

                                promoteX = -1;
                                promoteY = -1;
                            }
                        }
                    }





                    else if (square != -1) {
                        U8 piece = chessboard.getPiece(square);

                        if (((chessboard.getTurn() == WHITE && piece < 6) || (chessboard.getTurn() == BLACK && piece >=6)) && piece != EMPTY){
                            selectedSquare = square;
                            selectedPiece = piece;
                            dragging = true;
                            dragPos = mousePos;
                            int Row = 7 - (square / 8);
                            int Col = square % 8;
                            dissapearSprite={Col, Row};
                        }    
                    }


                }
            }


            if(const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>()){
                if(dragging  && selectedPiece != EMPTY){
                    sf::Vector2f mousePos = window->mapPixelToCoords(mouseMoved->position);
                    dragPos = window->mapPixelToCoords(mouseMoved->position);
                }
            } 


            if(const auto* mouseReleased = event->getIf<sf::Event::MouseButtonReleased>()){
                if(mouseReleased->button == sf::Mouse::Button::Left){
                    if(dragging && selectedPiece != EMPTY){
                        
                        sf::Vector2f mousePos = window->mapPixelToCoords(mouseReleased->position);
                        int targetSquare = mouseToSquare(mousePos);

                            if (targetSquare != -1 && confirmLegality(selectedSquare, targetSquare)){
                                    moveStack[moveIndex].from = selectedSquare;
                                    moveStack[moveIndex].to = targetSquare;
                                    moveStack[moveIndex].promotion = EMPTY;

                                    if(targetSquare >= 56 && chessboard.getPiece(selectedSquare) == WHITE_PAWN ||
                                    targetSquare <=  7 && chessboard.getPiece(selectedSquare) == BLACK_PAWN ){ //cursed

                                        promoteX = targetSquare % 8;
                                        promoteY = 7 - (targetSquare / 8);
                                    }
                                    else{

                                        promoteX = -1;
                                        promoteY = -1;
                                    }


                                    chessboard.move(moveStack[moveIndex++]);
                            }
            
                            dragging = false;
                            selectedPiece = EMPTY;
                            selectedSquare = -1;
                            dissapearSprite={-1, -1};
                            refreshColors();

                    }       
                }
            }
        }
    }
}














//===================================HELPERS===================================//

int Frontend::mouseToSquare(sf::Vector2f mousePos){
    for (int col = 0; col < 8; col++){
        for (int row = 0; row < 8; row++){
            if (drawedSquares[col][row].getGlobalBounds().contains(mousePos)){
                return (7 - row) * 8 + col;
            }
        }
    }
    return -1;
}

bool Frontend::confirmLegality(int from, int to){

    Move move;

    move.from      = from;
    move.to        = to;
    move.promotion = EMPTY;
                
    Move promotion = move;

    promotion.promotion = chessboard.getTurn() == WHITE? WHITE_QUEEN : BLACK_QUEEN;

    if(chessboard.isLegal(move) || chessboard.isLegal(promotion)) return true;
                
    return false;
}

void Frontend::refreshColors(){

    for (int col = 0; col < 8; col++){
        for (int row = 0; row < 8; row++){
            (col+row) % 2 == 0? drawedSquares[col][row].setFillColor(sf::Color(232, 235, 239)) : drawedSquares[col][row].setFillColor(sf::Color(125, 135, 150));
        }
    }
}


void Frontend::updateLayout(){

    sf::Vector2u screenSize = window->getSize();



    height = static_cast<float>(screenSize.y);
    width = static_cast<float>(screenSize.x);
    tileSize = std::min(width, height) / 8.0f;

    window->setView(sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(width), static_cast<float>(height)})));

    startX = width / 2.0f - 4.0f * tileSize;
    startY = height / 2.0f - 4.0f * tileSize; 

    for (int i = 0; i < 12; i++) {
        if(sprites.at(i).has_value()){
            auto bounds = sprites.at(i)->getLocalBounds();

            float targetSize = tileSize;
            float scaleX = targetSize / bounds.size.x;
            float scaleY = targetSize / bounds.size.y;

            sprites.at(i)->setScale({scaleX, scaleY});
        }
    }

    if(settingsS.has_value()){
        auto bounds = settingsS->getLocalBounds();

        float iconSize = tileSize * 0.8f;  
        float scale = iconSize / bounds.size.x;

        settingsS->setScale({scale, scale});
        settingsS->setPosition({drawedSquares[7][0].getPosition().x - tileSize*4.0f , drawedSquares[7][0].getPosition().y});
    }

    if(modeText.has_value()){
            auto bounds = modeText->getLocalBounds();

            float targetSize = tileSize;
            float scaleX = targetSize / bounds.size.x;
            float scaleY = targetSize / bounds.size.y;

            modeText->setScale({scaleX, scaleY});
    }


    initBoard(Font);


}

void Frontend::resetScreen(){

    
    moveIndex = 0;


   
    selectedSquare = -1;
    selectedPiece = EMPTY;
    dragging = false;
    dissapearSprite = {-1, -1};

    promoteX = -1;
    promoteY = -1;

    initPieces(location);
    updateLayout();


}


void Frontend::toggleFullscreen() {
    isFullscreen = !isFullscreen;

    if (isFullscreen) {
        window->create(
            sf::VideoMode::getDesktopMode(),
            "SHIT CHESS",
            sf::Style::Default,
            sf::State::Fullscreen
        );
    } else {
        window->create(
            sf::VideoMode(windowedSize),
            "SHIT CHESS",
            sf::Style::Default,
            sf::State::Windowed
        );
    }

    updateLayout();
}











//===================================STUFF FOR AI===================================//



void Frontend::handlerAI(){

    if(chessboard.getTurn() == AI_turn && !chessboard.isTerminal() && promoteY !=0 && promoteY!=7){

        render();

        moveStack[moveIndex++] = search.bestMove(chessboard, AI_depth);
        chessboard.move(moveStack[moveIndex - 1]);

        updateLayout();
        std::cout<<"Nodes searched: "<<search.getNodesSearched()<<"\n";
    }


}


void Frontend::UCI(){

    while(true){

        std::string command = "";
        std::getline(std::cin, command);


        if(command == "uci"){
            std::cout<<"id name GiaTonPoutso\n";
            std::cout<<"id author ksaderfos\n";
            std::cout<<"uciok\n";

        }
        if(command.substr(0,7) == "isready"){
            std::cout<<"readyok\n";
        }
        if(command.substr(0,10) == "ucinewgame"){
            chessboard.resetBoard();
        }
        if(command.substr(0,8) == "position"){
            std::stringstream ss;

            ss.str(command.substr(9));

            std::string posString = "";
            std::string str = "";

            while(ss >> str){
                if(str == "moves") break;
            
                posString += str + " ";
            }

            if(posString.substr(0, 0) == "startpos"){

                chessboard.resetBoard();
            }
            else if(posString.substr(0, 3) == "fen"){

                chessboard.setPosition(posString.substr(4));
            }

            std::string moveString = "";
            while(ss >> moveString){

                Move move;

                move.from =  (moveString[1] - '1')*8 + (moveString[0] - 'a');
                move.to   =  (moveString[3] - '1')*8 + (moveString[2] - 'a');
                move.promotion = EMPTY;

                if(moveString.length() > 4){

                    switch(moveString[4]){

                        case 'q':
                        move.promotion = chessboard.getTurn() == WHITE? WHITE_QUEEN : BLACK_QUEEN;
                        break;

                        case 'r':
                        move.promotion = chessboard.getTurn() == WHITE? WHITE_ROOK : BLACK_ROOK;
                        break;

                        case 'b':
                        move.promotion = chessboard.getTurn() == WHITE? WHITE_BISHOP : BLACK_BISHOP;
                        break;

                        case 'n':
                        move.promotion = chessboard.getTurn() == WHITE? WHITE_KNIGHT : BLACK_KNIGHT;
                        break;

                        default:
                        break;

                    }
                }

                chessboard.move(move);

            }
        }

        if(command.substr(0, 2) == "go"){

            std::stringstream ss;
            ss.str(command.substr(3));

            int engineDepth = 0;
            std::string token = "";

            while(ss >> token){
                if(token == "depth") ss >>engineDepth;

                Move bestMove = search.bestMove(chessboard, engineDepth);

                std::string moveString = "";

                int x1 = bestMove.from % 8;
                int y1 = bestMove.from / 8;

                int x2 = bestMove.to % 8;
                int y2 = bestMove.to / 8;


                moveString.push_back('a' + x1);
                moveString.push_back('1' + y1);
                moveString.push_back('a' + x2);
                moveString.push_back('1' + y2);


                switch (bestMove.promotion){

                    case WHITE_QUEEN:
                    case BLACK_QUEEN:
                        moveString.push_back('q');
                        break; 
                    case WHITE_ROOK:
                    case BLACK_ROOK:
                        moveString.push_back('r');
                        break; 
                    case WHITE_BISHOP:
                    case BLACK_BISHOP:
                        moveString.push_back('b');
                        break; 
                    case WHITE_KNIGHT:
                    case BLACK_KNIGHT:
                        moveString.push_back('n');
                        break; 
                    default:
                        break;
                }

                std::cout<<"bestMove " + moveString + "\n";
            }
        }

        if(command.substr(0,4) == "quit"){
            exit(0);
        }
    }
}






//===================================CONSTRUCTION===================================//

Frontend::Frontend(std::string location[], std::string Font): sprites(12){

    std::cout<<"Select uci or gui: ";
    std::string MODE = "";
    std::getline(std::cin, MODE);

    if(MODE == "uci"){
        std::cout<<"id name GiaTonPoutso\n";
        std::cout<<"id author ksaderfos\n";
        std::cout<<"uciok\n";

        UCI();
    }


    mode = 0;

    desktop = sf::VideoMode::getDesktopMode();

    screenWidth  = desktop.size.x;
    screenHeight = desktop.size.y;
    aspectRatio  = static_cast<float>(screenWidth) / screenHeight;

    for(int i=0; i<12; i++){
        this->location[i] = location[i];
    }
    this->Font=Font;

    initMisc();

    isFullscreen = true;
    windowedSize = {1280, 720};


    window= new sf::RenderWindow(sf::VideoMode::getDesktopMode(), "SHIT CHESS", sf::Style::Default, sf::State::Fullscreen); //NEW TO CREATE IN HEAP, TO DYNAMICALLY MANAGE
    
    resetScreen();

 


}

Frontend::~Frontend(){

    delete window;
}

void Frontend::run(){

    while(window->isOpen()){
        events();

        if(!window->isOpen())
            break;

        render();
        if(mode > 2)
            handlerAI();
    }    
}


