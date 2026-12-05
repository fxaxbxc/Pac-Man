#include <ncurses.h>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

using namespace std;

// Mengatur konfigurasi permainan
const int LEBAR = 31;
const int TINGGI = 21;
const int JUMLAH_HANTU = 4;

// Menyimpan isi labirin
char labirin[TINGGI][LEBAR];

// Menyimpan posisi Pac-Man
int pemainX, pemainY;

// Menyimpan posisi empat hantu
int hantuX[JUMLAH_HANTU];
int hantuY[JUMLAH_HANTU];

// Menyimpan informasi permainan
int skor = 0;
int nyawa = 3;
int sisaTitik = 0;
int statusPermainan = 0;
bool berjalan = true;
bool mulutTerbuka = true;

void pauseGame();

// Mengatur warna setiap hantu
int warnaHantu[JUMLAH_HANTU] = {
    3, 4, 5, 7
};

// Menentukan simbol setiap hantu
char simbolHantu[JUMLAH_HANTU] = {
    'R', 'P', 'B', 'O'
};

// Konfigurasi leaderboard
const int MAKS_SKOR = 100;

int jumlahSkor = 0;

string namaPemain[MAKS_SKOR];
int skorPemain[MAKS_SKOR];

// Menentukan posisi awal Pac-Man dan empat hantu
void resetPositions() {

    // Posisi Pac-Man
    pemainX = 1;
    pemainY = 1;

    // Posisi empat hantu
    hantuX[0] = 13;
    hantuY[0] = 9;

    hantuX[1] = 14;
    hantuY[1] = 9;

    hantuX[2] = 16;
    hantuY[2] = 9;

    hantuX[3] = 17;
    hantuY[3] = 9;
}

// Mengatur warna yang digunakan dalam permainan
void initializeColors() {

    if (!has_colors()) return;

    start_color();
    use_default_colors();

    init_pair(1, COLOR_BLUE, -1);
    init_pair(2, COLOR_YELLOW, -1);
    init_pair(3, COLOR_RED, -1);
    init_pair(4, COLOR_MAGENTA, -1);
    init_pair(5, COLOR_CYAN, -1);
    init_pair(6, COLOR_WHITE, -1);
    init_pair(7, COLOR_GREEN, -1);
}

// Membuat dan mengatur labirin
void initializeMap() {

    // Mengisi labirin dengan titik
    for (int baris = 0; baris < TINGGI; baris++) {

        for (int kolom = 0; kolom < LEBAR; kolom++) {

            labirin[baris][kolom] = '.';
        }
    }

    // Membuat dinding luar horizontal
    for (int kolom = 0; kolom < LEBAR; kolom++) {

        labirin[0][kolom] = '#';
        labirin[TINGGI - 1][kolom] = '#';
    }

    // Membuat dinding luar vertikal
    for (int baris = 0; baris < TINGGI; baris++) {

        labirin[baris][0] = '#';
        labirin[baris][LEBAR - 1] = '#';
    }

    // Membuat dinding horizontal
    for (int kolom = 3; kolom <= 27; kolom++) {

        if (kolom != 7 && kolom != 15 && kolom != 23) {

            labirin[5][kolom] = '#';
            labirin[10][kolom] = '#';
            labirin[15][kolom] = '#';
        }
    }

    // Membuat dinding vertikal
    for (int baris = 2; baris <= 18; baris++) {

        if (baris != 3 && baris != 8 &&
            baris != 13 && baris != 17) {

            labirin[baris][8] = '#';
            labirin[baris][22] = '#';
        }
    }

    // Mengatur posisi awal pemain dan hantu
    resetPositions();

    // Membuka area awal pemain
    labirin[pemainY][pemainX] = ' ';

    // Membuka area awal hantu
    for (int indeks = 0; indeks < JUMLAH_HANTU; indeks++) {

        labirin[hantuY[indeks]][hantuX[indeks]] = ' ';
    }

    // Menghitung jumlah titik yang tersisa
    sisaTitik = 0;

    for (int baris = 0; baris < TINGGI; baris++) {

        for (int kolom = 0; kolom < LEBAR; kolom++) {

            if (labirin[baris][kolom] == '.') {
                sisaTitik++;
            }
        }
    }
}

