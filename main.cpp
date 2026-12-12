#include <iostream>
#include <string>
#include "dll.h"
#include "tree.h"

using namespace std;

const int LEBAR = 30;
const int TINGGI = 13;

// acak spawn dan gerak ikan NPC saat ikan pemain gerak, setelah ikan di makan.
unsigned int seed = 12345;
int nextRand(int maxVal) {
    seed = (seed * 1103515245 + 12345) % 2147483648;
    return (seed / 65536) % maxVal;
}

// bingkai sebagai aquarium dan status
void renderArena(ListIkan L, int playerX, int playerY, int playerBobot, string pesan) {
    // Bingkai atas
    cout << "+";
    for (int i = 0; i < LEBAR; i++) cout << "-";
    cout << "+" << endl;

    // Isi aquarium ikan
    for (int y = 0; y < TINGGI; y++) {
        cout << "|";
        for (int x = 0; x < LEBAR; x++) {
            if (x == playerX && y == playerY) {
                cout << "@";
            } else {
                addressDLL ikan = findIkanAt(L, x, y);
                if (ikan != NIL) {
                    cout << ikan->info.simbol;
                } else {
                    cout << " ";
                }
            }
        }
        cout << "|" << endl;
    }

    // Bingkai bawah
    cout << "+";
    for (int i = 0; i < LEBAR; i++) cout << "-";
    cout << "+" << endl;

    // informasi status, kontrol, dan legenda
    cout << "Pemain (@) | Posisi: (" << playerX << ", " << playerY << ") | Bobot: " << playerBobot << endl;
    cout << "Legenda: @ = Kamu | o = Kecil (<=6) | O = Sedang (<=10) | H = Besar (>10)" << endl;
    cout << "Kontrol: w (atas), s (bawah), a (kiri), d (kanan), q (keluar)" << endl;
    if (pesan != "") {
        cout << "Info: " << pesan << endl;
    }
    cout << "Pilih arah (w/a/s/d/q): ";
}

// gerakin semua ikan NPC di dalam DLL secara acak
void gerakSemuaIkan(ListIkan &L, int playerX, int playerY) {
    addressDLL P = L.first;
    while (P != NIL) {
        int arah = nextRand(5); // 0: diam, 1: atas, 2: bawah, 3: kiri, 4: kanan
        int nextX = P->info.x;
        int nextY = P->info.y;

        if (arah == 1 && nextY > 0) nextY--;
        else if (arah == 2 && nextY < TINGGI - 1) nextY++;
        else if (arah == 3 && nextX > 0) nextX--;
        else if (arah == 4 && nextX < LEBAR - 1) nextX++;

        // biar ikannya ga numpuk sama ikan lain
        if (findIkanAt(L, nextX, nextY) == NIL) {
            P->info.x = nextX;
            P->info.y = nextY;
        }
        P = P->next;
    }
}

// spawn ikan baru jika ada ikan yang dimakan
void spawnIkanBaru(ListIkan &L, BinTree tierTree, int idBaru, int playerX, int playerY) {
    int x, y;
    do {
        x = nextRand(LEBAR);
        y = nextRand(TINGGI);
    } while ((x == playerX && y == playerY) || findIkanAt(L, x, y) != NIL);

    int variasiBobot[5] = {3, 5, 8, 12, 15};
    int bobot = variasiBobot[nextRand(5)];
    char simbol = getSimbolByBobot(tierTree, bobot);

    Ikan baru = {idBaru, x, y, bobot, simbol};
    insertLast(L, allocateDLL(baru));
}

int main() {
    BinTree tierTree = NIL;
    insertBST(tierTree, {10, "Sedang", 'O'}); // root
    insertBST(tierTree, {6, "Kecil", 'o'});   // left
    insertBST(tierTree, {11, "Besar", 'H'});  // right

    ListIkan daftarIkan;
    createList(daftarIkan);

    // kondisi awal ikan di arena
    Ikan awal[] = {
        {1, 17, 2, 4, getSimbolByBobot(tierTree, 4)},   // o
        {2, 13, 3, 5, getSimbolByBobot(tierTree, 5)},   // o
        {3, 0,  8, 14, getSimbolByBobot(tierTree, 14)}, // H
        {4, 28, 8, 15, getSimbolByBobot(tierTree, 15)}, // H
        {5, 3,  9, 3, getSimbolByBobot(tierTree, 3)},   // o
        {6, 27, 9, 12, getSimbolByBobot(tierTree, 12)}, // H
        {7, 22, 10, 8, getSimbolByBobot(tierTree, 8)},  // O
        {8, 20, 12, 9, getSimbolByBobot(tierTree, 9)}   // O
    };

    int nextId = 1;
    for (int i = 0; i < 8; i++) {
        insertLast(daftarIkan, allocateDLL(awal[i]));
        nextId++;
    }

    // Status Awal Pemain
    int playerX = 15;
    int playerY = 6;
    int playerBobot = 6;
    char input;
    string pesan = "";
    bool gameOver = false;

    // game Loop
    while (!gameOver) {
        renderArena(daftarIkan, playerX, playerY, playerBobot, pesan);
        cin >> input;
        pesan = "";

        if (input == 'q' || input == 'Q') {
            cout << "Keluar dari permainan. Terima kasih!" << endl;
            break;
        }

        // update posisi pemain
        if ((input == 'w' || input == 'W') && playerY > 0) playerY--;
        else if ((input == 's' || input == 'S') && playerY < TINGGI - 1) playerY++;
        else if ((input == 'a' || input == 'A') && playerX > 0) playerX--;
        else if ((input == 'd' || input == 'D') && playerX < LEBAR - 1) playerX++;
        else { // jika tabrak dinding
            pesan = "Arah tidak valid atau mentok dinding!";
            continue;
        }

        // Cek tabrakan pemain dengan ikan sebelum ikan bergerak
        addressDLL target = findIkanAt(daftarIkan, playerX, playerY);
        if (target != NIL) {
            if (bisaDimakan(playerBobot, target->info.bobot)) {
                playerBobot += (target->info.bobot / 2) + 1;
                pesan = "Nyam! Kamu memakan ikan (" + string(1, target->info.simbol) + "). Bobot bertambah!";
                deleteNode(daftarIkan, target);
                spawnIkanBaru(daftarIkan, tierTree, nextId++, playerX, playerY);
            } else {
                renderArena(daftarIkan, playerX, playerY, playerBobot, "GAME OVER! Kamu dimakan ikan lebih besar!");
                cout << endl;
                gameOver = true;
                break;
            }
        }

        gerakSemuaIkan(daftarIkan, playerX, playerY);

        // cek tabrakan setelah ikan bergerak
        target = findIkanAt(daftarIkan, playerX, playerY);
        if (target != NIL) {
            if (bisaDimakan(playerBobot, target->info.bobot)) {
                playerBobot += (target->info.bobot / 2) + 1;
                pesan = "Nyam! Kamu memakan ikan (" + string(1, target->info.simbol) + "). Bobot bertambah!";
                deleteNode(daftarIkan, target);
                spawnIkanBaru(daftarIkan, tierTree, nextId++, playerX, playerY);
            } else {
                renderArena(daftarIkan, playerX, playerY, playerBobot, "GAME OVER! Kamu dimakan ikan lebih besar!");
                cout << endl;
                gameOver = true;
                break;
            }
        }
    }

    return 0;
}
