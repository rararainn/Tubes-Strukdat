#include <iostream>
#include "Esport.h"
using namespace std;

adr_turnamen pilihTurnamen(listTurnamen t){
    if (isEmptyTurnamen(t)){
        cout << "List turnamen kosong." << endl;
        return nullptr;
    }
    string nama;
    cout << "Nama turnamen: ";
    getline(cin >> ws, nama);
    adr_turnamen p = findTurnamen(t, nama);
    if (p == nullptr){
         cout << "Turnamen tidak ditemukan." << endl;
    }
    return p;
}

adr_tim pilihTim(adr_turnamen t){
    if (isEmptyTIm(t)){
        cout << "Belum ada tim di turnamen ini." << endl;
        return nullptr;
    }
    string id;
    cout << "ID tim: ";
    cin >> id;
    adr_tim p = findTim(t, id);
    if (p == nullptr){
        cout << "Tim tidak ditemukan." << endl;
    }
    return p;
}

void init(listTurnamen &L){
    turnamen dataTurnamen[3] = {
        {"Piala Presiden", {15, 3, 2027}, "Mobile Legends"},
        {"Nusantara Cup", {10, 1, 2027}, "Valorant"},
        {"Bandung Major", {20, 2, 2027}, "Dota 2"}
    };
    string role[3][5] = {
        {"EXP Lane", "Jungler", "Mid Lane", "Gold Lane", "Roamer"},
        {"Duelist", "Initiator", "Controller", "Sentinel", "Flex"},
        {"Carry", "Midlaner", "Offlaner", "Soft Support", "Hard Support"}
    };
    string namaTim[8] = {"ONIC", "RRQ Hoshi", "Bigetron by Vitality",
                         "Paper Rex", "Team Vitality", "NRG",
                         "Team Liquid", "Team Falcons"};
    int turnamenTim[8] = {0, 0, 0, 1, 1, 1, 2, 2}; // tim ikut turnamen ke-

    string usnamePlayer[8][5] = {
        {"Lutpiii", "Kairi", "Sanz", "Kelra", "Kiboy"},
        {"Lynch", "Demonkite", "Rinz", "Sutsujin", "Idok"},
        {"Shogun", "Nnael", "Moreno", "Emann", "Finn"},
        {"something", "invy", "f0rsakeN", "d4v41", "Jinggg"},
        {"Derke", "Jamppi", "Sayonara", "PROFEK", "Chronicle"},
        {"mada", "brawk", "skuba", "keiko", "Ethan"},
        {"m1CKe", "Nisha", "Ace", "Boxi", "tOfu"},
        {"skiter", "Malr1ne", "ATF", "Cr1t-", "Sneyking"}
    };

    adr_turnamen t[3];
    for (int i = 0; i < 3; i++){
        t[i] = createElmTurnamen(dataTurnamen[i]);
        insertTurnamen(L, t[i]);
    }

    int noPlayer = 1;
    for (int i = 0; i < 8; i++){
        int k = turnamenTim[i];
        tim dataTim = {namaTim[i], "T" + to_string(i + 1)};
        adr_tim q = createElmTim(dataTim);
        insertTim(t[k], q);
        for (int j = 0; j < 5; j++){
            player dataPlayer = {"P" + to_string(noPlayer), usnamePlayer[i][j], role[k][j]};
            insertPlayer(q, createElmPlayer(dataPlayer));
            noPlayer++;
        }
    }
}

void tampilMenu(){
    cout << "\n===== MENU ESPORT =====\n"
         << " 1. Tambah turnamen\n"
         << " 2. Tambah tim\n"
         << " 3. Tambah player\n"
         << " 4. Hapus turnamen\n"
         << " 5. Hapus tim\n"
         << " 6. Hapus player\n"
         << " 7. Cari turnamen\n"
         << " 8. Cari tim\n"
         << " 9. Cari player\n"
         << "10. Tampilkan semua data\n"
         << "11. Tampilkan info turnamen\n"
         << "12. Tampilkan semua tim\n"
         << "13. Tampilkan tim dan player\n"
         << "14. Sort Turnamen by Jadwal\n"
         << "15. Sort Tim by ID\n"
         << "16. Sort Player by Username\n"
         << " 0. Keluar\n";
}

