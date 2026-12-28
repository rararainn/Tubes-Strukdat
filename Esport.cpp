#include "Esport.h"
#include <iostream>

using namespace std;

//deallocate pointer untuk delete procedure
void deallocateTurnamen(adr_turnamen p){
    if (p == nullptr){
        return ;
    }
    while (p->firstPlayer != nullptr){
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

boolean isEmptyTurnamen(listTurnamen t){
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

    deallocateTim(p)
}
adr_tim findTim(adr_turnamen t, string id){
    adr_tim p = t->firstTim;
    while (p != nullptr && p->info.id != id){
        p = p->next;
    }
    return p;
}

//primitif player
adr_player createElmPlayer(player x);
void insertPlayer(adr_tim &t, adr_player p);
void deletePlayer(adr_tim &t, adr_player p);
adr_player findPlayer(adr_tim);

//print
void printAll(listTurnamen t);
void printTurnamenInfo(listTurnamen t);
void printAllTim(listTurnamen t);
void printTeamPlayer(listTurnamen t);

//sort ascending
void sortTurnamenByJadwal(listTurnamen &t){
    adr_turnamen sorted = nullptr;
    adr_turnamen p = t.firstTurnamen;

    while(p != nullptr){
        adr_turnamen nextTurnamen = p->next;
        if(sorted == nullptr || p->info.jadwal < sorted->info.jadwal){
            p->next = sorted;
            sorted = p;
        }else{
            adr_turnamen q = sorted;
            while(q->next != nullptr && q->next->info.jadwal<= p->info.jadwal){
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
            while(q->next != nullptr && q->info.id <= p->info.id){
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
        adr_tim nextPlayer = p->next;
        if(sorted == nullptr || p->info.username < sorted->info.username){
            p->next = sorted;
            sorted = p;
        }else{
            adr_player q = sorted;
            while(q->next != nullptr && q->info.username <= q->info.id){
                q = q->next;
            }
            p->next = q->next;
            q->next = p;
        }
        p = nextPlayer;
    }
    t->firstPlayer = sorted;
}
