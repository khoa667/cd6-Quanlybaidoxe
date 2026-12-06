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
    } while (luaChon != 0);
    return 0;
}
