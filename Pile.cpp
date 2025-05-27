#include "Pile.h"

Pile::Pile(int x, int y, int nbr,int space){
    xPos = x;
    yPos = y;
    number = nbr;
    mask = nbr - 1;
    pileRect.x = x;
    pileRect.y = y;
    ySpaceBetweenCard = space;
}

void Pile::addCardToPile(std::string cardtype,int cardvalue){
    if(cards.size() == 0){
        cards.emplace_back(Card(xPos,yPos,cardtype,cardvalue));//place le premier element de la carte
    }
    else{
        cards.emplace_back(Card(xPos, cards.back().getRect()->y + ySpaceBetweenCard,cardtype,cardvalue));//place la nouvelle carte à 20px de l'avant dernière carte
    }
}

void Pile::drawPile(SDL_Renderer *renderer){
    if(ySpaceBetweenCard == 0){//pour les piles speciales on affiche juste la dernière carte
        if(!cards.empty())//dessine si ce n'est pas vide pour eviter les crash
            cards.back().draw(renderer,true);
    }
    else{
        for(int i = 0; i < cards.size(); i++){
            if(!cards[i].getMoveBooleen()){
                if(i < mask){
                    cards[i].draw(renderer,false);
                }
                else{
                    cards[i].draw(renderer,true);
                }
            }
        }
    }
}

void Pile::update(){
    for(int i = 0; i < cards.size(); i++){
        cards[i].update();
    }
}

void Pile::activatePileSlide(int x, int y){//le but c'est que le deplacement de carte ne soit activé que si le curseur se trouve uniquement  sur la partie visible d'une carte excepté la dernière carte
    if(mask < 0)///on va tester un truc si mask n'est pas remis à zero, lorsque cette valeur est négative, cela signifie que je ne epeux plus deplace de cartes dans les piles ou mask possède une valeur négative
        mask = 0;
    for(int i = mask; i < cards.size(); i++){//on n'active que pour les cartes visibles dont on ne commence que par la ou c'est affiché
        if(i == cards.size() - 1){///si c'est la dernière carte on appele la fonction différenment
            cards[i].activateSlide(x, y, 0);//params = 0 active l'execution de la fonction pour la dernière carte uniquement
        }
        else{
            if(cards[i].activateSlide(x, y, ySpaceBetweenCard)){
                for(int j = i + 1; j < cards.size(); j++){//cette manoeuvre c'est pour pouvoir forcer le deplacement de plusieurs cartes, cela va entrainer le deplacement des autres cartes qui suivent 
                    cards[j].ForceSlide(x,y);
                }
            }
        }
    }
}

void Pile::slide(int x, int y){
    for(int i = 0; i < cards.size(); i++){
        cards[i].slide(x, y);
    }
}

std::vector<Card>* Pile::getAllCards(){
    return &cards;
}

SDL_Rect* Pile::getPileRect(){
    return &pileRect;
}

Pile::~Pile(){

}

void Pile::drawHeldCards(SDL_Renderer *renderer,Pile& pile1,Pile& pile2,Pile& pile3,Pile& pile4,Pile& pile5,Pile& pile6){
    for(int i = 0; i < cards.size(); i++){
        if(cards[i].getMoveBooleen()){
            cards[i].draw(renderer,true);
        }
    }
    for(int i = 0; i < pile1.getAllCards()->size(); i++){
        if((*pile1.getAllCards())[i].getMoveBooleen()){
            (*pile1.getAllCards())[i].draw(renderer,true);
        }
    }
    for(int i = 0; i < pile2.getAllCards()->size(); i++){
        if((*pile2.getAllCards())[i].getMoveBooleen()){
            (*pile2.getAllCards())[i].draw(renderer,true);
        }
    }
    for(int i = 0; i < pile3.getAllCards()->size(); i++){
        if((*pile3.getAllCards())[i].getMoveBooleen()){
            (*pile3.getAllCards())[i].draw(renderer,true);
        }
    }
    for(int i = 0; i < pile4.getAllCards()->size(); i++){
        if((*pile4.getAllCards())[i].getMoveBooleen()){
            (*pile4.getAllCards())[i].draw(renderer,true);
        }
    }
    for(int i = 0; i < pile5.getAllCards()->size(); i++){
        if((*pile5.getAllCards())[i].getMoveBooleen()){
            (*pile5.getAllCards())[i].draw(renderer,true);
        }
    }
    for(int i = 0; i < pile6.getAllCards()->size(); i++){
        if((*pile6.getAllCards())[i].getMoveBooleen()){
            (*pile6.getAllCards())[i].draw(renderer,true);
        }
    }
}

