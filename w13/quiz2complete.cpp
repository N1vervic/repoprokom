#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;

const int MAX_CABANG = 100;
const int BULAN = 6;

// Tahap 1: Struct satu cabang
struct Cabang {
    int kode;
    string kota;
    double jual[BULAN];
    double rata_rata;
    double pertumbuhan;
};

// Tahap 2: Fungsi rata-rata dan pertumbuhan (Juni vs Januari)
double hitungRataRata(const Cabang& c) {
    double total = 0.0;
    for (int i = 0; i < BULAN; i++) {
        total += c.jual[i];
    }
    return total / BULAN;
}

double hitungPertumbuhan(const Cabang& c) {
    if (c.jual[0] == 0.0) return 0.0;
    return ((c.jual[5] - c.jual[0]) / c.jual[0]) * 100.0;
}

void tampilTabelCabang(ostream& out, const Cabang arr[], int n, bool pakai_no_urut) {
    out << fixed << setprecision(2);
    out << left
        << setw(5)  << "No"
        << setw(7)  << "Kode"
        << setw(14) << "Kota"
        << right
        << setw(12) << "Rata-rata"
        << setw(13) << "Tumbuh(%)" << "\n";

    for (int i = 0; i < n; i++) {
        int no = pakai_no_urut ? (i + 1) : (i + 1);
        out << left
            << setw(5)  << no
            << setw(7)  << arr[i].kode
            << setw(14) << arr[i].kota
            << right
            << setw(12) << arr[i].rata_rata
            << setw(13) << arr[i].pertumbuhan << "\n";
    }
}

// Tahap 3: Urutkan cabang dari rata-rata terbesar ke terkecil
void urutkanPeringkat(Cabang arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j].rata_rata < arr[j + 1].rata_rata) {
                Cabang temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Tahap 4: Rata-rata keseluruhan, simpangan baku sampel, dan median dari rata-rata cabang
double rataRataSemuaCabang(const Cabang arr[], int n) {
    if (n <= 0) return 0.0;
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i].rata_rata;
    }
    return sum / n;
}

double simpanganBakuSampel(const Cabang arr[], int n, double mean_global) {
    if (n <= 1) return 0.0;
    double ss = 0.0;
    for (int i = 0; i < n; i++) {
        double selisih = arr[i].rata_rata - mean_global;
        ss += selisih * selisih;
    }
    return sqrt(ss / (n - 1));
}

double hitungMedianRataRata(const Cabang arr[], int n) {
    if (n <= 0) return 0.0;
    double salinan[MAX_CABANG];
    for (int i = 0; i < n; i++) {
        salinan[i] = arr[i].rata_rata;
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (salinan[j] > salinan[j + 1]) {
                double t = salinan[j];
                salinan[j] = salinan[j + 1];
                salinan[j + 1] = t;
            }
        }
    }
    if (n % 2 == 1) {
        return salinan[n / 2];
    }
    return (salinan[n / 2 - 1] + salinan[n / 2]) / 2.0;
}

int main() {
    ifstream in("data_penjualan.txt");
    if (!in.is_open()) {
        cerr << "Gagal membuka data_penjualan.txt\n";
        return 1;
    }

    int n = 0;
    in >> n;
    if (n > MAX_CABANG) n = MAX_CABANG;

    Cabang data[MAX_CABANG];
    int terbaca = 0;

    for (int i = 0; i < n; i++) {
        if (!(in >> data[i].kode >> data[i].kota)) break;
        for (int b = 0; b < BULAN; b++) {
            in >> data[i].jual[b];
        }
        data[i].rata_rata = hitungRataRata(data[i]);
        data[i].pertumbuhan = hitungPertumbuhan(data[i]);
        terbaca++;
    }
    in.close();

    // Nomor 1
    cout << "Nomor 1\n";
    cout << "Banyak cabang = " << terbaca << "\n\n";

    // Nomor 2
    cout << "Nomor 2\n";
    tampilTabelCabang(cout, data, terbaca, true);
    cout << "\n";

    // Nomor 3
    Cabang peringkat[MAX_CABANG];
    for (int i = 0; i < terbaca; i++) {
        peringkat[i] = data[i];
    }
    urutkanPeringkat(peringkat, terbaca);

    cout << "Nomor 3\n";
    cout << "Peringkat berdasarkan rata-rata penjualan:\n";
    tampilTabelCabang(cout, peringkat, terbaca, true);
    cout << "\n";

    // Nomor 4
    double mean_all = rataRataSemuaCabang(peringkat, terbaca);
    double s_sampel = simpanganBakuSampel(peringkat, terbaca, mean_all);
    double median_val = hitungMedianRataRata(peringkat, terbaca);

    cout << "Nomor 4\n";
    cout << fixed << setprecision(2);
    cout << "Rata-rata     : " << mean_all << "\n";
    cout << "Simpangan baku: " << s_sampel << "\n";
    cout << "Median        : " << median_val << "\n\n";

    // Nomor 5: Tulis ke laporan-penjualan_5003261074.txt
    ofstream out("laporan-penjualan_5003261074.txt");
    if (!out.is_open()) {
        cerr << "Gagal membuat file output\n";
        return 1;
    }

    out << "LAPORAN PENJUALAN CABANG (JANUARI-JUNI)\n\n";
    tampilTabelCabang(out, peringkat, terbaca, true);
    out << "\n";
    out << fixed << setprecision(2);
    out << "Rata-rata     : " << mean_all << "\n";
    out << "Simpangan baku: " << s_sampel << "\n";
    out << "Median        : " << median_val << "\n\n";

    out << "Cabang yang perlu diperhatikan\n";
    int jml_perhatian = 0;
    for (int i = 0; i < terbaca; i++) {
        if (peringkat[i].pertumbuhan < 0.0) {
            out << peringkat[i].kode << " "
                << peringkat[i].kota << " "
                << peringkat[i].pertumbuhan << "\n";
            cout << peringkat[i].kode << " "
                << peringkat[i].kota << " "
                << peringkat[i].pertumbuhan << "\n";
            jml_perhatian++;
        }
    }
    out.close();

    cout << "\n" << jml_perhatian << " cabang yang perlu diperhatikan ditambahkan ke laporan-penjualan_5003261074.txt\n";

    return 0;
}