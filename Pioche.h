#ifndef PIOCHE_H
#define PIOCHE_H
#include <SDL.h>
#include <SDL_image.h>
#include "Card.h"
#include <vector>
#include <iostream>
#include <string>
#include "Pile.h"

class Pioche{
    public:
        Pioche();
        void draw(SDL_Renderer *renderer);
        void addCardToPile(std::string cardtype,int cardvalue);
        void update();
        void activatePiocheSlide(int x, int y);
        void desactivatePiocheSlide(Pile& pile1,Pile& pile2,Pile& pile3,Pile& pile4,Pile& pile5,Pile& pile6,Pile& pile7,Pile& p1,Pile& p2,Pile& p3,Pile& p4, SDL_Renderer *renderer);
        void slidePiocheCard(int x, int y);
        ~Pioche();
    private:
        std::vector <Card> cards;
        SDL_Rect cardBackRect = {50,50,100,144};
        SDL_Rect cardToMOveRect = {200,50,100,144};
        SDL_Texture *cardBacktexture = nullptr;
        SDL_Texture *circleTexture = nullptr;
        int leftCursor = 24, rightCursor = 0;//sera utilisé pour afficher précisement certaines types de cartes
};

#endif