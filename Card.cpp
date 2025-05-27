#include "Card.h"

Card::Card(int x, int y, std::string cardtype, int cardvalue){
    rect.x = x;
    rect.y = y;
    cardType = cardtype;
    cardValue = cardvalue;
    if(cardType == "club" || cardType == "spade"){
        cardColor = "black";
    }
    else{
        cardColor = "red";
    }
}


SDL_Rect* Card::getRect(){
    return &rect;
}

bool Card::activateSlide(int x, int y,int params){
    bool nextMustBeActivate = false;
    if(params == 0){//ca c'est l'execution pour la dernière carte d'une pile
        if(x > rect.x && x < rect.x + rect.w && y > rect.y && y < rect.y + rect.h){
            xinitialPosition = rect.x;//sera utilise pour l'animation de carte à sa position de depart
            yInitialPosition = rect.y;//sera utilisé pour l'animation
            xOffset = x - rect.x;//pour realiser un bon deplacement de carte, calcule la distance entre la souris er le coin superieur gauche, ce qui sera pris en compte lors du calcul du deplacement
            yOffset = y - rect.y;//ameliorer deplacement
            moveBooleen = true;  
        }
    }
    else{
        if(x > rect.x && x < rect.x + rect.w && y > rect.y && y < rect.y + params){
            xinitialPosition = rect.x;//sera utilise pour l'animation de carte à sa position de depart
            yInitialPosition = rect.y;//sera utilisé pour l'animation
            xOffset = x - rect.x;//pour realiser un bon deplacement de carte, calcule la distance entre la souris er le coin superieur gauche, ce qui sera pris en compte lors du calcul du deplacement
            yOffset = y - rect.y;//ameliorer deplacement
            moveBooleen = true;
            nextMustBeActivate = true;
        }
    }
    return nextMustBeActivate;//pour savoir si cette carte est active, alors les autres cartes doivent suivre
}

void Card::ForceSlide(int x, int y){
    xinitialPosition = rect.x;//sera utilise pour l'animation de carte à sa position de depart
    yInitialPosition = rect.y;//sera utilisé pour l'animation
    xOffset = x - rect.x;//pour realiser un bon deplacement de carte, calcule la distance entre la souris er le coin superieur gauche, ce qui sera pris en compte lors du calcul du deplacement
    yOffset = y - rect.y;//ameliorer deplacement
    moveBooleen = true;
}

void Card::desactivateSlide(){
    if(moveBooleen){
        moveBooleen = false;//et vice versa
    }
}

void Card::beginComeBack(){
    comeBackBooleen = true;
    dx = (xinitialPosition - rect.x) / pas;//calculer le pas pour les deplacements de la carte quand elle retourne a sa position de depart
    dy = (yInitialPosition - rect.y) / pas;
}

void Card::slide(int x, int y){
    if(moveBooleen){
        rect.x = x - xOffset;
        rect.y = y - yOffset;
    }
}

void Card::update(){
    if(comeBackBooleen){
        rect.x += dx;
        rect.y += dy;
        count++;
    }
    if(count == pas){//on arrete l'animation quand on se rend compte qu'on a deplace la carte pas de fois
        comeBackBooleen = false;
        rect.x = xinitialPosition;//c'est pour que la carte revienne exactement à la position d'origine et resoudre le probleme de division entiere
        rect.y = yInitialPosition;
        count = 0;//on remet le compteur a zero pour les prochaines fois
    }
}

std::string Card::getCardType(){
    return cardType;
}

std::string Card::getCardColor(){
    return cardColor;
}

int Card::getCardValue(){
    return cardValue;
}

bool Card::getMoveBooleen(){
    return moveBooleen;
}

void Card::setRect(SDL_Rect rec){
    rect = rec;
}

Card::~Card(){
}

