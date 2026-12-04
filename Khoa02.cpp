#include "BaiXe.h"
#include <iostream>
#include <iomanip>

using namespace std;

BaiXe::BaiXe(int tongSoCho) : demMaVe(1), tongDoanhThuNgay(0) {
    for (int i = 0; i < tongSoCho; ++i) {
        danhSachCho.push_back(ChoDo(i + 1));
    }
    for (int i = 0; i < 24; ++i) {
        thongKeTheoGio[i] = 0;
    }
    bangGiaHienTai = unique_ptr<BangGia>(new GiaTheoGio());
}

int BaiXe::timViTriTrong(int soOCan) const {
    int demLienTiep = 0;
    for (int i = 0; i < (int)danhSachCho.size(); ++i) {
        if (danhSachCho[i].isTrong()) {
            demLienTiep++;
            if (demLienTiep == soOCan) {
                return i - soOCan + 1;
            }
        } else {
            demLienTiep = 0;
        }
    }
    return -1;
}

bool BaiXe::kiemTraBienSoTonTai(string bienSo) const {
    for (int i = 0; i < (int)danhSachVeDangGui.size(); ++i) {
        if (danhSachVeDangGui[i]->getXe()->getBienSo() == bienSo) return true;
    }
    return false;
}

bool BaiXe::laXeVeThang(string bienSo) const {
    for (int i = 0; i < (int)danhSachBienSoVeThang.size(); ++i) {
        if (danhSachBienSoVeThang[i] == bienSo) return true;
    }
    return false;
}

void BaiXe::dangKyVeThang(string bienSo, int loaiXe) {
    if (laXeVeThang(bienSo)) {
        cout << "-> Loi: Bien so nay da dang ky ve thang truoc do!\n";
        return;
    }
    unique_ptr<PhuongTien> xeTam = PhuongTienFactory::taoPhuongTien(loaiXe, bienSo);
    double phiThang = xeTam->kichThuocChiem() * 150000.0;
    
    danhSachBienSoVeThang.push_back(bienSo);
    tongDoanhThuNgay += phiThang;
    cout << "-> Dang ky ve thang thanh cong cho xe " << bienSo << "!\n";
    cout << "-> Phi ve thang da thu: " << (long long)phiThang << " VND.\n";
}

void BaiXe::choXeVao(int loaiXe, string bienSo, int gioVao) {
    if (kiemTraBienSoTonTai(bienSo)) {
        cout << "-> Loi: Xe mang bien so " << bienSo << " dang o trong bai!\n";
        return;
    }

    unique_ptr<PhuongTien> xeMoi = PhuongTienFactory::taoPhuongTien(loaiXe, bienSo);
    int soOCan = xeMoi->kichThuocChiem();

    int viTri = timViTriTrong(soOCan);
    if (viTri == -1) {
        cout << "-> Xin loi, bai xe da het cho trong phu hop cho " << xeMoi->getLoaiXe() << "!\n";
        return;
    }

    string maVe = "VE" + to_string(demMaVe++);
    
    for (int i = viTri; i < viTri + soOCan; ++i) {
        danhSachCho[i].datXe(maVe);
    }

    if (laXeVeThang(bienSo)) {
        danhSachVeDangGui.push_back(unique_ptr<Ve>(new VeThang(maVe, move(xeMoi), gioVao, viTri)));
    } else {
        danhSachVeDangGui.push_back(unique_ptr<Ve>(new VeLuot(maVe, move(xeMoi), gioVao, viTri)));
    }

    thongKeTheoGio[gioVao] += soOCan;

    cout << "-> Xe vao bai thanh cong! Ma ve cua ban la: [" << maVe << "]\n";
    cout << "-> Vi tri do: Tu o so " << (viTri + 1) << " den o so " << (viTri + soOCan) << "\n";
}

void BaiXe::choXeRa(string maVe, int gioRa) {
    int index = -1;
    for (int i = 0; i < (int)danhSachVeDangGui.size(); ++i) {
        if (danhSachVeDangGui[i]->getMaVe() == maVe) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "-> Loi: Khong tim thay ma ve [" << maVe << "] trong bai!\n";
        return;
    }

    Ve* veHienTai = danhSachVeDangGui[index].get();
    if (gioRa < veHienTai->getGioVao()) {
        cout << "-> Loi: Gio ra (" << gioRa << "h) khong the nho hon gio vao (" << veHienTai->getGioVao() << "h)!\n";
        return;
    }

    double tienPhi = veHienTai->tinhPhi(gioRa, bangGiaHienTai.get());
    tongDoanhThuNgay += tienPhi;

    int vtDau = veHienTai->getViTriBatDau();
    int soO = veHienTai->getXe()->kichThuocChiem();
    for (int i = vtDau; i < vtDau + soO; ++i) {
        danhSachCho[i].traCho();
    }

    cout << "\n--- THONG TIN TRA XE ---\n";
    cout << "Ma ve: " << veHienTai->getMaVe() << " (" << veHienTai->getLoaiVe() << ")\n";
    cout << "Loai xe: " << veHienTai->getXe()->getLoaiXe() << " | Bien so: " << veHienTai->getXe()->getBienSo() << "\n";
    cout << "Thoi gian gui: Tu " << veHienTai->getGioVao() << "h den " << gioRa << "h\n";
    cout << "So tien thanh toan: " << (long long)tienPhi << " VND\n";
    cout << "------------------------\n";

    danhSachVeDangGui.erase(danhSachVeDangGui.begin() + index);
}
