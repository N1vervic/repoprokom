#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <cmath>
using namespace std;

const int bulan = 6;

struct cabang{
    int kode;
    string kota;
    double jual[bulan];
    double mean;
    double pertumbuhan;
};

double rata (const cabang &c){
    double total = 0;
    for (int i = 0; i < bulan; i++){
        total += c.jual[i];
    }
    return total / bulan;
}

double tumbuh (const cabang &c){
    return (c.jual[bulan-1] - c.jual[0]) / c.jual[0] * 100;
}

void tampil (const cabang &c){
    cout << c.kode << " " << c.kota << " ";
    for (int i = 0; i < bulan; i++){
        cout << fixed << setprecision(2) << c.jual[i] << " ";
    }
    cout << fixed << setprecision(2) << c.mean << " ";
    cout << fixed << setprecision(2) << c.pertumbuhan << endl;
}

void urutkan (cabang c[], int n){
    for (int i = 0; i < n-1; i++){
        for (int j = 0; j < n-i-1; j++){
            if (c[j].pertumbuhan < c[j+1].pertumbuhan){
                swap(c[j], c[j+1]);
            }
        }
    }
}

double ratasemua (const cabang c[], int n, double &total){
    total = 0;
    for (int i = 0; i < n; i++){
        total += c[i].mean;
    }
    return total / n;
}

double medianrata (cabang c[], int n){
    urutkan(c, n);
    if (n % 2 == 0){
        return (c[n/2 - 1].mean + c[n/2].mean) / 2;
    } else {
        return c[n/2].mean;
    }
}

double standardeviasi (const cabang c[], int n, double mean){
    double total = 0;
    for (int i = 0; i < n; i++){
        total += pow(c[i].mean - mean, 2);
    }
    return sqrt(total / n);
}

int main(){
    ifstream in("data_penjualan.txt");
    if (!in){
        cerr << "File tidak dapat dibuka!" << endl;
        return 1;
    }

    cabang c[100];
    int n = 0;

    for (int i = 0; i < 100 && in >> c[i].kode >> c[i].kota; i++){
        for (int j = 0; j < bulan; j++){
            in >> c[i].jual[j];
        }
        c[i].mean = rata(c[i]);
        c[i].pertumbuhan = tumbuh(c[i]);
        n++;
    }
    in.close();

    cout << "Banyak cabang: " << n << endl;
    tampil(c[0]);
    cabang peringkat[100];
    for (int i = 0; i < n; i++){
        peringkat[i] = c[i];
    }
    urutkan(peringkat, n);

    cout << "Peringkat cabang berdasarkan rata-rata:" << endl;
    for (int i = 0; i < n; i++){
        tampil(peringkat[i]);
    }

    
}