SDL_Texture* Card:: diamond_1 = nullptr;
SDL_Texture* Card:: diamond_2 = nullptr;
SDL_Texture* Card:: diamond_3 = nullptr;
SDL_Texture* Card:: diamond_4 = nullptr;
SDL_Texture* Card:: diamond_5 = nullptr;
SDL_Texture* Card:: diamond_6 = nullptr;
SDL_Texture* Card:: diamond_7 = nullptr;
SDL_Texture* Card:: diamond_8 = nullptr;
SDL_Texture* Card:: diamond_9 = nullptr;
SDL_Texture* Card:: diamond_10 = nullptr;
SDL_Texture* Card:: diamond_11 = nullptr;
SDL_Texture* Card:: diamond_12 = nullptr;
SDL_Texture* Card:: diamond_13 = nullptr;
SDL_Texture* Card:: heart_1 = nullptr;
SDL_Texture* Card:: heart_2 = nullptr;
SDL_Texture* Card:: heart_3 = nullptr;
SDL_Texture* Card:: heart_4 = nullptr;
SDL_Texture* Card:: heart_5 = nullptr;
SDL_Texture* Card:: heart_6 = nullptr;
SDL_Texture* Card:: heart_7 = nullptr;
SDL_Texture* Card:: heart_8 = nullptr;
SDL_Texture* Card:: heart_9 = nullptr;
SDL_Texture* Card:: heart_10 = nullptr;
SDL_Texture* Card:: heart_11 = nullptr;
SDL_Texture* Card:: heart_12 = nullptr;
SDL_Texture* Card:: heart_13 = nullptr;
SDL_Texture* Card:: club_1 = nullptr;
SDL_Texture* Card:: club_2 = nullptr;
SDL_Texture* Card:: club_3 = nullptr;
SDL_Texture* Card:: club_4 = nullptr;
SDL_Texture* Card:: club_5 = nullptr;
SDL_Texture* Card:: club_6 = nullptr;
SDL_Texture* Card:: club_7 = nullptr;
SDL_Texture* Card:: club_8 = nullptr;
SDL_Texture* Card:: club_9 = nullptr;
SDL_Texture* Card:: club_10 = nullptr;
SDL_Texture* Card:: club_11 = nullptr;
SDL_Texture* Card:: club_12 = nullptr;
SDL_Texture* Card:: club_13 = nullptr;
SDL_Texture* Card:: spade_1 = nullptr;
SDL_Texture* Card:: spade_2 = nullptr;
SDL_Texture* Card:: spade_3 = nullptr;
SDL_Texture* Card:: spade_4 = nullptr;
SDL_Texture* Card:: spade_5 = nullptr;
SDL_Texture* Card:: spade_6 = nullptr;
SDL_Texture* Card:: spade_7 = nullptr;
SDL_Texture* Card:: spade_8 = nullptr;
SDL_Texture* Card:: spade_9 = nullptr;
SDL_Texture* Card:: spade_10 = nullptr;
SDL_Texture* Card:: spade_11 = nullptr;
SDL_Texture* Card:: spade_12 = nullptr;
SDL_Texture* Card:: spade_13 = nullptr;
SDL_Texture* Card::cardBackTexture = nullptr;