// Mengatur ulang kondisi permainan
void resetGame() {

    initializeMap();

    skor = 0;
    nyawa = 3;

    mulutTerbuka = true;

    statusPermainan = 1;
}

// Memeriksa apakah posisi merupakan dinding
bool isWall(int posisiX, int posisiY) {

    if (posisiX < 0 || posisiX >= LEBAR ||
        posisiY < 0 || posisiY >= TINGGI) {

        return true;
    }

    return labirin[posisiY][posisiX] == '#';
}

// Menampilkan judul permainan
void drawTitle() {

    attron(COLOR_PAIR(2) | A_BOLD);

    mvprintw(2, 13, "======================");
    mvprintw(3, 13, "       PAC-MAN        ");
    mvprintw(4, 13, "======================");

    attroff(COLOR_PAIR(2) | A_BOLD);
}

// Menampilkan menu utama
void drawMenu() {

    clear();

    drawTitle();

    attron(A_BOLD);

    mvprintw(7, 20, "MAIN MENU");

    attroff(A_BOLD);

    mvprintw(10, 17, "[1] START GAME");
    mvprintw(12, 17, "[2] LEADERBOARD");
    mvprintw(14, 17, "[3] SEARCH PLAYER");
    mvprintw(16, 17, "[4] INSTRUCTIONS");
    mvprintw(18, 17, "[5] EXIT");

    attron(COLOR_PAIR(2));

    mvprintw(
        22, 7,
        "Collect dots, avoid ghosts, and get the highest score!"
    );

    attroff(COLOR_PAIR(2));

    refresh();
}

// Menggambar labirin
void drawMap() {

    for (int baris = 0; baris < TINGGI; baris++) {

        for (int kolom = 0; kolom < LEBAR; kolom++) {

            int layarX = kolom + 2;
            int layarY = baris + 3;

            if (labirin[baris][kolom] == '#') {

                attron(COLOR_PAIR(1) | A_BOLD);

                mvaddch(
                    layarY,
                    layarX,
                    ACS_CKBOARD
                );

                attroff(COLOR_PAIR(1) | A_BOLD);
            }

            else if (labirin[baris][kolom] == '.') {

                attron(COLOR_PAIR(6));

                mvaddch(
                    layarY,
                    layarX,
                    ACS_BULLET
                );

                attroff(COLOR_PAIR(6));
            }

            else {

                mvaddch(layarY, layarX, ' ');
            }
        }
    }
}

// Menggambar Pac-Man
void drawPlayer() {

    attron(COLOR_PAIR(2) | A_BOLD);

    char simbol = mulutTerbuka ? 'C' : 'O';

    mvaddch(
        pemainY + 3,
        pemainX + 2,
        simbol
    );

    attroff(COLOR_PAIR(2) | A_BOLD);
}

// Menggambar empat hantu
void drawGhosts() {

    for (int indeks = 0; indeks < JUMLAH_HANTU; indeks++) {

        attron(
            COLOR_PAIR(warnaHantu[indeks]) | A_BOLD
        );

        mvaddch(
            hantuY[indeks] + 3,
            hantuX[indeks] + 2,
            simbolHantu[indeks]
        );

        attroff(
            COLOR_PAIR(warnaHantu[indeks]) | A_BOLD
        );
    }
}

// Menampilkan informasi permainan
void drawHUD() {

    attron(COLOR_PAIR(2) | A_BOLD);

    mvprintw(0, 2, "PAC-MAN");

    attroff(COLOR_PAIR(2) | A_BOLD);

    attron(COLOR_PAIR(6));

    mvprintw(0, 13, "SCORE: %06d", skor);
    mvprintw(0, 29, "LIVES: %d", nyawa);
    mvprintw(1, 13, "DOTS: %d", sisaTitik);

    attroff(COLOR_PAIR(6));
}

