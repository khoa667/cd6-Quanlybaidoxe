#ifndef PHUONGTIEN_H
#define PHUONGTIEN_H

#include <string>
#include <memory>

using namespace std;

class PhuongTien {
protected:
    string bienSo;
public:
    PhuongTien(string bs) : bienSo(bs) {}
    virtual ~PhuongTien() {}
    
    string getBienSo() const { return bienSo; }
    virtual int kichThuocChiem() const = 0; 
    virtual string getLoaiXe() const = 0;
};

class XeHaiBanh : public PhuongTien {
public:
    XeHaiBanh(string bs) : PhuongTien(bs) {}
    int kichThuocChiem() const override {
        return 1;
    }
};

class XeMay : public XeHaiBanh {
public:
    XeMay(string bs) : XeHaiBanh(bs) {}
    string getLoaiXe() const override { return "Xe may"; }
};

class XeDien : public XeHaiBanh {
public:
    XeDien(string bs) : XeHaiBanh(bs) {}
    string getLoaiXe() const override { return "Xe dap dien"; }
};

class XeOTo : public PhuongTien {
public:
    XeOTo(string bs) : PhuongTien(bs) {}
    int kichThuocChiem() const override {
        return 4; // O to chiem 4 o quy uoc
    }
    string getLoaiXe() const override { return "O to"; }
};

class PhuongTienFactory {
public:
    static unique_ptr<PhuongTien> taoPhuongTien(int loai, string bienSo) {
        if (loai == 1) return unique_ptr<PhuongTien>(new XeDien(bienSo));
        if (loai == 2) return unique_ptr<PhuongTien>(new XeMay(bienSo));
        if (loai == 3) return unique_ptr<PhuongTien>(new XeOTo(bienSo));
        return nullptr;
    }
};

#endif
