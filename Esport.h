#ifndef ESPORT_H_INCLUDED
#define ESPORT_H_INCLUDED
#include <iostream>

using namespace std;
typedef struct elmTurnamen *adr_turnamen;
typedef struct elmPlayer *adr_player;
typedef struct elmTim *adr_tim;

struct date{
    int hari;
    int bulan;
    int tahun;
};
struct turnamen{
    string nama;
    date jadwal; // date
    string game;
};

struct tim{
    string nama;
    string id;
};

struct player{
    string id;
    string username;
    string role;
};

struct elmTurnamen{
    turnamen info;
    adr_turnamen next;
    adr_tim firstTim;
};

struct elmTim{
    adr_tim next;
    tim info;
    adr_player firstPlayer;
};

struct elmPlayer{
    adr_player next;
    player info;
};

struct listTurnamen{
    adr_turnamen firstTurnamen;
};
//jadwal
int hitungTanggal(date d);

//deallocate pointer untuk delete procedure
void deallocateTurnamen(adr_turnamen p);
void deallocateTim(adr_tim p);
void deallocatePlayer(adr_player p);

//primitif turnamen
void createList(listTurnamen &t);
bool isEmptyTurnamen(listTurnamen t);
adr_turnamen createElmTurnamen(turnamen x);
void insertTurnamen(listTurnamen &t, adr_turnamen p);
void deleteTurnamen(listTurnamen &t, adr_turnamen p);
adr_turnamen findTurnamen(listTurnamen t, string nama);

//primitif tim
adr_tim createElmTim(tim x);
bool isEmptyTIm(adr_turnamen p);
void insertTim(adr_turnamen &t, adr_tim p);
void deleteTim(adr_turnamen &t, adr_tim p);
adr_tim findTim(adr_turnamen t, string id);

//primitif player
adr_player createElmPlayer(player x);
bool isEmptyPlayer(adr_tim t);
void insertPlayer(adr_tim &t, adr_player p);
void deletePlayer(adr_tim &t, adr_player p);
adr_player findPlayer(adr_tim t, string id);

//print
void printAll(listTurnamen t);
void printTurnamenInfo(listTurnamen t);
void printAllTim(listTurnamen t);
void printTeamPlayer(listTurnamen t);

//sort
void sortTurnamenByJadwal(listTurnamen &t); // jadwal
void sortTimId(adr_turnamen &t); // id
void sortPlayerName(adr_tim &t);


#endif // ESPORT_H_INCLUDED
