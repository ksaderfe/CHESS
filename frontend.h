#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include"chessboard.h"
#include"search.h"

#include<iostream>
#include<vector>
#include<sstream>
#include<string>




class Frontend{

    private:

        Chessboard chessboard;
        Search search;

        Move moveStack[1000];
        int moveIndex;

        U8 AI_turn;
        int AI_depth = 5;

        unsigned int width;
        unsigned int height;
        sf::RenderWindow* window;

        float startX;
        float startY;

        int promoteX;
        int promoteY;


        sf::Vector2f dragOffset;
        sf::Vector2f dragPos;
        sf::Vector2i dissapearSprite;
        int selectedSquare;
        U8 selectedPiece;

        bool dragging;
        sf::Texture textures[12];
        std::vector<std::optional<sf::Sprite>> sprites;
        sf::Texture settingsT;
        std::optional<sf::Sprite> settingsS; 
        sf::RectangleShape drawedSquares[8][8];
        sf::CircleShape legalSquares[8][8];
        float tileSize;

        sf::RectangleShape promotionBox;
        sf::RectangleShape squareForOutline;
        sf::RectangleShape modeBox;
        sf::RectangleShape outerBoxL, outerBoxR;
        sf::Font font;
        std::optional<sf::Text> modeText;
        int timer;

        int mouseToSquare(sf::Vector2f mousePos);
        void initBoard(std::string Font);
        void initPieces(std::string location[]);
        void initMisc();
        void render();
        void events();

        void handlerAI();

        void refreshColors();

        bool confirmLegality(int from, int to);

        void resetScreen();
        void updateLayout();
        void toggleFullscreen();

        sf::Vector2u windowedSize;
        bool isFullscreen;

        std::string location[12];
        std::string Font;

        sf::VideoMode desktop;

        unsigned int screenWidth;
        unsigned int screenHeight;
        float aspectRatio;

        int mode;

        

    public:

        void UCI();

        Frontend(std::string location[], std::string Font);
        ~Frontend();
        void run();

};