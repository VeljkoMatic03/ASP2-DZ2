//
// Created by HP on 20/12/2023.
//

#include "AdressFunction.h"

int BidirectionalLinearHashing::getAdress(int key, int adress, int attempt){
    int i = attempt + 1;
    if (i % 2 == 1){
        return (adress + i * s);
    }
    return (adress - (i - 1) * s);
}