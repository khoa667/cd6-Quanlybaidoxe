#include <iostream>
#include <string>
#include <cstdlib>
#include "BaiXe.h"

using namespace std;

int nhapSoNguyen(string loiNhac, int minVal, int maxVal) {
    string s;
    while (true) {
        cout << loiNhac;
        getline(cin, s);
        
        while (!s.empty() && s[0] == ' ') s.erase(0, 1);
        while (!s.empty() && s[s.size() - 1] == ' ') s.erase(s.size() - 1, 1);

        if (s.empty()) {
            cout << "Loi: Khong duoc de trong! Nhap lai:\n";
            continue;
        }

        bool hopLe = true;
        int batDau = (s[0] == '-') ? 1 : 0;
        if (batDau == 1 && s.size() == 1) hopLe = false;

        for (int i = batDau; i < (int)s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') {
                hopLe = false;
                break;
            }
        }

        if (!hopLe) {
            cout << "Loi: Vui long chi nhap so nguyen!\n";
            continue;
        }

        int so = atoi(s.c_str());
        if (so < minVal || so > maxVal) {
            cout << "Loi: Chi duoc nhap tu " << minVal << " den " << maxVal << "!\n";
            continue;
        }
        return so;
    }
}

string nhapChuoiKhongRong(string loiNhac) {
    string s;
    while (true) {
        cout << loiNhac;
        getline(cin, s);
        while (!s.empty() && s[0] == ' ') s.erase(0, 1);
        while (!s.empty() && s[s.size() - 1] == ' ') s.erase(s.size() - 1, 1);

        if (s.empty()) {
            cout << "Loi: Khong duoc bo trong!\n";
            continue;
        }
        return s;
    }
}

void chucNangXeVao(BaiXe& baiXe) {
    cout << "\n--- CHO XE VAO BAI ---\n";
    cout << "1. Xe dap dien (1 o)\n";
    cout << "2. Xe may (1 o)\n";
    cout << "3. O to (4 o)\n";
    int loai = nhapSoNguyen("Chon loai xe (1-3): ", 1, 3);
    string bienSo = nhapChuoiKhongRong("Nhap bien so xe (VD: 29A-12345): ");
    int gioVao = nhapSoNguyen("Nhap gio vao (0 - 23): ", 0, 23);

    baiXe.choXeVao(loai, bienSo, gioVao);
}

void chucNangXeRa(BaiXe& baiXe) {
    cout << "\n--- CHO XE RA & TINH PHI ---\n";
    string maVe = nhapChuoiKhongRong("Nhap ma ve (VD: VE1): ");
    for (int i = 0; i < (int)maVe.size(); i++) {
        if (maVe[i] >= 'a' && maVe[i] <= 'z') {
            maVe[i] = maVe[i] - 32;
        }
    }
    int gioRa = nhapSoNguyen("Nhap gio ra (0 - 23): ", 0, 23);

    baiXe.choXeRa(maVe, gioRa);
}

void chucNangDangKyVeThang(BaiXe& baiXe) {
    cout << "\n--- DANG KY VE THANG ---\n";
    cout << "1. Xe dap dien (150.000d/thang)\n";
    cout << "2. Xe may (150.000d/thang)\n";
    cout << "3. O to (600.000d/thang)\n";
    int loai = nhapSoNguyen("Chon loai xe (1-3): ", 1, 3);
    string bienSo = nhapChuoiKhongRong("Nhap bien so xe dang ky: ");

    baiXe.dangKyVeThang(bienSo, loai);
}

void chucNangDoiBangGia(BaiXe& baiXe) {
    cout << "\n--- DOI BANG GIA TINH PHI ---\n";
    cout << "1. Tinh theo gio (5.000d / o / gio)\n";
    cout << "2. Tinh theo luot co dinh (10.000d / o / luot)\n";
    cout << "3. Tinh bac thang (Gio dau 8.000d/o, cac gio sau 4.000d/o)\n";
    int chon = nhapSoNguyen("Chon bang gia moi (1-3): ", 1, 3);

    baiXe.doiBangGia(chon);
}

void hienThiMenu() {
    cout << "\n========================================\n";
    cout << "      HE THONG QUAN LY BAI DO XE        \n";
    cout << "========================================\n";
    cout << "1. Xe vao bai\n";
    cout << "2. Xe ra va tinh phi\n";
    cout << "3. Dang ky ve thang\n";
    cout << "4. Xem so do cho do\n";
    cout << "5. Doi bang gia\n";
    cout << "6. Thong ke doanh thu & luot gui\n";
    cout << "0. Thoat chuong trinh\n";
    cout << "========================================\n";
}

int main() {
    BaiXe baiXe(20);
    int luaChon;

    do {
        hienThiMenu();
        luaChon = nhapSoNguyen("Nhap lua chon cua ban: ", 0, 6);

        switch (luaChon) {
            case 1:
                chucNangXeVao(baiXe);
                break;
            case 2:
                chucNangXeRa(baiXe);
                break;
            case 3:
                chucNangDangKyVeThang(baiXe);
                break;
            case 4:
                baiXe.hienThiSoDo();
                break;
            case 5:
                chucNangDoiBangGia(baiXe);
                break;
            case 6:
                baiXe.xemThongKe();
                break;
            case 0:
                cout << "Da thoat chuong trinh. Tam biet!\n";
                break;
        }
    } while (luaChon != 0);

    return 0;
}
