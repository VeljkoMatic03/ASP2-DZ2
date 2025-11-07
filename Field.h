//
// Created by HP on 20/12/2023.
//

#ifndef ASP2DZ3_FIELD_H
#define ASP2DZ3_FIELD_H

#include <iostream>

using namespace std;

class Field {
private:
    string info;
    int key;
public:
    Field(string i, int k): info(i), key(k){}
    int getKey() const{
        return key;
    }
    string& getInfo(){
        return info;
    }
};


#endif //ASP2DZ3_FIELD_H
