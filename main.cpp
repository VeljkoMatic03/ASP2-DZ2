#include <iostream>
#include <fstream>
#include "HashTable.h"
using namespace std;

void parse(string ist, HashTable& table, int& max, int& min){
    ifstream input(ist);
    string str;
    while(getline(input, str)){
        str += "\n";
        string info, num;
        int i = 0, key;
        while(str[i] != '\t')info += str[i++];
        i++;
        while(str[i]){
            num += str[i++];
        }
        key = stoi(num);
        if(key > max) max = key;
        if(key < min) min = key;
        table.insertKey(key, info);
    }
}

void simulate(HashTable& table, int n, int max, int min){
    for(int i = 0; i < n; i++){
        table.findKey(min + rand() % (max + 1 - min));
    }
    cout<<"\nUkupan broj simulacija: "<<n<<endl;
    cout<<"Prosecan broj pristupa pri neuspesnoj pretrazi: "<<table.avgAccessUnsuccess()<<endl;
    cout<<"Ukupan broj pristupa pri neuspesnoj pretrazi: "<<table.getUnsuccessSteps()<<endl;
}

void prviZadatak(bool flag = false, float ratio = 0, float avg = 0){
    AdressFunction* a = new BidirectionalLinearHashing(1);
    HashTable t(1, a);
    int max = 0, min = RAND_MAX;
    bool insertflag = false;
    while(true) {
        cout << "----- ZADATAK -----\n";
        cout << "Izaberite zeljenu opciju:\n";
        cout << "0. Terminacija programa\n";
        cout << "1. Formiranje hes tabele\n";
        cout << "2. Unos kljuceva u hes tabelu\n";
        cout << "3. Pretraga na zadati kljuc\n";
        cout << "4. Brisanje kljuca iz tabele\n";
        cout << "5. Ispis statistike tabele\n";
        cout << "6. Resetovanje statistike\n";
        cout << "7. Brisanje svih podataka iz tabele (bez statistike)\n";
        cout << "8. Dohvatanje velicine tabele i broja kljuceva u tabeli\n";
        cout << "9. Ispis tabele\n";
        cout << "10. Simulacija pretrage pomocu pseudoslucajnih kljuceva\n";
        cout << "Vas izbor: ";
        int choice;
        cin >> choice;
        while(choice < 0 or choice > 10){
            cout<<"\nNepravilan unos, molim Vas unesite korektnu vrednost: ";
            cin>>choice;
        }
        cout<<endl;
        if(choice == 0) return;
        else if(choice == 1){
            int n;
            cout<<"Unesite velicinu tabele: ";
            cin>>n;
            while(n < 1){
                cout<<"\nUnesite adekvatnu velicinu tabele: ";
                cin>>n;
            }
            int s;
            cout<<"\nUnesite pomeraj za bidirekciono linearno adresiranje: ";
            cin>>s;
            delete a;
            a = new BidirectionalLinearHashing(s);
            t = HashTable(n, a);
            cout<<"\nUspesno kreirana tabela\n";
        }
        else if(choice == 2){
            insertflag = true;
            cout<<"Izaberite metod unosa kljuceva: \n";
            cout<<"1. Unos preko standardnog ulaza\n";
            cout<<"2. Unos iz tekstualnog fajla\n";
            cout<<"Vas izbor: ";
            int choice;
            cin>>choice;
            while(choice < 1 or choice > 2){
                cout<<"\nUnesite ispravnu vrednost: ";
                cin>>choice;
            }
            if(choice == 1){
                cout<<"\nUnesite broj kljuceva koji unosite: ";
                int n;
                cin>>n;
                while(n < 0){
                    cout<<"\nUnesite prirodan broj: ";
                    cin>>n;
                }
                cout<<"\nUnosite kljuceve u formatu: broj string\n";
                for(int i = 0; i < n; i++){
                    cout<<"Unesite vrednost: ";
                    int key;
                    string info;
                    cin>>key>>info;
                    if(key > max) max = key;
                    if(key < min) min = key;
                    t.insertKey(key, info);
                    cout<<endl;
                }
                cout<<"Uspesno uneti kljucevi\n";
            }
            else if(choice == 2){
                cout<<"\nUnesite ime fajla iz kog citate: ";
                string s;
                cin>>s;
                parse(s, t, max, min);
                cout<<"Uspesno uneti kljucevi\n";
            }
        }
        else if(choice == 3){
            cout<<"Unesite kljuc po kom vrsite pretragu: ";
            int key;
            cin>>key;
            string* result = t.findKey(key);
            cout<<endl<<(result ? *result : "Neuspesna pretraga\n");
        }
        else if(choice == 4){
            cout<<"Unesite kljuc koji zelite da obrisete: ";
            int key;
            cin>>key;
            bool status = t.deleteKey(key);
            cout<<endl<<(status ? "Uspesno brisanje\n" : "Neuspesno brisanje\n");
        }
        else if(choice == 5){
            cout<<"---Statistika---\n";
            cout<<"Prosecan broj pristupa tabeli pri uspesnoj pretrazi: "<<t.avgAccessSuccess()<<endl;
            cout<<"Prosecan broj pristupa tabeli pri neuspesnoj pretrazi: "<<t.avgAccessUnsuccess()<<endl;
            cout<<"Popunjenost tabele u procentima: "<<t.fillRatio() * 100<<"%\n";
        }
        else if(choice == 6){
            cout<<"---Resetovanje statistike---\n";
            t.resetStatistics();
            min = RAND_MAX, max = 0;
            cout<<"Uspesno izvrseno\n";
        }
        else if(choice == 7){
            cout<<"Brisanje podataka iz tabele: \n";
            t.clear();
            cout<<"Uspesno obrisani podaci\n";
        }
        else if(choice == 8){
            cout<<"Velicina tabele: "<<t.tableSize()<<endl<<"Broj kljuceva: "<<t.keyCount()<<endl;
        }
        else if(choice == 9){
            cout<<"---Ispis tabele---\n";
            cout<<t;
        }
        else if(choice == 10){
            int n;
            cout<<"Unesite koliko pseudoslucajnih kljuceva zelite da se pretrazi: ";
            cin>>n;
            simulate(t, n, max, min);
        }
        if(flag){
            if((t.fillRatio() > ratio or (t.avgAccessUnsuccess() > avg or t.avgAccessSuccess() > avg)) and insertflag){
                HashTable t1(t.tableSize(), a);
                t1.copyTable(t);
                t.clear();
                t = HashTable(t1);
            }
            else if(t.fillRatio() < 0.2 and insertflag and t.tableSize() > 1){
                HashTable t1(t.tableSize() / 2, a);
                t1.copyTable(t);
                t.clear();
                t = t1;
            }
        }
    }
}

void menu(){
    cout<<"----- MENI -----\n";
    cout<<"Izaberite koju vrstu hes tabele zelite da testirate:\n";
    cout<<"0. Terminacija programa\n";
    cout<<"1. Staticka hes tabela\n";
    cout<<"2. Adaptivna hes tabela\n";
    cout<<"Vas izbor: ";
    int choice;
    cin>>choice;
    while(choice < 0 or choice > 2){
        cout<<"\nNepravilan unos, molim Vas unesite korektnu vrednost: ";
        cin>>choice;
    }
    if(choice == 0) return;
    if(choice == 1){
        prviZadatak();
        return;
    }
    else{
        cout<<"Unesite kriterijume za prosirenje tabele: \n";
        cout<<"Stepen popunjenosti (vrednost izmedju 0 i 1):";
        float ratio;
        cin>>ratio;
        while(ratio < 0 or ratio > 1){
            cout<<"Unesite adekvatne vrednosti:";
            cin>>ratio;
        }
        float avg;
        cout<<"Unesite prosecan broj pretraga preko koga ne sme da se ide: ";
        cin>>avg;
        prviZadatak(true, ratio, avg);
    }
    return;
}

int main() {
    menu();
    return 0;
}