// Menggabungkan seluruh tampilan permainan
void drawGame() {

    clear();

    drawHUD();

    drawMap();

    drawPlayer();

    drawGhosts();

    mvprintw(26, 2, "WASD / ARROWS: MOVE");
    mvprintw(27, 2, " P: PAUSE | Q: BACK TO MENU");
 
    refresh();

}

    // cek posisisi hantu lain

    bool ghostOccupied(int x, int y, int currentGhost) {

        for (int i = 0; i < JUMLAH_HANTU; i ++) {

            if ( i == currentGhost) {
                continue;
            }

            if (hantuX[i] == x && hantuY[i] == y){
                return true;
            }
        }
        
        return false;
    }

// PERGERAKAN EMPAT HANTU
    void moveGhosts() {
         int dx[4] =   {0, 0, -1, 1};
         int dy[4] = {-1, 1, 0, 0};
          
         for (int indeks = 0; indeks < JUMLAH_HANTU; indeks++) {

            int posisiTerbaikX = hantuX[indeks];
            int posisiTerbaikY = hantuY[indeks];

            int jarakTerbaik =
                abs(pemainX - hantuX[indeks]) + abs(pemainY - hantuY[indeks]);

// MENCARI JALUR TERDEKAT
            for (int arah = 0; arah < 4; arah++) {

                int tujuanX = hantuX[indeks] + dx[arah];
                int tujuanY = hantuY[indeks] + dy[arah];

// MENGHINDARI DINDING DAN HANTU LAIN

            if (!isWall(tujuanX, tujuanY) && !ghostOccupied(tujuanX, tujuanY, indeks)) {
            int jarak = abs(pemainX - tujuanX) + abs(pemainY - tujuanY);
            if (jarak < jarakTerbaik) {
        jarakTerbaik = jarak;
        posisiTerbaikX  = tujuanX;
        posisiTerbaikY = tujuanY;

    }
}
            }
            hantuX[indeks] = posisiTerbaikX;
            hantuY[indeks] = posisiTerbaikY;
         }
    }
    // RESET POSISI SETELAH TABRAKAN

    void respawn() {
        // MENGEMBALIKAN POSISI PEMAIN DAN HANTU
        // TANPA MENGUBAH LABIRIN DAN SKOR

        resetPositions();

    }

    // DETEKSI TABRAKAN
     void chekCollision() {
         for (int indeks = 0; indeks < JUMLAH_HANTU; indeks++) {

            if (pemainX == hantuX[indeks] && pemainY == hantuY[indeks]) {
                nyawa--;
                if (nyawa <= 0) {
                    statusPermainan = 2;
                } else {
                    respawn();
                }

                break;
                }
            }
         }

// PERGERAKAN PEMAIN

void movePlayer(int dx, int dy) {

    int tujuanX = pemainX + dx;
    int tujuanY = pemainY + dy;

    if (!isWall(tujuanX, tujuanY)) {

        pemainX = tujuanX;
        pemainY = tujuanY;

        if (labirin[pemainY][pemainX] == '.') {

            skor += 10;
            sisaTitik--;

            labirin[pemainY][pemainX] = ' ';
        }

        if (sisaTitik == 0) {

            statusPermainan = 3;
        }
    }
}

// INPUT PEMAIN

bool handleInput(int tombol) {

    switch (tombol) {

        case KEY_UP:
        case 'w':
        case 'W':
            movePlayer(0, -1);
            break;

        case KEY_DOWN:
        case 's':
        case 'S':
            movePlayer(0, 1);
            break;

        case KEY_LEFT:
        case 'a':
        case 'A':
            movePlayer(-1, 0);
            break;

        case KEY_RIGHT:
        case 'd':
        case 'D':
            movePlayer(1, 0);
            break;
        
        case 'p':
        case 'P':
            pauseGame();

        if (statusPermainan == 0) {
            return false;
        }
        break;
        
        case 'q':
        case 'Q':
            return false;
    }
    return true;
}

// Membaca text file

