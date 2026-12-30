#include "Esport.h"
#include <iostream>

using namespace std;

int hitungTanggal(date d){
    return d.tahun * 10000 + d.bulan * 100 + d.hari;
}

//deallocate pointer untuk delete procedure
void deallocateTurnamen(adr_turnamen p){
    if (p == nullptr){
        return ;
    }
    while (p->firstTim != nullptr){
        adr_tim q = p->firstTim;
        p->firstTim = q->next;
        deallocateTim(q);
    }
    delete p;
    p = nullptr;
}

void deallocateTim(adr_tim p){
    if (p == nullptr){
        return ;
    }
    while (p->firstPlayer != nullptr){
        adr_player q = p->firstPlayer;
        p->firstPlayer = q->next;
        deallocatePlayer(q);
    }
    delete p;
    p = nullptr;
}

void deallocatePlayer(adr_player p){
    delete p;
    p = nullptr;
}

//primitif turnamen
void createList(listTurnamen &t){
    t.firstTurnamen = nullptr;
}

bool isEmptyTurnamen(listTurnamen t){
    return t.firstTurnamen == nullptr;
}
adr_turnamen createElmTurnamen(turnamen x){
    adr_turnamen p = new elmTurnamen();
    p->info.nama = x.nama;
    p->info.jadwal = x.jadwal;
    p->info.game = x.game;
    p->next = nullptr;
    p->firstTim = nullptr;
    return p;
}
void insertTurnamen(listTurnamen &t, adr_turnamen p){
     if (isEmptyTurnamen(t)) {
        t.firstTurnamen = p;
    } else {
        adr_turnamen q = t.firstTurnamen;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}
void deleteTurnamen(listTurnamen &t, adr_turnamen p){
    if (isEmptyTurnamen(t)|| p == nullptr) {
        return;
    }
    if (t.firstTurnamen == p) {
        t.firstTurnamen = p->next;
    } else {
        adr_turnamen q = t.firstTurnamen;
        while (q->next != nullptr && q->next != p) {
            q = q->next;
        }
        if (q->next == nullptr){
            return;
        }
        q->next = p->next;
    }
    deallocateTurnamen(p);
}
adr_turnamen findTurnamen(listTurnamen t, string nama){
    adr_turnamen p = t.firstTurnamen;
    while (p != nullptr && p->info.nama != nama){
        p = p->next;
    }
    return p;
}

//primitif tim
adr_tim createElmTim(tim x){
    adr_tim p = new elmTim;
    p->info.id = x.id;
    p->info.nama = x.nama;
    p->next = nullptr;
    p->firstPlayer = nullptr;
    return p;
}

bool isEmptyTIm(adr_turnamen p){
    return p->firstTim == nullptr;
}
void insertTim(adr_turnamen &t, adr_tim p){
    if (isEmptyTIm(t)) {
        t->firstTim = p;
    } else {
        adr_tim q = t->firstTim;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}
void deleteTim(adr_turnamen &t, adr_tim p){
    if(isEmptyTIm(t)|| p == nullptr){
        return;
    }
    if(t->firstTim == p){
        t->firstTim = p->next;
    }else{
        adr_tim q = t->firstTim;
        while(q ->next != nullptr && q->next != p){
            q = q->next;
        }
        if (q ->next == nullptr){
            return;
        }
        q->next = p->next;
    }

    deallocateTim(p);
}
adr_tim findTim(adr_turnamen t, string id){
    adr_tim p = t->firstTim;
    while (p != nullptr && p->info.id != id){
        p = p->next;
    }
    return p;
}

//primitif player
adr_player createElmPlayer(player x){
    adr_player p = new elmPlayer;
    p->info.id = x.id;
    p->info.username = x.username;
    p->info.role = x.role;
    p->next = nullptr;
    return p;
}

bool isEmptyPlayer(adr_tim t){
    return t == nullptr || t->firstPlayer == nullptr;
}

void insertPlayer(adr_tim &t, adr_player p){
    if (t == nullptr || p == nullptr){
        return;
    }
    if (isEmptyPlayer(t)){
        t->firstPlayer = p;
    } else {
        adr_player q = t->firstPlayer;
        while (q->next != nullptr){
            q = q->next;
        }
        q->next = p;
    }
}

void deletePlayer(adr_tim &t, adr_player p){
    if (isEmptyPlayer(t) || p == nullptr){
        return;
    }
    if (t->firstPlayer == p){
        t->firstPlayer = p->next;
    } else {
        adr_player q = t->firstPlayer;
        while (q->next != nullptr && q->next != p){
            q = q->next;
        }
        if (q->next == nullptr){
            return;
        }
        q->next = p->next;
    }
    deallocatePlayer(p);
}

adr_player findPlayer(adr_tim t, string id){
    if (t == nullptr){
        return nullptr;
    }
    adr_player p = t->firstPlayer;
    while (p != nullptr && p->info.id != id){
        p = p->next;
    }
    return p;
}

//print
void printAll(listTurnamen t){
    if (t.firstTurnamen == nullptr){
        cout << "List turnamen kosong." << endl;
        return;
    }
    adr_turnamen p = t.firstTurnamen;
    int noTurnamen = 1;
    while (p != nullptr){
        cout << noTurnamen << ". Turnamen: " << p->info.nama
             << " | Game: " << p->info.game
             << " | Jadwal: " << p->info.jadwal.hari << "/"
             << p->info.jadwal.bulan << "/" << p->info.jadwal.tahun << endl;
        if (p->firstTim == nullptr){
            cout << "   (Belum ada tim)" << endl;
        } else {
            adr_tim q = p->firstTim;
            while (q != nullptr){
                cout << "   - Tim: " << q->info.nama << " (ID: " << q->info.id << ")" << endl;
                if (q->firstPlayer == nullptr){
                    cout << "       (Belum ada player)" << endl;
                } else {
                    adr_player r = q->firstPlayer;
                    while (r != nullptr){
                        cout << "       * " << r->info.username
                             << " (ID: " << r->info.id
                             << ", Role: " << r->info.role << ")" << endl;
                        r = r->next;
                    }
                }
                q = q->next;
            }
        }
        p = p->next;
        noTurnamen++;
        cout<<endl;
    }
}

void printTurnamenInfo(listTurnamen t){
    if (t.firstTurnamen == nullptr){
        cout << "List turnamen kosong." << endl;
        return;
    }
    adr_turnamen p = t.firstTurnamen;
    int no = 1;
    while (p != nullptr){
        cout << no << ". " << p->info.nama
             << " | Game: " << p->info.game
             << " | Jadwal: " << p->info.jadwal.hari << "/"
             << p->info.jadwal.bulan << "/" << p->info.jadwal.tahun << endl;
        p = p->next;
        no++;
    }
}

void printAllTim(listTurnamen t){
    if (t.firstTurnamen == nullptr){
        cout << "List turnamen kosong." << endl;
        return;
    }
    adr_turnamen p = t.firstTurnamen;
    bool adaTim = false;
    while (p != nullptr){
        cout << "Turnamen: " << p->info.nama << endl;
        if (p->firstTim == nullptr){
            cout << "   (Belum ada tim)" << endl;
        } else {
            adr_tim q = p->firstTim;
            while (q != nullptr){
                adaTim = true;
                cout << "   - " << q->info.nama << " (ID: " << q->info.id << ")" << endl;
                q = q->next;
            }
        }
        p = p->next;
    }
    if (!adaTim){
        cout << "Belum ada tim terdaftar di turnamen mana pun." << endl;
    }
}

void printTeamPlayer(listTurnamen t){
    if (t.firstTurnamen == nullptr){
        cout << "List turnamen kosong." << endl;
        return;
    }
    adr_turnamen p = t.firstTurnamen;
    bool adaTim = false;
    while (p != nullptr){
        adr_tim q = p->firstTim;
        while (q != nullptr){
            adaTim = true;
            cout << "Tim: " << q->info.nama
                 << " (ID: " << q->info.id
                 << ", Turnamen: " << p->info.nama << ")" << endl;
            if (q->firstPlayer == nullptr){
                cout << "   (Belum ada player)" << endl;
            } else {
                adr_player r = q->firstPlayer;
                while (r != nullptr){
                    cout << "   - " << r->info.username
                         << " (ID: " << r->info.id
                         << ", Role: " << r->info.role << ")" << endl;
                    r = r->next;
                }
            }
            q = q->next;
        }
        p = p->next;
    }
    if (!adaTim){
        cout << "Belum ada tim terdaftar di turnamen mana pun." << endl;
    }
}

//sort ascending
void sortTurnamenByJadwal(listTurnamen &t){
    adr_turnamen sorted = nullptr;
    adr_turnamen p = t.firstTurnamen;

    while(p != nullptr){
        adr_turnamen nextTurnamen = p->next;
        int pTime = hitungTanggal(p->info.jadwal);
        if(sorted == nullptr || pTime < hitungTanggal(sorted->info.jadwal)){
            p->next = sorted;
            sorted = p;
        }else{
            adr_turnamen q = sorted;
            while(q->next != nullptr && hitungTanggal(q->next->info.jadwal)<= pTime){
                q = q->next;
            }
            p->next = q->next;
            q->next =  p;
        }
        p = nextTurnamen;
    }
    t.firstTurnamen = sorted;
}
void sortTimId(adr_turnamen &t ){
    adr_tim sorted = nullptr;
    adr_tim p = t->firstTim;

    while (p != nullptr){
        adr_tim nextTim = p->next;
        if(sorted == nullptr || p->info.id <sorted->info.id){
            p->next = sorted ;
            sorted = p;
        }else{
            adr_tim q = sorted;
            while(q->next != nullptr && q->next->info.id <= p->info.id){
                q = q->next;
            }
            p->next = q->next;
            q->next = p;
        }
        p = nextTim;
    }
    t->firstTim = sorted;
}
void sortPlayerName(adr_tim &t){
    adr_player sorted = nullptr;
    adr_player p = t->firstPlayer;

    while(p!= nullptr){
        adr_player nextPlayer = p->next;
        if(sorted == nullptr || p->info.username < sorted->info.username){
            p->next = sorted;
            sorted = p;
        }else{
            adr_player q = sorted;
            while(q->next != nullptr && q->next->info.username <= p->info.username){
                q = q->next;
            }
            p->next = q->next;
            q->next = p;
        }
        p = nextPlayer;
    }
    t->firstPlayer = sorted;
}
