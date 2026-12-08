#include "Esport.h"

//primitif turnamen
void createList(listTurnamen &t);
boolean isEmptyTurnamen(listTurnamen t);
adr_turnamen createElmTurnamen(turnamen x);
void insertTurnamen(listTurnamen &t, adr_turnamen p);
void deleteTurnamen(listTurnamen &t, adr_turnamen p);
adr_turnamen findTurnamen(listTurnamen t);

//primitif tim
adr_tim createElmTim(tim x);
void insertTim(adr_turnamen &t, adr_tim p);
void deleteTim(adr_turnamen &t, adr_tim p);
adr_tim findTim(adr_turnamen t);

//primitif player
adr_player createElmPlayer(player x);
void insertPlayer(adr_tim &t, adr_player p);
void deletePlayer(adr_tim &t, adr_player p);
adr_player findPlayer(adr_tim);

//print
void printAll(listTurnamen t);
void printTurnamenInfo(listTurnamen t);
void printOnlyTimName(listTurnamen t);
void printAllTim(listTurnamen t);
void printTeamPlayer(listTurnamen t);

//sort
void sortTurnamenByName(listTurnamen &t);
void sortTimName(listTurnamen &t);
void sortPlayerName(listTurnamen &t);