void loadLeaderboard() {

    ifstream file("score.txt");

    jumlahSkor = 0;

    string nama;
    int nilai;

    while (file >> nama >> nilai &&
           jumlahSkor < MAKS_SKOR) {

        namaPemain[jumlahSkor] = nama;
        skorPemain[jumlahSkor] = nilai;

        jumlahSkor++;
    }

    file.close();
}

// Buble sort

void sortLeaderboard() {

    for (int indeks = 0; indeks < jumlahSkor - 1; indeks++) {

        for (int urutan = 0;
             urutan < jumlahSkor - indeks - 1;
             urutan++) {

            if (skorPemain[urutan] < skorPemain[urutan + 1]) {

                int skorSementara = skorPemain[urutan];

                skorPemain[urutan] = skorPemain[urutan + 1];

                skorPemain[urutan + 1] = skorSementara;

                string namaSementara = namaPemain[urutan];

                namaPemain[urutan] = namaPemain[urutan + 1];

                namaPemain[urutan + 1] = namaSementara;
            }
        }
    }
}

// MENYIMPAN SKOR

void saveScore() {

    clear();

    char nama[30];

    mvprintw(10, 10, "GAME FINISHED!");

    mvprintw(12, 10, "Enter player name:");

    refresh();

    nodelay(stdscr, FALSE);

    echo();

    mvgetnstr(14, 10, nama, 25);

    noecho();

    nodelay(stdscr, TRUE);

    if (string(nama).empty()) {
        return;
    }

    ofstream file("score.txt", ios::app);

    if (file.is_open()) {

        file << nama << " " << skor << endl;

        file.close();
    }

    loadLeaderboard();

    sortLeaderboard();
}

// LEADERBOARD

void showLeaderboard() {

    loadLeaderboard();

    sortLeaderboard();

    clear();

    attron(COLOR_PAIR(2) | A_BOLD);

    mvprintw(2, 15, "LEADERBOARD");

    attroff(COLOR_PAIR(2) | A_BOLD);

    mvprintw(5, 10, "RANK");
    mvprintw(5, 20, "PLAYER");
    mvprintw(5, 40, "SCORE");

    for (int indeks = 0; indeks < jumlahSkor && indeks < 10; indeks++) {

        mvprintw(7 + indeks, 11, "%d", indeks + 1);

        mvprintw(
            7 + indeks,
            20,
            "%s",
            namaPemain[indeks].c_str()
        );

        mvprintw(
            7 + indeks,
            40,
            "%d",
            skorPemain[indeks]
        );
    }

    mvprintw(21, 12, "Press any key to return");

    refresh();

    nodelay(stdscr, FALSE);

    getch();

    nodelay(stdscr, TRUE);
}

// LINEAR SEARCH

void searchPlayer() {

    loadLeaderboard();

    clear();

    char targetNama[30];

    mvprintw(5, 10, "SEARCH PLAYER");

    mvprintw(8, 10, "Enter player name:");

    refresh();

    nodelay(stdscr, FALSE);

    echo();

    mvgetnstr(10, 10, targetNama, 25);

    noecho();

    nodelay(stdscr, TRUE);

    clear();

    mvprintw(3, 10, "SEARCH RESULT");

    bool ditemukan = false;

    int barisHasil = 6;

    // Mencari nama pemain satu per satu
    for (int indeks = 0; indeks < jumlahSkor; indeks++) {

        if (namaPemain[indeks] == targetNama) {

            mvprintw(
                barisHasil++,
                10,
                "Player: %s | Score: %d",
                namaPemain[indeks].c_str(),
                skorPemain[indeks]
            );

            ditemukan = true;
        }
    }

    if (!ditemukan) {

        mvprintw(8, 10, "Player not found!");
    }

    mvprintw(22, 10, "Press any key to return");

    refresh();

    nodelay(stdscr, FALSE);

    getch();

    nodelay(stdscr, TRUE);
}

// INSTRUCTIONS

