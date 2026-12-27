#include "Esport.h"
#include <iostream>

using namespace std;

//deallocate pointer untuk delete procedure
void deallocateTurnamen(adr_turnamen p){
    delete p;
    p = nullptr;
}
void deallocateTim(adr_tim p){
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
    if (isEmptyTurnamen(t)) {
        return nullptr;
    }
    if (t.firstTurnamen == p) {
        t.firstTurnamen = p->next;
    } else {
        adr_turnamen q = t.firstTurnamen;
        while (q->next != nullptr && q->next != p) {
            q = q->next;
        }
        if (q->next == nullptr){
            return nullptr;
        }
        q->next = p->next;
    }
    p->next = nullptr;
}
adr_turnamen findTurnamen(listTurnamen t){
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

}
void deleteTim(adr_turnamen &t, adr_tim p){

}
adr_tim findTim(adr_turnamen t){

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

//sort
void sortTurnamenByJadwal(listTurnamen &t);
void sortTimId(listTurnamen &t);
void sortPlayerName(listTurnamen &t);
