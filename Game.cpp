#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);//initialisation de la SDL
    
    window = SDL_CreateWindow("Solitaire", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);//creation de la fenetre du jeu
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);//creation du rendu pour pouvoir afficher les images
    TTF_Init();//initalisation de SDLttf pour pouvoir afficher les textes

    icon = IMG_Load("Graphics/icon.png");//chargement de l'icone de la fenetre
    SDL_SetWindowIcon(window,icon);//affichage de l'icone de la fenetre
    backgroundTexture = IMG_LoadTexture(renderer,"Graphics/background.png");
    pile1.addCardToPile("spade",1);
    pile2.addCardToPile("club",7); 
    pile2.addCardToPile("heart",10); 
    pile3.addCardToPile("diamond",3);  
    pile3.addCardToPile("spade",13);
    pile3.addCardToPile("club",6);
    pile4.addCardToPile("heart",4);
    pile4.addCardToPile("club",12);
    pile4.addCardToPile("diamond",5);
    pile4.addCardToPile("spade",3);
    pile5.addCardToPile("diamond",11);
    pile5.addCardToPile("spade",9);
    pile5.addCardToPile("club",4);
    pile5.addCardToPile("heart",7);
    pile5.addCardToPile("diamond",2);
    pile6.addCardToPile("heart",8);
    pile6.addCardToPile("club",3);
    pile6.addCardToPile("diamond",9);
    pile6.addCardToPile("spade",2);
    pile6.addCardToPile("heart",12);
    pile6.addCardToPile("spade",11);
    pile7.addCardToPile("club",8);
    pile7.addCardToPile("heart",13);
    pile7.addCardToPile("diamond",7);
    pile7.addCardToPile("spade",10);
    pile7.addCardToPile("club",9);
    pile7.addCardToPile("diamond",13);
    pile7.addCardToPile("heart",6);

    /*spade_pile.addCardToPile("spade",2);
    diamond_pile.addCardToPile("diamond",1);
    heart_pile.addCardToPile("heart",5);
    club_pile.addCardToPile("club",5);*/

    //
    pioche.addCardToPile("diamond",4);
    pioche.addCardToPile("club",2);
    pioche.addCardToPile("heart",2);
    pioche.addCardToPile("spade",4);
    pioche.addCardToPile("spade",6);
    pioche.addCardToPile("diamond",8);
    pioche.addCardToPile("heart",5);
    pioche.addCardToPile("club",5);
    pioche.addCardToPile("spade",12);
    pioche.addCardToPile("club",13);
    pioche.addCardToPile("spade",7);
    pioche.addCardToPile("diamond",10);
    pioche.addCardToPile("heart",11);
    pioche.addCardToPile("spade",5);
    pioche.addCardToPile("heart",9);
    pioche.addCardToPile("club",10);
    pioche.addCardToPile("spade",8);
    pioche.addCardToPile("diamond",6);
    pioche.addCardToPile("heart",3);
    pioche.addCardToPile("club",11);
    pioche.addCardToPile("club",1);
    pioche.addCardToPile("heart",1);
    pioche.addCardToPile("diamond",1);
    pioche.addCardToPile("diamond",12);

    //
    Card::loadAllCardTexture(renderer);
}

