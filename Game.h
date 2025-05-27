#ifndef GAME_H
    #define GAME_H
    #include <SDL.h>
    #include <SDL_image.h>
    #include <SDL_mixer.h>
    #include <SDL_ttf.h>
    #include <string>
    #include <iostream>
    #include <random>
    #include <vector>
    #include "Card.h"
    #include "Pile.h"
    #include "Pioche.h"
  
    class Game{

        public:
            void init();//initialise le jeu
            void render();//se charge d'afficher les images
            void update();//se charge de la mise à jour
            void handleEvents();//gestion des évènements
            void clean();//libère les ressources
        private:
            SDL_Window *window = nullptr;//pointeur vers la fenetre du jeu
            SDL_Renderer *renderer = nullptr;//pointeur vers le rendu de la fenetre
            int WIDTH = 1130 , HEIGHT= 720; //largeur et hauteur de la fenetre
            int  actuelTimer = 0, afterGraphicTimer = 0,fps = 30;//variables utilisés pour le timer du jeu
            bool running = true;//le boleen utilise pour maintenir la boucle du jeu
            SDL_Surface *icon = nullptr;//pointeur vers la surface qui contiendra l'icone
            SDL_Event event;//variable pour la gestion des evènemenys
            TTF_Font *font;//police
            
            SDL_Rect backgroundRect = {0, 0, 934, 523};//backdround avec la taille de la fenetre du jeu
            SDL_Texture *backgroundTexture = nullptr;//la texture de l'arrière plan du jeu
            Pile pile1 = Pile(50,250,1,30);
            Pile pile2 = Pile(200,250,2,30);
            Pile pile3 = Pile(350,250,3,30);
            Pile pile4 = Pile(500,250,4,30);
            Pile pile5 = Pile(650,250,5,30);
            Pile pile6 = Pile(800,250,6,30);
            Pile pile7 = Pile(950,250,7,30);
            Pile heart_pile = Pile(500,50,0,0);
            Pile club_pile = Pile(650,50,0,0);
            Pile spade_pile = Pile(800,50,0,0);
            Pile diamond_pile = Pile(950,50,0,0);
            Pioche pioche = Pioche();
    };

#endif
