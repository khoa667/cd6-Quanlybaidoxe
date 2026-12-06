#ifndef CHODO_H
#define CHODO_H

#include <string>

using namespace std;

class ChoDo {
private:
    int maCho;
    bool dangTrong;
    string maVeDangDau;

public:
    ChoDo(int id) : maCho(id), dangTrong(true), maVeDangDau("") {}

    bool isTrong() const { return dangTrong; }
    int getMaCho() const { return maCho; }
    string getMaVe() const { return maVeDangDau; }

    void datXe(string maVe) {
        dangTrong = false;
        maVeDangDau = maVe;
    }

    void traCho() {
        dangTrong = true;
        maVeDangDau = "";
    }
};

#endif
