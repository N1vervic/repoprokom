#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

struct cars{
    string name;
    double mpg;
    double cylinders;
    double volume;
    double hp;
    double weight;
};

double convertmpg (cars mobil){
    return mobil.mpg * 0.425144;
}

double convertdis (cars mobil){
    return mobil.volume * 16.3871;
}

double convertweight (cars mobil){
    return mobil.weight * 453.592;
}

double converthp (cars mobil){
    double ton = (mobil.weight * 453.592) / 1000.0;
    return mobil.hp / ton;
}

int main(){
    ifstream file("mtcars.csv");
    if(!file.is_open()){
        cerr << "[Error] Gagal membuka file 'mtcars.csv' untuk pembacaan.\n";
        return 1;
    }

    ofstream fout("mtcars_converted.txt");
    if(!fout.is_open()){
        cerr << "[Error] Gagal membuka file 'mtcars_converted.txt' untuk penulisan.\n";
        file.close();
        return 1;
    }

    fout << "name\t\tKM/L\t\tCylinders\t\tVolume\t\tHorsepower\t\tWeight\t\tHP/ton\n";

    cars mobil;
    string data;
    getline(file, data); // buang baris header

    while (getline(file, mobil.name, ',')){
        file >> mobil.mpg; file.ignore();
        file >> mobil.cylinders; file.ignore();
        file >> mobil.volume; file.ignore();
        file >> mobil.hp; file.ignore();
        file >> mobil.weight;
        file.ignore(1000, '\n'); // buang sisa kolom sampai akhir baris

        cout << mobil.name << "\t\t"
             << convertmpg(mobil) << "\t\t"
             << mobil.cylinders << "\t\t"
             << convertdis(mobil) << "\t\t"
             << mobil.hp << "\t\t"
             << convertweight(mobil) << "\t\t"
             << converthp(mobil) << "\n";

        fout << mobil.name << "\t\t"
             << convertmpg(mobil) << "\t\t"
             << mobil.cylinders << "\t\t"
             << convertdis(mobil) << "\t\t"
             << mobil.hp << "\t\t"
             << convertweight(mobil) << "\t\t"
             << converthp(mobil) << "\n";
    }

    file.close();
    fout.close();

    return 0;
}