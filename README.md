# cd6-Quanlybaidoxe
tạo hệ thống quản lý bãi đỗ xe cơ bản.
#ifndef BAIXE_H
#define BAIXE_H

#include <vector>
#include <string>
#include <memory>
#include "ChoDo.h"
#include "Ve.h"
#include "BangGia.h"

using namespace std;

class BaiXe {
private:
    vector<ChoDo> danhSachCho;
    vector<unique_ptr<Ve>> danhSachVeDangGui;
    vector<string> danhSachBienSoVeThang;
    unique_ptr<BangGia> bangGiaHienTai;

    int demMaVe;
    double tongDoanhThuNgay;
    int thongKeTheoGio[24];

public:
    BaiXe(int tongSoCho);

    int timViTriTrong(int soOCan) const;
    bool kiemTraBienSoTonTai(string bienSo) const;
    bool laXeVeThang(string bienSo) const;

    void dangKyVeThang(string bienSo, int loaiXe);
    void choXeVao(int loaiXe, string bienSo, int gioVao);
    void choXeRa(string maVe, int gioRa);
    void hienThiSoDo() const;
    void doiBangGia(int loaiGia);
    void xemThongKe() const;
};

#endif