void showInstructions() {

    clear();

    mvprintw(3, 12, "HOW TO PLAY");

    mvprintw(7, 10, "W / UP       : Move Up");
    mvprintw(9, 10, "S / DOWN     : Move Down");
    mvprintw(11, 10, "A / LEFT     : Move Left");
    mvprintw(13, 10, "D / RIGHT    : Move Right");

    mvprintw(16, 10, "Collect all dots to win!");

    mvprintw(18, 10, "Avoid ghosts and protect your lives.");

    mvprintw(22, 10, "Press any key to return");

    refresh();

    nodelay(stdscr, FALSE);

    getch();

    nodelay(stdscr, TRUE);
}

// HASIL PERMAINAN

void drawResult() {

    clear();

    if (statusPermainan == 2) {

        attron(COLOR_PAIR(3) | A_BOLD);

        mvprintw(8, 18, "GAME OVER!");

        attroff(COLOR_PAIR(3) | A_BOLD);

    } else {

        attron(COLOR_PAIR(7) | A_BOLD);

        mvprintw(8, 18, "YOU WIN!");

        attroff(COLOR_PAIR(7) | A_BOLD);
    }

    attron(COLOR_PAIR(2) | A_BOLD);

    mvprintw(11, 15, "FINAL SCORE: %d", skor);

    attroff(COLOR_PAIR(2) | A_BOLD);

    mvprintw(15, 12, "Press R to play again");

    mvprintw(17, 12, "Press M to return to menu");

    refresh();
}

// PAUSE GAME

void pauseGame() {

    nodelay(stdscr, FALSE);

    while (true) {

        clear();

        attron(COLOR_PAIR(2) | A_BOLD);

        mvprintw(10, 20, "=== GAME PAUSED ===");

        attroff(COLOR_PAIR(2) | A_BOLD);

        mvprintw(13, 15, "Press P to resume");
        mvprintw(15, 15, "Press Q to return to menu");

        refresh();

        int tombol = getch();

        if (tombol == 'p' || tombol == 'P') {

            break;
        }

        else if (tombol == 'q' || tombol == 'Q') {

            statusPermainan = 0;

            break;
        }
    }

    nodelay(stdscr, TRUE);
}

// GAME LOOP

void runGame() {

    bool ulangi = true;

    while (ulangi && berjalan) {

        ulangi = false;

        resetGame();

        int waktuHantu = 0;

        bool sedangBermain = true;

        while (sedangBermain && statusPermainan == 1) {

            int tombol = getch();

            if (tombol != ERR) {

                sedangBermain = handleInput(tombol);
            }

            if (!sedangBermain) {
                break;
            }

            waktuHantu += 30;

            if (waktuHantu >= 300) {

                waktuHantu = 0;

                moveGhosts();

                chekCollision();
            }

            drawGame();

            usleep(30000);
        }

        // Menyimpan skor ketika menang atau kalah
        if (statusPermainan == 2 || statusPermainan == 3) {

            saveScore();

            bool menunggu = true;

            while (menunggu) {

                drawResult();

                int tombol = getch();

                if (tombol == 'r' || tombol == 'R') {

                    ulangi = true;

                    menunggu = false;
                }

                else if (tombol == 'm' || tombol == 'M') {

                    menunggu = false;
                }

                usleep(30000);
            }
        }
    }
}

// MAIN

int main() {

    srand(time(nullptr));

    initscr();

    noecho();

    curs_set(0);

    keypad(stdscr, TRUE);

    nodelay(stdscr, TRUE);

    initializeColors();

    if (LINES < 29 || COLS < 50) {

        endwin();

        cout << "Terminal terlalu kecil!" << endl;

        cout << "Gunakan terminal minimal 50 x 29." << endl;

        return 0;
    }

    while (berjalan) {

        drawMenu();

        int tombol = getch();

        switch (tombol) {

            case '1':
                runGame();
                break;

            case '2':
                showLeaderboard();
                break;

            case '3':
                searchPlayer();
                break;

            case '4':
                showInstructions();
                break;

            case '5':
                berjalan = false;
                break;
        }

        usleep(30000);
    }

    endwin();

    return 0;
}