int main(){
    listTurnamen L;
    createList(L);
    init(L);
    int inp;

    do {
        tampilMenu();
        cout << "Pilihan: ";
        if (!(cin >> inp)){
           break;
        }
        cout<<endl;

        switch (inp){
        case 1: {
            cout << "=== Tambah Turnamen ==="<<endl;
            turnamen x;
            cout << "Nama turnamen: ";
            getline(cin >> ws, x.nama);
            if (findTurnamen(L, x.nama) != nullptr){
                cout << "Nama turnamen sudah ada." << endl;
                break;
            }

            cout << "Game: ";
            getline(cin >> ws, x.game);
            cout << "Hari: ";
            cin >> x.jadwal.hari;
            cout << "Bulan: ";
            cin >> x.jadwal.bulan;
            cout << "Tahun: ";
            cin >> x.jadwal.tahun;

            if (x.jadwal.hari < 1 || x.jadwal.hari > 31 ||
                x.jadwal.bulan < 1 || x.jadwal.bulan > 12 || x.jadwal.tahun < 1){
                cout << "Tanggal tidak valid." << endl;
                break;
            }
            insertTurnamen(L, createElmTurnamen(x));
            cout << "Turnamen ditambahkan." << endl;
            break;
        }

        case 2: {
            cout << "=== Tambah Tim ==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr){
               break;
            }

            tim x;
            cout << "ID tim: ";
            cin >> x.id;
            if (findTim(t, x.id) != nullptr){
                cout << "ID tim sudah dipakai." << endl;
                break;
            }

            cout << "Nama tim: ";
            getline(cin >> ws, x.nama);
            insertTim(t, createElmTim(x));
            cout << "Tim ditambahkan." << endl;
            break;
        }

        case 3: {
            cout << "=== Tambah Player ==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr){
              break;
            }
            adr_tim q = pilihTim(t);
            if (q == nullptr){
               break;
            }

            player x;
            cout << "ID player: ";
            cin >> x.id;
            if (findPlayer(q, x.id) != nullptr){
                cout << "ID player sudah dipakai." << endl;
                break;
            }

            cout << "Username: ";
            getline(cin >> ws, x.username);
            cout << "Role: ";
            getline(cin >> ws, x.role);
            insertPlayer(q, createElmPlayer(x));
            cout << "Player ditambahkan." << endl;
            break;
        }

        case 4: {
            cout << "=== Hapus Turnamen ==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr){
                break;
            }
            deleteTurnamen(L, t);
            cout << "Turnamen dihapus." << endl;
            break;
        }

        case 5: {
            cout << "=== Hapus Tim ==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr){
               break;
            }
            adr_tim q = pilihTim(t);
            if (q == nullptr){
               break;
            }
            deleteTim(t, q);
            cout << "Tim dihapus." << endl;
            break;
        }
        case 6: {
            cout << "=== Hapus Player ==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr){
                break;
            }
            adr_tim q = pilihTim(t);
            if (q == nullptr){
                break;
            }
            if (isEmptyPlayer(q)){
                cout << "Belum ada player di tim ini." << endl;
                break;
            }

            string id;
            cout << "ID player: ";
            cin >> id;
            adr_player r = findPlayer(q, id);
            if (r == nullptr){
                cout << "Player tidak ditemukan." << endl;
            }else{
                deletePlayer(q, r);
                cout << "Player dihapus." << endl;
            }
            break;
        }

        case 7: {
            cout << "=== Cari Turnamen ==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr) break;
            cout << "Ditemukan: " << t->info.nama << " | Game: " << t->info.game
                 << " | Jadwal: " << t->info.jadwal.hari << "/"
                 << t->info.jadwal.bulan << "/" << t->info.jadwal.tahun << endl;
            break;
        }
        case 8: {
            cout << "=== Cari Tim ==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr){
               break;
            }
            adr_tim q = pilihTim(t);
            if (q != nullptr){
                cout << "Ditemukan: " << q->info.nama << endl;
            }
            break;
        }
         case 9: {
             cout << "=== Cari Player ==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr) {
              break;
            }
            adr_tim q = pilihTim(t);
            if (q == nullptr){
              break;
            }
            if (isEmptyPlayer(q)){
                cout << "Belum ada player di tim ini." << endl;
                break;
            }
            string id;
            cout << "ID player: ";
            cin >> id;
            adr_player r = findPlayer(q, id);
            if (r == nullptr){
                cout << "Player tidak ditemukan." << endl;
            }else{
                cout << "Ditemukan: " << r->info.username
                     << " | Role: " << r->info.role << endl;
            }
            break;
        }

        case 10:{
            cout<<"===Tampilkan Semua Data==="<<endl;
            printAll(L);
            break;
        }


        case 11:{
            cout<<"===Tampilkan Info Turnamen==="<<endl;
            printTurnamenInfo(L);
            break;
        }

        case 12:{
            cout<<"===Tampilkan Semua Tim==="<<endl;
            printAllTim(L);
            break;
        }

        case 13:{
            cout<<"===Tampilkan Semua Player==="<<endl;
            printTeamPlayer(L);
            break;
        } ;
        case 14:{
            cout<<"===Sort Jadwal Turnamen==="<<endl;
            sortTurnamenByJadwal(L);
            printTurnamenInfo(L);
            break;
        }
            ;

        case 15: {
            cout<<"===Sort Tim by ID==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr) {
               break;
            }
            sortTimId(t);
            cout << "Tim sudah diurutkan." << endl;
            printAllTim(L);
            break;
        }
        case 16: {
            cout<<"===Sort Player By Username==="<<endl;
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr) {
                break;
            }
            adr_tim q = pilihTim(t);
            if (q == nullptr) {
                break;
            }
            sortPlayerName(q);
            cout << "Player sudah diurutkan." << endl;
            printTeamPlayer(L);
            break;
        }
        case 0: break;
        default: cout << "inp tidak valid." << endl;
        }
    } while (inp != 0);

        while (!isEmptyTurnamen(L)){
        deleteTurnamen(L, L.firstTurnamen);
    }
    return 0;
}