void Pile::desactivatePileSlide(Pile& pile1,Pile& pile2,Pile& pile3,Pile& pile4,Pile& pile5,Pile& pile6,Pile& p1,Pile& p2,Pile& p3,Pile& p4, SDL_Renderer *renderer){//il doit avoir collision avec la dernière carte d'une pile pas avec toutes les cartes de la pile
    bool mustReduceMaskValue = false;//booleen pour savoir si on doit oui ou non reduire la valeur de mask
    for(int i = 0; i < cards.size(); i++){
        if(cards[i].getMoveBooleen()){
            bool intersectionRealised = false;
                if(!pile1.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile1.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile1.getAllCards()->back().getCardColor() && pile1.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        if(i == cards.size() - 1){//est ce la dernière carte
                            pile1.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile1.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                    }
                }
                if(!pile2.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile2.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile2.getAllCards()->back().getCardColor() && pile2.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        if(i == cards.size() - 1){
                            pile2.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile2.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                    }
                }

                if(!pile3.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile3.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile3.getAllCards()->back().getCardColor() && pile3.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        if(i == cards.size() - 1){
                            pile3.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile3.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                    }
                }
                if(SDL_HasIntersection(cards[i].getRect(),pile4.getAllCards()->back().getRect())){
                    if(!pile4.getAllCards()->empty() && cards[i].getCardColor() != pile4.getAllCards()->back().getCardColor() && pile4.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        if(i == cards.size() - 1){
                            pile4.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile4.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                    }
                }
                if(SDL_HasIntersection(cards[i].getRect(),pile5.getAllCards()->back().getRect())){
                    if(!pile5.getAllCards()->empty() && cards[i].getCardColor() != pile5.getAllCards()->back().getCardColor() && pile5.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        if(i == cards.size() - 1){
                            pile5.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile5.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                    }
                }
                if(SDL_HasIntersection(cards[i].getRect(),pile6.getAllCards()->back().getRect())){
                    if(!pile6.getAllCards()->empty() && cards[i].getCardColor() != pile6.getAllCards()->back().getCardColor() && pile6.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        if(i == cards.size() - 1){
                            pile6.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile6.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                    }
                }
            if(!p1.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p1.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() == p1.getAllCards()->back().getCardColor() && p1.getAllCards()->back().getCardValue() + 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        p1.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        if(i == mask){
                            mask -= 1;
                        }
                    }
            }
            if(!p2.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p2.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() == p2.getAllCards()->back().getCardColor() && p2.getAllCards()->back().getCardValue() + 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        p2.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        if(i == mask){
                            mask -= 1;
                        }
                    }
            }
            if(!p3.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p3.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() == p3.getAllCards()->back().getCardColor() && p3.getAllCards()->back().getCardValue() + 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        p3.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        if(i == mask){
                            mask -= 1;
                        }
                    }
            }
            if(!p4.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p4.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() == p4.getAllCards()->back().getCardColor() && p4.getAllCards()->back().getCardValue() + 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        p4.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        if(i == mask){
                            mask -= 1;
                        }
                    }
            }
            if(cards[i].getCardValue() == 13){//la carte soit un K
                if(pile1.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile1.getPileRect())){
                    intersectionRealised = true;
                    if(i == cards.size() - 1){
                            pile1.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile1.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                }
                if(pile2.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile2.getPileRect())){
                    intersectionRealised = true;
                    if(i == cards.size() - 1){
                            pile2.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile2.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                }
                if(pile3.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile3.getPileRect())){
                    intersectionRealised = true;
                    if(i == cards.size() - 1){
                            pile3.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile3.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                }
                if(pile4.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile4.getPileRect())){
                    intersectionRealised = true;
                    if(i == cards.size() - 1){
                            pile4.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile4.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                }
                if(pile5.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile5.getPileRect())){
                    intersectionRealised = true;
                    if(i == cards.size() - 1){
                            pile5.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mask -= 1;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile5.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                }
                if(pile6.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile6.getPileRect())){
                    intersectionRealised = true;
                    if(i == cards.size() - 1){
                            pile6.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                            mustReduceMaskValue = true;
                        }
                        else{
                            if(i == mask){
                                mask -= 1;
                            }
                            for(int j = i; j < cards.size(); j++){//gere le deplacement multiple de carte
                                pile6.addCardToPile(cards[j].getCardType(),cards[j].getCardValue());
                            }
                            break;//puisque qu'on a fini de deplacer toutes les cartes du jeu, on quitte la boucle
                        }
                }
            }
            if(cards[i].getCardValue() == 1){
                if(p1.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p1.getPileRect())){
                    intersectionRealised = true;
                    p1.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    if(i == mask){
                        mask -= 1;
                    }
                }
                if(p2.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p2.getPileRect())){
                    intersectionRealised = true;
                    p2.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    if(i == mask){
                        mask -= 1;
                    }
                }
                if(p3.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p3.getPileRect())){
                    intersectionRealised = true;
                    p3.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    if(i == mask){
                        mask -= 1;
                    }
                }
                if(p4.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p4.getPileRect())){
                    intersectionRealised = true;
                    p4.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    if(i == mask){
                        mask -= 1;
                    }
                }
                
            }
            if(!intersectionRealised){
                cards[i].beginComeBack();
                cards[i].desactivateSlide();
            }
        }
    }
    for(int i = cards.size()- 1; i >= 0; i--){
        if(cards[i].getMoveBooleen()){
            cards.erase(cards.begin() + i);
        }
    }
}