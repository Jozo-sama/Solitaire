#ifndef PILE_H
#define PILE_H
#include <SDL.h>
#include <SDL_image.h>
#include <iostream>
#include <string>
#include <vector>
#include "Card.h"

class Pile{
    public:
        Pile(int x, int y, int nbr,int space);
        void addCardToPile(std::string cardtype,int cardvalue);
        void drawPile(SDL_Renderer *renderer);
        void update();
        void activatePileSlide(int x, int y);
        void desactivatePileSlide(Pile& pile1,Pile& pile2,Pile& pile3,Pile& pile4,Pile& pile5,Pile& pile6,Pile& p1,Pile& p2,Pile& p3,Pile& p4, SDL_Renderer *renderer);
        void slide(int x, int y);
        bool desactive(Pile& pile1,Card& carte,int indice,SDL_Renderer *renderer);
        void drawHeldCards(SDL_Renderer *renderer,Pile& pile1,Pile& pile2,Pile& pile3,Pile& pile4,Pile& pile5,Pile& pile6);
        std::vector<Card>* getAllCards();
        SDL_Rect* getPileRect();
        ~Pile();
    private:
        std::vector <Card> cards;
        SDL_Rect pileRect = {0,0,100,144};//sera utilisé quand la pile sera vide au moment des collisions
        int xPos = 0, yPos = 0, number = 0, mask = 0;//definit la position de la pile, le nombre de carte par defaut que contient la pile au debut du jeu et une dernière variable pour définir les cartes à cacher
        int ySpaceBetweenCard = 30;
};

#endif