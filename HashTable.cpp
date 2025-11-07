//
// Created by HP on 20/12/2023.
//

#include "HashTable.h"

Field* HashTable::empty = new Field("EMPTY", -1);
Field* HashTable::deleted = new Field("EMPTY", -2);

int HashTable::adress(int key) {
    return key%capacity;
}

string* HashTable::findKey(int key){
    int adr = adress(key);
    if(table[adr] == empty) {
        unsuccess++, unsuccessSteps++;
        return nullptr;
    }
    if(table[adr] != deleted and table[adr]->getKey() == key){
        return &(table[adr]->getInfo());
    }
    int cnt = 0, newadr;
    while(cnt < capacity){
        newadr = adrfun->getAdress(key, adr, cnt);
        if(newadr >= capacity) newadr = newadr - capacity;
        if(newadr < 0) newadr = capacity + newadr;
        //newadr = newadr % capacity;
        if(table[newadr] == empty) {
            unsuccess++, unsuccessSteps += (cnt + 2);
            return nullptr;
        }
        if(table[newadr] != deleted and table[newadr]->getKey() == key){
            return &(table[newadr]->getInfo());
        }
        cnt++;
        //adr = newadr;
    }
    unsuccess++, unsuccessSteps += (cnt);
    return nullptr;
}

bool HashTable::insertKey(int key, string s){
    if(findKey(key) != nullptr) return false;
    if(currSize == capacity) return false;
    int adr = adress(key);
    if(table[adr] == empty or table[adr] == deleted){
        table[adr] = new Field(s, key);
        currSize++, successSteps++, success++;
        return true;
    }
    int cnt = 0, newadr;
    while(cnt < capacity){
        newadr = adrfun->getAdress(key, adr, cnt);
        if(newadr >= capacity) newadr = newadr - capacity;
        if(newadr < 0) newadr = capacity + newadr;
        //newadr = newadr % capacity;
        if(table[newadr] == empty or table[newadr] == deleted){
            table[newadr] = new Field(s, key);
            currSize++, success++, successSteps += (cnt + 2);
            return true;
        }
        //adr = newadr;
        cnt++;
    }
    return false;
}

bool HashTable::deleteKey(int key){
    if(currSize == 0) return false;
    int adr = adress(key);
    if(table[adr] == empty or table[adr] == deleted) {
        unsuccessSteps++, unsuccess++;
        return false;
    }
    if(table[adr]->getKey() == key){
        table[adr] = deleted;
        success--, successSteps--, currSize--;
        return true;
    }
    int newadr, cnt = 1;
    while(cnt < capacity){
        newadr = adrfun->getAdress(key, adr, cnt);
        if(newadr >= capacity) newadr = newadr - capacity;
        if(newadr < 0) newadr = capacity + newadr;
        //newadr = newadr % capacity;
        if(table[newadr] == empty or table[newadr] == deleted) {
            unsuccess++, unsuccessSteps += cnt + 1;
            return false;
        }
        if(table[newadr]->getKey() == key){
            success--, successSteps -= cnt + 1, currSize--;
            table[newadr] = deleted;
            return true;
        }
        //adr = newadr;
        cnt++;
    }
    unsuccess++, unsuccessSteps += cnt;
    return false;
}

float HashTable::avgAccessSuccess(){
    return successSteps/ (float)success;
}

float HashTable::avgAccessUnsuccess(){
    return unsuccessSteps/ (float)unsuccess;
}

void HashTable::resetStatistics(){
    unsuccess = 0, unsuccessSteps = 0;
}

void HashTable::clear(){
    for(int i = 0; i < capacity; i++){
        if(table[i] != empty and table[i] != deleted){
            delete table[i];
            table[i] = empty;
        }
    }
    currSize = 0;
    success = 0;
    successSteps = 0;
}

int HashTable::keyCount() const{
    return currSize;
}

int HashTable::tableSize() const{
    return capacity;
}

ostream& operator<<(ostream& os, const HashTable& t){
    os<<"Ulaz\tInformacioni sadrzaj\n";
    for(int i = 0; i < t.tableSize(); i++){
        os<<i+1<<"\t"<<t.table[i]->getInfo()<<endl;
    }
    return os;
}

double HashTable::fillRatio(){
    return keyCount()/(double)tableSize();
}