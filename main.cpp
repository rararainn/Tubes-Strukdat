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
         << "14. Urutkan turnamen (jadwal)\n"
         << "15. Urutkan tim (ID)\n"
         << "16. Urutkan player (username)\n"
         << " 0. Keluar\n";
}

int main(){
    listTurnamen L;
    createList(L);
    int inp;

    do {
        tampilMenu();
        cout << "Pilihan: ";
        if (!(cin >> inp)){
           break;
        }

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

        case 10: printAll(L); break;
        case 11: printTurnamenInfo(L); break;
        case 12: printAllTim(L); break;
        case 13: printTeamPlayer(L); break;
        case 14:
            cout<<"Sort Jadwal Turnamen"<<endl;
            sortTurnamenByJadwal(L);
            printTurnamenInfo(L);
            break;

        case 15: {
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr) break;
            sortTimId(t);
            cout << "Tim sudah diurutkan." << endl;
            printAllTim(L);
            break;
        }
        case 16: {
            adr_turnamen t = pilihTurnamen(L);
            if (t == nullptr) break;
            adr_tim q = pilihTim(t);
            if (q == nullptr) break;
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

