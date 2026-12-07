#ifndef BANGGIA_H
#define BANGGIA_H

#include <string>

using namespace std;

class BangGia {
public:
    virtual ~BangGia() {}
    virtual double tinhTien(int soGio, int soOChiem) const = 0;
    virtual string getTenBangGia() const = 0;
};

class GiaTheoGio : public BangGia {
public:
    double tinhTien(int soGio, int soOChiem) const override {
        if (soGio <= 0) soGio = 1;
        return soGio * soOChiem * 5000.0;
    }
    string getTenBangGia() const override { return "Tinh theo gio (5.000d / o / gio)"; }
};

class GiaTheoLuot : public BangGia {
public:
    double tinhTien(int soGio, int soOChiem) const override {
        return soOChiem * 10000.0;
    }
    string getTenBangGia() const override { return "Tinh theo luot (10.000d / o / luot)"; }
};

class GiaBacThang : public BangGia {
public:
    double tinhTien(int soGio, int soOChiem) const override {
        if (soGio <= 0) soGio = 1;
        double giaGioDau = 8000.0 * soOChiem;
        if (soGio == 1) return giaGioDau;
        return giaGioDau + (soGio - 1) * 4000.0 * soOChiem;
    }
    string getTenBangGia() const override { return "Tinh bac thang (Gio dau 8k/o, sau 4k/o)"; }
};

#endif
