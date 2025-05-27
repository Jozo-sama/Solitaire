#ifndef CARD_H
#define CARD_H
#include <SDL.h>
#include <SDL_image.h>
#include <iostream>
#include <string>

class Card{
    public:
        Card(int x, int y, std::string cardtype, int cardvalue);
        void draw(SDL_Renderer *renderer,bool drawCardOrCardBack);//dessiner la carte
        void update();//mise a jour de la position de la carte quand elle retourne à sa position d'origine
        SDL_Rect *getRect();
        bool activateSlide(int x, int y,int params);//params c'est pour determiner l'execution de la fonction pour les dernières cartes ou les autres cartes
        void desactivateSlide();
        void slide(int x, int y);
        void beginComeBack();
        std::string getCardType();
        std::string getCardColor();
        int getCardValue();
        bool getMoveBooleen();
        SDL_Texture* getTexture();
        void ForceSlide(int x, int y);
        void setRect(SDL_Rect rec);
        static void loadAllCardTexture(SDL_Renderer *renderer);
        static void destroyAlltexture();
        ~Card();
        static SDL_Texture *diamond_1;
        static SDL_Texture *diamond_2;
        static SDL_Texture *diamond_3;
        static SDL_Texture *diamond_4;
        static SDL_Texture *diamond_5;
        static SDL_Texture *diamond_6;
        static SDL_Texture *diamond_7;
        static SDL_Texture *diamond_8;
        static SDL_Texture *diamond_9;
        static SDL_Texture *diamond_10;
        static SDL_Texture *diamond_11;
        static SDL_Texture *diamond_12;
        static SDL_Texture *diamond_13;
        static SDL_Texture *heart_1;
        static SDL_Texture *heart_2;
        static SDL_Texture *heart_3;
        static SDL_Texture *heart_4;
        static SDL_Texture *heart_5;
        static SDL_Texture *heart_6;
        static SDL_Texture *heart_7;
        static SDL_Texture *heart_8;
        static SDL_Texture *heart_9;
        static SDL_Texture *heart_10;
        static SDL_Texture *heart_11;
        static SDL_Texture *heart_12;
        static SDL_Texture *heart_13;
        static SDL_Texture *club_1;
        static SDL_Texture *club_2;
        static SDL_Texture *club_3;
        static SDL_Texture *club_4;
        static SDL_Texture *club_5;
        static SDL_Texture *club_6;
        static SDL_Texture *club_7;
        static SDL_Texture *club_8;
        static SDL_Texture *club_9;
        static SDL_Texture *club_10;
        static SDL_Texture *club_11;
        static SDL_Texture *club_12;
        static SDL_Texture *club_13;
        static SDL_Texture *spade_1;
        static SDL_Texture *spade_2;
        static SDL_Texture *spade_3;
        static SDL_Texture *spade_4;
        static SDL_Texture *spade_5;
        static SDL_Texture *spade_6;
        static SDL_Texture *spade_7;
        static SDL_Texture *spade_8;
        static SDL_Texture *spade_9;
        static SDL_Texture *spade_10;
        static SDL_Texture *spade_11;
        static SDL_Texture *spade_12;
        static SDL_Texture *spade_13;
        static SDL_Texture *cardBackTexture;
        
    private:
        SDL_Rect rect = {0,0,100,144};
        int cardValue = 0;
        std::string cardType, cardColor;
        int xOffset = 0, yOffset = 0;
        bool moveBooleen = false;//definit si la carte peut bouger ou pas
        int xinitialPosition = 0, yInitialPosition = 0, dx = 0, dy = 0, count = 0, pas = 10;//utiliser pour que la carte retourne dans sa position de depart si elle ne trouver personne
        bool comeBackBooleen = false;//sera utilisé pour declencher le deplacement de la carte vers sa positon d'origine
    
};
#endif