void Card::loadAllCardTexture(SDL_Renderer *renderer){
    diamond_1 = IMG_LoadTexture(renderer,"Graphics/diamond/1_diamond.png");
    diamond_2 = IMG_LoadTexture(renderer,"Graphics/diamond/2_diamond.png");
    diamond_3 = IMG_LoadTexture(renderer,"Graphics/diamond/3_diamond.png");
    diamond_4 = IMG_LoadTexture(renderer,"Graphics/diamond/4_diamond.png");
    diamond_5 = IMG_LoadTexture(renderer,"Graphics/diamond/5_diamond.png");
    diamond_6 = IMG_LoadTexture(renderer,"Graphics/diamond/6_diamond.png");
    diamond_7 = IMG_LoadTexture(renderer,"Graphics/diamond/7_diamond.png");
    diamond_8 = IMG_LoadTexture(renderer,"Graphics/diamond/8_diamond.png");
    diamond_9 = IMG_LoadTexture(renderer,"Graphics/diamond/9_diamond.png");
    diamond_10 = IMG_LoadTexture(renderer,"Graphics/diamond/10_diamond.png");
    diamond_11 = IMG_LoadTexture(renderer,"Graphics/diamond/11_diamond.png");
    diamond_12 = IMG_LoadTexture(renderer,"Graphics/diamond/12_diamond.png");
    diamond_13 = IMG_LoadTexture(renderer,"Graphics/diamond/13_diamond.png");
    heart_1 = IMG_LoadTexture(renderer,"Graphics/heart/1_heart.png");
     heart_2 = IMG_LoadTexture(renderer,"Graphics/heart/2_heart.png");
     heart_3 = IMG_LoadTexture(renderer,"Graphics/heart/3_heart.png");
     heart_4 = IMG_LoadTexture(renderer,"Graphics/heart/4_heart.png");
     heart_5 = IMG_LoadTexture(renderer,"Graphics/heart/5_heart.png");
     heart_6 = IMG_LoadTexture(renderer,"Graphics/heart/6_heart.png");
     heart_7 = IMG_LoadTexture(renderer,"Graphics/heart/7_heart.png");
     heart_8 = IMG_LoadTexture(renderer,"Graphics/heart/8_heart.png");
     heart_9 = IMG_LoadTexture(renderer,"Graphics/heart/9_heart.png");
     heart_10 = IMG_LoadTexture(renderer,"Graphics/heart/10_heart.png");
     heart_11 = IMG_LoadTexture(renderer,"Graphics/heart/11_heart.png");
     heart_12 = IMG_LoadTexture(renderer,"Graphics/heart/12_heart.png");
     heart_13 = IMG_LoadTexture(renderer,"Graphics/heart/13_heart.png");
    club_1 = IMG_LoadTexture(renderer,"Graphics/club/1_club.png");
    club_2 = IMG_LoadTexture(renderer,"Graphics/club/2_club.png");
    club_3 = IMG_LoadTexture(renderer,"Graphics/club/3_club.png");
    club_4 = IMG_LoadTexture(renderer,"Graphics/club/4_club.png");
    club_5 = IMG_LoadTexture(renderer,"Graphics/club/5_club.png");
    club_6 = IMG_LoadTexture(renderer,"Graphics/club/6_club.png");
    club_7 = IMG_LoadTexture(renderer,"Graphics/club/7_club.png");
    club_8 = IMG_LoadTexture(renderer,"Graphics/club/8_club.png");
    club_9 = IMG_LoadTexture(renderer,"Graphics/club/9_club.png");
    club_10 = IMG_LoadTexture(renderer,"Graphics/club/10_club.png");
    club_11 = IMG_LoadTexture(renderer,"Graphics/club/11_club.png");
    club_12 = IMG_LoadTexture(renderer,"Graphics/club/12_club.png");
    club_13 = IMG_LoadTexture(renderer,"Graphics/club/13_club.png");
    spade_1 = IMG_LoadTexture(renderer,"Graphics/spade/1_spade.png");
    spade_2 = IMG_LoadTexture(renderer,"Graphics/spade/2_spade.png");
    spade_3 = IMG_LoadTexture(renderer,"Graphics/spade/3_spade.png");
    spade_4 = IMG_LoadTexture(renderer,"Graphics/spade/4_spade.png");
    spade_5 = IMG_LoadTexture(renderer,"Graphics/spade/5_spade.png");
    spade_6 = IMG_LoadTexture(renderer,"Graphics/spade/6_spade.png");
    spade_7 = IMG_LoadTexture(renderer,"Graphics/spade/7_spade.png");
    spade_8 = IMG_LoadTexture(renderer,"Graphics/spade/8_spade.png");
    spade_9 = IMG_LoadTexture(renderer,"Graphics/spade/9_spade.png");
    spade_10 = IMG_LoadTexture(renderer,"Graphics/spade/10_spade.png");
    spade_11 = IMG_LoadTexture(renderer,"Graphics/spade/11_spade.png");
    spade_12 = IMG_LoadTexture(renderer,"Graphics/spade/12_spade.png");
    spade_13 = IMG_LoadTexture(renderer,"Graphics/spade/13_spade.png");
    cardBackTexture = IMG_LoadTexture(renderer,"Graphics/card_back.png");
}

