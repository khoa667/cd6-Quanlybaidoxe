#ifndef VE_H
#define VE_H

#include <string>
#include <memory>
#include "PhuongTien.h"
#include "BangGia.h"

using namespace std;

class Ve {
protected:
    string maVe;
    unique_ptr<PhuongTien> xe;
    int gioVao;
    int viTriBatDau;

public:
    Ve(string mv, unique_ptr<PhuongTien> pt, int gv, int vt)
        : maVe(mv), xe(move(pt)), gioVao(gv), viTriBatDau(vt) {}
    virtual ~Ve() {}

    string getMaVe() const { return maVe; }
    PhuongTien* getXe() const { return xe.get(); }
    int getGioVao() const { return gioVao; }
    int getViTriBatDau() const { return viTriBatDau; }

    virtual double tinhPhi(int gioRa, const BangGia* bangGia) const = 0;
    virtual string getLoaiVe() const = 0;
};

class VeLuot : public Ve {
public:
    VeLuot(string mv, unique_ptr<PhuongTien> pt, int gv, int vt)
        : Ve(mv, move(pt), gv, vt) {}

    double tinhPhi(int gioRa, const BangGia* bangGia) const override {
        int thoiGianGui = gioRa - gioVao;
        if (thoiGianGui <= 0) thoiGianGui = 1;
        return bangGia->tinhTien(thoiGianGui, xe->kichThuocChiem());
    }
    string getLoaiVe() const override { return "Ve luot"; }
};

class VeThang : public Ve {
public:
    VeThang(string mv, unique_ptr<PhuongTien> pt, int gv, int vt)
        : Ve(mv, move(pt), gv, vt) {}

    double tinhPhi(int gioRa, const BangGia* bangGia) const override {
        return 0.0;
    }
    string getLoaiVe() const override { return "Ve thang"; }
};

#endif
