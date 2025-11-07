//
// Created by HP on 20/12/2023.
//

#ifndef ASP2DZ3_HASHTABLE_H
#define ASP2DZ3_HASHTABLE_H
#include <iostream>
#include "Field.h"
#include "AdressFunction.h"

using namespace std;


class HashTable {
private:
    Field** table;
    int capacity;
    int currSize;
    static Field* empty;
    static Field* deleted;
    AdressFunction* adrfun;
    int success = 0;
    int unsuccess = 0;
    int successSteps = 0;
    int unsuccessSteps = 0;
public:
    HashTable(int size, AdressFunction* adr): capacity(size), currSize(0), adrfun(adr){
        table = new Field*[size];
        for(int i = 0; i < this->capacity; i++){
            table[i] = empty;
        }
    }
    HashTable(const HashTable& t){
        capacity = 2 * t.capacity;
        currSize = 0;
        adrfun = t.adrfun;
        success = successSteps = 0;
        unsuccess = unsuccessSteps = 0;
        table = new Field*[capacity];
        for(int i = 0; i < this->capacity; i++){
            table[i] = empty;
        }
        for(int i = 0; i < t.capacity; i++){
            if(t.table[i] != empty and t.table[i] != deleted){
                insertKey(t.table[i]->getKey(), t.table[i]->getInfo());
                delete t.table[i];
            }
        }
    }
    void copyTable(const HashTable& t){
        for(int i = 0; i < t.capacity; i++){
            if(t.table[i] != empty and t.table[i] != deleted){
                insertKey(t.table[i]->getKey(), t.table[i]->getInfo());
            }
        }
    }
    int adress(int key);
    string* findKey(int key);
    bool insertKey(int key, string s);
    bool deleteKey(int key);
    float avgAccessSuccess();
    float avgAccessUnsuccess();
    void resetStatistics();
    void clear();
    int keyCount() const;
    int tableSize() const;
    friend ostream& operator<<(ostream& os, const HashTable& t);
    double fillRatio();
    int getUnsuccessSteps() const{
        return unsuccessSteps;
    }
};


#endif //ASP2DZ3_HASHTABLE_H