void Card::draw(SDL_Renderer *renderer,bool drawCardOrCardBack){
    if(drawCardOrCardBack){
        if(cardType =="diamond"){
            switch(cardValue){
                case 1:
                    SDL_RenderCopy(renderer,diamond_1,NULL,&rect);
                    break;
                case 2:
                    SDL_RenderCopy(renderer,diamond_2,NULL,&rect);
                    break;
                case 3:
                    SDL_RenderCopy(renderer,diamond_3,NULL,&rect);
                    break;
                case 4:
                    SDL_RenderCopy(renderer,diamond_4,NULL,&rect);
                    break;
                case 5:
                    SDL_RenderCopy(renderer,diamond_5,NULL,&rect);
                    break;
                case 6:
                    SDL_RenderCopy(renderer,diamond_6,NULL,&rect);
                    break;
                case 7:
                    SDL_RenderCopy(renderer,diamond_7,NULL,&rect);
                    break;
                case 8:
                    SDL_RenderCopy(renderer,diamond_8,NULL,&rect);
                    break;
                case 9:
                    SDL_RenderCopy(renderer,diamond_9,NULL,&rect);
                    break;
                case 10:
                    SDL_RenderCopy(renderer,diamond_10,NULL,&rect);
                    break;
                case 11:
                    SDL_RenderCopy(renderer,diamond_11,NULL,&rect);
                    break;
                case 12:
                    SDL_RenderCopy(renderer,diamond_12,NULL,&rect);
                    break;
                case 13:
                    SDL_RenderCopy(renderer,diamond_13,NULL,&rect);
                    break;
            }
        }
        if(cardType =="heart"){
            switch(cardValue){
                case 1:
                    SDL_RenderCopy(renderer,heart_1,NULL,&rect);
                    break;
                case 2:
                    SDL_RenderCopy(renderer,heart_2,NULL,&rect);
                    break;
                case 3:
                    SDL_RenderCopy(renderer,heart_3,NULL,&rect);
                    break;
                case 4:
                    SDL_RenderCopy(renderer,heart_4,NULL,&rect);
                    break;
                case 5:
                    SDL_RenderCopy(renderer,heart_5,NULL,&rect);
                    break;
                case 6:
                    SDL_RenderCopy(renderer,heart_6,NULL,&rect);
                    break;
                case 7:
                    SDL_RenderCopy(renderer,heart_7,NULL,&rect);
                    break;
                case 8:
                    SDL_RenderCopy(renderer,heart_8,NULL,&rect);
                    break;
                case 9:
                    SDL_RenderCopy(renderer,heart_9,NULL,&rect);
                    break;
                case 10:
                    SDL_RenderCopy(renderer,heart_10,NULL,&rect);
                    break;
                case 11:
                    SDL_RenderCopy(renderer,heart_11,NULL,&rect);
                    break;
                case 12:
                    SDL_RenderCopy(renderer,heart_12,NULL,&rect);
                    break;
                case 13:
                    SDL_RenderCopy(renderer,heart_13,NULL,&rect);
                    break;
            }
        }
        if(cardType =="club"){
            switch(cardValue){
                case 1:
                    SDL_RenderCopy(renderer,club_1,NULL,&rect);
                    break;
                case 2:
                    SDL_RenderCopy(renderer,club_2,NULL,&rect);
                    break;
                case 3:
                    SDL_RenderCopy(renderer,club_3,NULL,&rect);
                    break;
                case 4:
                    SDL_RenderCopy(renderer,club_4,NULL,&rect);
                    break;
                case 5:
                    SDL_RenderCopy(renderer,club_5,NULL,&rect);
                    break;
                case 6:
                    SDL_RenderCopy(renderer,club_6,NULL,&rect);
                    break;
                case 7:
                    SDL_RenderCopy(renderer,club_7,NULL,&rect);
                    break;
                case 8:
                    SDL_RenderCopy(renderer,club_8,NULL,&rect);
                    break;
                case 9:
                    SDL_RenderCopy(renderer,club_9,NULL,&rect);
                    break;
                case 10:
                    SDL_RenderCopy(renderer,club_10,NULL,&rect);
                    break;
                case 11:
                    SDL_RenderCopy(renderer,club_11,NULL,&rect);
                    break;
                case 12:
                    SDL_RenderCopy(renderer,club_12,NULL,&rect);
                    break;
                case 13:
                    SDL_RenderCopy(renderer,club_13,NULL,&rect);
                    break;
            }
        }
        if(cardType =="spade"){
            switch(cardValue){
                case 1:
                    SDL_RenderCopy(renderer,spade_1,NULL,&rect);
                    break;
                case 2:
                    SDL_RenderCopy(renderer,spade_2,NULL,&rect);
                    break;
                case 3:
                    SDL_RenderCopy(renderer,spade_3,NULL,&rect);
                    break;
                case 4:
                    SDL_RenderCopy(renderer,spade_4,NULL,&rect);
                    break;
                case 5:
                    SDL_RenderCopy(renderer,spade_5,NULL,&rect);
                    break;
                case 6:
                    SDL_RenderCopy(renderer,spade_6,NULL,&rect);
                    break;
                case 7:
                    SDL_RenderCopy(renderer,spade_7,NULL,&rect);
                    break;
                case 8:
                    SDL_RenderCopy(renderer,spade_8,NULL,&rect);
                    break;
                case 9:
                    SDL_RenderCopy(renderer,spade_9,NULL,&rect);
                    break;
                case 10:
                    SDL_RenderCopy(renderer,spade_10,NULL,&rect);
                    break;
                case 11:
                    SDL_RenderCopy(renderer,spade_11,NULL,&rect);
                    break;
                case 12:
                    SDL_RenderCopy(renderer,spade_12,NULL,&rect);
                    break;
                case 13:
                    SDL_RenderCopy(renderer,spade_13,NULL,&rect);
                    break;
            }
        }
    }
    else{
        SDL_RenderCopy(renderer,cardBackTexture,NULL,&rect);
    }
}

