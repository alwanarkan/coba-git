#include <iostream>
using namespace std;
const int max_pemain = 20;

struct Player {
    string name;
    string position;
    int point;
    int assist;
    int rebound;
};

struct Statistic {
    float avg_point;
    float avg_assist;
    float avg_rebound;
};

int no_pemain = 0;
Player pemain[max_pemain];


void menu_utama(){
    cout << "=========== TIM BASKET UPN ===========" << endl;
    cout << "1. Tambah Pemain" << endl;
    cout << "2. Lihat Data Pemain" << endl;
    cout << "3. Hitung Rerata Statistik Tim" << endl;
    cout << "4. Best Player" << endl;
    cout << "5. Keluar" << endl;
    cout << endl;
}

void tambah_data(){
    if (no_pemain >= max_pemain) {
        cout << "!!! Kapasitas pemain sudah PENUH (" << max_pemain << ") !!!" << endl;
        return;
    }
    cin.ignore();
    cout << "======================================" << endl;
    cout << "          TAMBAH DATA PEMAIN          " << endl;
    cout << "======================================" << endl;
    cout << "Nama Player : "; getline(cin, pemain[max_pemain].name);
    cout << "Posisi      : "; getline(cin, pemain[max_pemain].position);
    cout << "Points      : "; cin >> pemain[max_pemain].point;
    cout << "Assists     : "; cin >> pemain[max_pemain].assist;
    cout << "Rebounds    : "; cin >> pemain[max_pemain].rebound;
    cin.ignore();

    no_pemain++;

    cout << "--- Berhasil menambahkan pemain ---" << endl;
}

void lihat_pemain(){
    cout << "======================================" << endl;
    cout << "             DAFTAR PEMAIN            " << endl;
    cout << "======================================" << endl;
    for(int i = 0; i < no_pemain; ++i){
        cout << "Nama     : " << pemain[i].name << endl;
        cout << "Posisi   : " << pemain[i].position << endl;
        cout << "Points   : " << pemain[i].point << endl;
        cout << "Assists  : " << pemain[i].assist << endl;
        cout << "Rebounds : " << pemain[i].rebound << endl;
        cout << endl;
    }
    cout << "======================================" << endl;
}

Statistic hitung() {
    Statistic stat = {0.0, 0.0, 0.0};

    if (no_pemain == 0) {
        return stat;
    }

    int total_point = 0;
    int total_assist = 0;
    int total_rebound = 0;

    for (int i = 0; i < no_pemain; ++i) {
        total_point += pemain[i].point;
        total_assist += pemain[i].assist;
        total_rebound += pemain[i].rebound;
    }

    // Hitung rata-rata
    stat.avg_point = (float)total_point / no_pemain;
    stat.avg_assist = (float)total_assist / no_pemain;
    stat.avg_rebound = (float)total_rebound / no_pemain;

    return stat;
};

void rerata_tim(Statistic stat){
    cout << "======================================" << endl;
    cout << "             STATISTIK TIM            " << endl;
    cout << "======================================" << endl;
    cout << "Rata-rata Point   : " << stat.avg_point << endl;
    cout << "Rata-rata Assist  : " << stat.avg_assist << endl;
    cout << "Rata-rata Rebound : " << stat.avg_rebound << endl;
}

int cari_best(int n, int m) {
    if (n >= no_pemain) {
        return m;
    }

    int currentTotal = pemain[n].point + pemain[n].assist + pemain[n].rebound;
    int bestTotal = pemain[m].point + pemain[m].assist + pemain[m].rebound;

    if (currentTotal > bestTotal) {
        return cari_best(n + 1, n);
    } else {
        return cari_best(n + 1, m);
    }
}

void best_player(){
    if (no_pemain == 0) {
        cout << "!!! Belum ada data pemain. !!!" << endl;
        return;
    }

    int best_index = cari_best(1, 0); 
    const Player& best_pemain = pemain[best_index];

    cout << "======================================" << endl;
    cout << "              BEST PLAYER            " << endl;
    cout << "======================================" << endl;
    cout << "Nama     : " << best_pemain.name << endl;
    cout << "Posisi   : " << best_pemain.position << endl;
    cout << "Points   : " << best_pemain.point << endl;
    cout << "Assists  : " << best_pemain.assist << endl;
    cout << "Rebounds : " << best_pemain.rebound << endl;
    cout << "======================================" << endl;
}

int main() {
    int pilihan;
    do {
        menu_utama();
        cout << "Pilih (1-5) : "; cin >> pilihan;
        if (pilihan < 1 || pilihan > 5) {
            cout << "Input tidak valid. Harap masukkan angka 1-5 !!!" << endl;
            continue;
        }
        cin.ignore();

        switch (pilihan) {
            case 1:
                tambah_data();
                break;
            case 2:
                lihat_pemain();
                break;
            case 3: {
                Statistic stat = hitung();
                rerata_tim(stat);
                break;
            }
            case 4:
                best_player();
                break;
            case 5:
                cout << "Keluar dari program. Sampai jumpa!";
                break;
            default:
                cout << "Pilihan tidak valid. Silakan pilih 1-5 !!!" << endl;
        }
        cout << endl;
    } while (pilihan != 5);

    return 0;
}
