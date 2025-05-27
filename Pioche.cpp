#include "Pioche.h"

Pioche::Pioche(){

}

void Pioche::draw(SDL_Renderer *renderer){//commencons par la partie à une pioche
    for(int i = cards.size() - 1; i >= 0; i--){//important pour que les cartes visibles soient bien disposés quoi
        if(i < leftCursor){
            cards[i].setRect(cardBackRect);
            cards[i].draw(renderer,false);
        }
        else{
            if(!cards[i].getMoveBooleen()){
                cards[i].setRect(cardToMOveRect);
                cards[i].draw(renderer,true);
            }
            else{
                cards[i].draw(renderer,true);
            }
        }
    }

}

void Pioche::update(){
    for(int i = 0; i < cards.size(); i++){
        cards[i].update();
    }
}

void Pioche::addCardToPile(std::string cardtype,int cardvalue){
    cards.emplace_back(Card(cardBackRect.x,cardBackRect.y,cardtype,cardvalue));
}

void Pioche::activatePiocheSlide(int x, int y){
    for(int i = leftCursor; i < cards.size(); i++){//on commence à partir des cartes visibles
        cards[i].activateSlide(x,y,0);
        if(cards[i].getMoveBooleen()){//c'est pour eviter de deplacer plusieurs piles
            break;
        }
    }
    //active la pioche dont dimunie la valeur de leftcursor
    if(x > cardBackRect.x && x < cardBackRect.x + cardBackRect.w && y > cardBackRect.y && y < cardBackRect.y + cardBackRect.h){
        if(leftCursor < 0){
            leftCursor = cards.size();//on ramene toutes les cartes à la position de depart
        }
        else{
            leftCursor--;//on libère une autre carte qui sera affichée
        }  
    }
}

void Pioche::slidePiocheCard(int x, int y){
    for(int i = 0; i < cards.size(); i++){
        if(cards[i].getMoveBooleen()){
            cards[i].slide(x,y);//on ne deplace qu'une seule carte la carte qui a été choisie
        }
    }
}

Pioche::~Pioche(){

}

void Pioche::desactivatePiocheSlide(Pile& pile1,Pile& pile2,Pile& pile3,Pile& pile4,Pile& pile5,Pile& pile6,Pile& pile7,Pile& p1,Pile& p2,Pile& p3,Pile& p4, SDL_Renderer *renderer){
    for(int i = cards.size() - 1; i >= 0; i--){
        if(cards[i].getMoveBooleen()){
            bool intersectionRealised = false;
                if(!pile1.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile1.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile1.getAllCards()->back().getCardColor() && pile1.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        pile1.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            
           
                if(!pile2.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile2.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile2.getAllCards()->back().getCardColor() && pile2.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        pile2.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            
            
                if(!pile3.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile3.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile3.getAllCards()->back().getCardColor() && pile3.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        pile3.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            
            
                if(!pile4.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile4.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile4.getAllCards()->back().getCardColor() && pile4.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        pile4.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            
            
                if(!pile5.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile5.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile5.getAllCards()->back().getCardColor() && pile5.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        pile5.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            
            
                if(!pile6.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile6.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile6.getAllCards()->back().getCardColor() && pile6.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        pile6.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            
            
                if(!pile7.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile7.getAllCards()->back().getRect())){
                    if(cards[i].getCardColor() != pile7.getAllCards()->back().getCardColor() && pile7.getAllCards()->back().getCardValue() - 1 == cards[i].getCardValue()){
                        intersectionRealised = true;
                        pile7.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            
            if(cards[i].getCardValue() == 13){//la carte soit un K
                if(pile1.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile1.getPileRect())){
                    intersectionRealised = true;
                    pile1.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(pile2.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile2.getPileRect())){
                    intersectionRealised = true;
                    pile2.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(pile3.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile3.getPileRect())){
                    intersectionRealised = true;
                    pile3.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(pile4.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile4.getPileRect())){
                    intersectionRealised = true;
                    pile4.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(pile5.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile5.getPileRect())){
                    intersectionRealised = true;
                    pile5.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(pile6.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile6.getPileRect())){
                    intersectionRealised = true;
                    pile6.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(pile7.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),pile7.getPileRect())){
                    intersectionRealised = true;
                    pile7.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
            }
            
            if(!p1.getAllCards()->empty() && SDL_HasIntersection(p1.getAllCards()->back().getRect(),cards[i].getRect())){
                    if(p1.getAllCards()->back().getCardColor() == cards[i].getCardColor() && cards[i].getCardValue() - 1 == p1.getAllCards()->back().getCardValue()){
                        intersectionRealised = true;
                        p1.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
            }
            if(!p2.getAllCards()->empty() && SDL_HasIntersection(p2.getAllCards()->back().getRect(),cards[i].getRect())){
                    if(p2.getAllCards()->back().getCardColor() == cards[i].getCardColor() && cards[i].getCardValue() - 1 == p2.getAllCards()->back().getCardValue()){
                        intersectionRealised = true;
                        p2.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            if(!p3.getAllCards()->empty() && SDL_HasIntersection(p3.getAllCards()->back().getRect(),cards[i].getRect())){
                    if(p3.getAllCards()->back().getCardColor() == cards[i].getCardColor() && cards[i].getCardValue() - 1 == p3.getAllCards()->back().getCardValue()){
                        intersectionRealised = true;
                        p3.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
                }
            if(!p4.getAllCards()->empty() && SDL_HasIntersection(p4.getAllCards()->back().getRect(),cards[i].getRect())){
                    if(p4.getAllCards()->back().getCardColor() == cards[i].getCardColor() && cards[i].getCardValue() - 1 == p4.getAllCards()->back().getCardValue()){
                        intersectionRealised = true;
                        p4.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                        cards.erase(cards.begin() + i);
                    }
            }
            if(cards[i].getCardValue() == 1){
                if(p1.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p1.getPileRect())){
                    intersectionRealised = true;
                    p1.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(p2.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p2.getPileRect())){
                    intersectionRealised = true;
                    p2.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(p3.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p3.getPileRect())){
                    intersectionRealised = true;
                    p3.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);
                }
                if(p4.getAllCards()->empty() && SDL_HasIntersection(cards[i].getRect(),p4.getPileRect())){
                    intersectionRealised = true;
                    p4.addCardToPile(cards[i].getCardType(),cards[i].getCardValue());
                    cards.erase(cards.begin() + i);

                }    
            }
            if(!intersectionRealised){
                cards[i].beginComeBack();
                cards[i].desactivateSlide();
            }
            continue;//on arrete d'executer la boucle vu qu'on aura trouve la seule carte qui est deplacable dans la pioche
        }
    }
}

