//
// Created by HP on 20/12/2023.
//

#ifndef ASP2DZ3_ADRESSFUNCTION_H
#define ASP2DZ3_ADRESSFUNCTION_H


class AdressFunction {
public:
    virtual int getAdress(int key, int adress, int attempt) =0;
};

class BidirectionalLinearHashing : public AdressFunction{
private:
    int s;
public:
    BidirectionalLinearHashing(int s):s(s){}
    int getAdress(int key, int adress, int attempt);
};

#endif //ASP2DZ3_ADRESSFUNCTION_H