void Game:: render(){
    SDL_RenderCopy(renderer,backgroundTexture,NULL,&backgroundRect);//affiche l'arrière plan
    pile1.drawPile(renderer);
    pile2.drawPile(renderer);
    pile3.drawPile(renderer);
    pile4.drawPile(renderer);
    pile5.drawPile(renderer);
    pile6.drawPile(renderer);
    pile7.drawPile(renderer);
    club_pile.drawPile(renderer);
    heart_pile.drawPile(renderer);
    diamond_pile.drawPile(renderer);
    spade_pile.drawPile(renderer);
    pile1.drawHeldCards(renderer,pile2,pile3,pile4,pile5,pile6,pile7);
    pioche.draw(renderer);
    SDL_RenderPresent(renderer);
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_MOUSEMOTION:
                pile1.slide(event.motion.x, event.motion.y);
                pile2.slide(event.motion.x, event.motion.y);
                pile3.slide(event.motion.x, event.motion.y);
                pile4.slide(event.motion.x, event.motion.y);
                pile5.slide(event.motion.x, event.motion.y);
                pile6.slide(event.motion.x, event.motion.y);
                pile7.slide(event.motion.x, event.motion.y);
                pioche.slidePiocheCard(event.motion.x, event.motion.y);
                break;
            case SDL_MOUSEBUTTONDOWN:
                if(event.button.button == SDL_BUTTON_LEFT){  
                    pile1.activatePileSlide(event.button.x, event.button.y);
                    pile2.activatePileSlide(event.button.x, event.button.y);
                    pile3.activatePileSlide(event.button.x, event.button.y);
                    pile4.activatePileSlide(event.button.x, event.button.y);
                    pile5.activatePileSlide(event.button.x, event.button.y);
                    pile6.activatePileSlide(event.button.x, event.button.y);
                    pile7.activatePileSlide(event.button.x, event.button.y);
                    pioche.activatePiocheSlide(event.button.x, event.button.y);
                }
                break;
            case SDL_MOUSEBUTTONUP:
                if(event.button.button == SDL_BUTTON_LEFT){
                    pile1.desactivatePileSlide(pile2,pile3,pile4,pile5,pile6,pile7,club_pile,heart_pile,diamond_pile,spade_pile,renderer);
                    pile2.desactivatePileSlide(pile1,pile3,pile4,pile5,pile6,pile7,club_pile,heart_pile,diamond_pile,spade_pile,renderer);
                    pile3.desactivatePileSlide(pile1,pile2,pile4,pile5,pile6,pile7,club_pile,heart_pile,diamond_pile,spade_pile,renderer);
                    pile4.desactivatePileSlide(pile1,pile2,pile3,pile5,pile6,pile7,club_pile,heart_pile,diamond_pile,spade_pile,renderer);
                    pile5.desactivatePileSlide(pile1,pile2,pile3,pile4,pile6,pile7,club_pile,heart_pile,diamond_pile,spade_pile,renderer);
                    pile6.desactivatePileSlide(pile1,pile2,pile3,pile4,pile5,pile7,club_pile,heart_pile,diamond_pile,spade_pile,renderer);
                    pile7.desactivatePileSlide(pile1,pile2,pile3,pile4,pile5,pile6,club_pile,heart_pile,diamond_pile,spade_pile,renderer);
                    pioche.desactivatePiocheSlide(pile1,pile2,pile3,pile4,pile5,pile6,pile7,club_pile,heart_pile,diamond_pile,spade_pile,renderer);
                }
                break;
            case SDL_QUIT://lorsque l'utilisateur clique sur la croix, on quitte de le jeu
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){//la boucle du jeu
        actuelTimer = SDL_GetTicks();//on recupere le temps actuel
        if(actuelTimer-afterGraphicTimer >= fps){//le timer du jeu
            render();//on affiche le rendu
            pile1.update();
            pile2.update();
            pile3.update();
            pile4.update();
            pile5.update();
            pile6.update();
            pile7.update();
            pioche.update();
            handleEvents();//gestion des appuis clavier
            afterGraphicTimer = actuelTimer;
        }
    }
}

void Game:: clean(){
    SDL_DestroyTexture(backgroundTexture);//on detruit la texture de l'arrière plan
    SDL_DestroyWindow(window);//detruit la fenetre
    SDL_DestroyRenderer(renderer);//detruit le rendu
    SDL_FreeSurface(icon);//detruit la surface
    Card::destroyAlltexture();//libère la memoire de toutes les cartes du jeu
    SDL_Quit();//on quitte la SDL
}