void Card::destroyAlltexture(){
    SDL_DestroyTexture(diamond_1);
    SDL_DestroyTexture(diamond_2);
    SDL_DestroyTexture(diamond_3);
    SDL_DestroyTexture(diamond_4);
    SDL_DestroyTexture(diamond_5);
    SDL_DestroyTexture(diamond_6);
    SDL_DestroyTexture(diamond_7);
    SDL_DestroyTexture(diamond_8);
    SDL_DestroyTexture(diamond_9);
    SDL_DestroyTexture(diamond_10);
    SDL_DestroyTexture(diamond_11);
    SDL_DestroyTexture(diamond_12);
    SDL_DestroyTexture(diamond_13);
    SDL_DestroyTexture(heart_1);
    SDL_DestroyTexture(heart_2);
    SDL_DestroyTexture(heart_3);
    SDL_DestroyTexture(heart_4);
    SDL_DestroyTexture(heart_5);
    SDL_DestroyTexture(heart_6);
    SDL_DestroyTexture(heart_7);
    SDL_DestroyTexture(heart_8);
    SDL_DestroyTexture(heart_9);
    SDL_DestroyTexture(heart_10);
    SDL_DestroyTexture(heart_11);
    SDL_DestroyTexture(heart_12);
    SDL_DestroyTexture(heart_13);
    SDL_DestroyTexture(club_1);
    SDL_DestroyTexture(club_2);
    SDL_DestroyTexture(club_3);
    SDL_DestroyTexture(club_4);
    SDL_DestroyTexture(club_5);
    SDL_DestroyTexture(club_6);
    SDL_DestroyTexture(club_7);
    SDL_DestroyTexture(club_8);
    SDL_DestroyTexture(club_9);
    SDL_DestroyTexture(club_10);
    SDL_DestroyTexture(club_11);
    SDL_DestroyTexture(club_12);
    SDL_DestroyTexture(club_13);
    SDL_DestroyTexture(spade_1);
    SDL_DestroyTexture(spade_2);
    SDL_DestroyTexture(spade_3);
    SDL_DestroyTexture(spade_4);
    SDL_DestroyTexture(spade_5);
    SDL_DestroyTexture(spade_6);
    SDL_DestroyTexture(spade_7);
    SDL_DestroyTexture(spade_8);
    SDL_DestroyTexture(spade_9);
    SDL_DestroyTexture(spade_10);
    SDL_DestroyTexture(spade_11);
    SDL_DestroyTexture(spade_12);
    SDL_DestroyTexture(spade_13);
    SDL_DestroyTexture(cardBackTexture);
}