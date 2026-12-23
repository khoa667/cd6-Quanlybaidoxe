#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iomanip>
#include <cstdlib>

using namespace std;

/* Nhom lop Phuong tien */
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

/* Factory tao phuong tien */
class PhuongTienFactory {
public:
    static unique_ptr<PhuongTien> taoPhuongTien(int loai, string bienSo) {
        if (loai == 1) return unique_ptr<PhuongTien>(new XeDien(bienSo));
        if (loai == 2) return unique_ptr<PhuongTien>(new XeMay(bienSo));
        if (loai == 3) return unique_ptr<PhuongTien>(new XeOTo(bienSo));
        return nullptr;
    }
};

/* Tinh bang gia ra vao cua phuong tien */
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

/* Nhom lop Ve (Ve luot & Ve thang) */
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

/* Kiem tra cho do va quan ly bai xe */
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
    BaiXe(int tongSoCho) : demMaVe(1), tongDoanhThuNgay(0) {
        for (int i = 0; i < tongSoCho; ++i) {
            danhSachCho.push_back(ChoDo(i + 1));
        }
        for (int i = 0; i < 24; ++i) {
            thongKeTheoGio[i] = 0;
        }
        bangGiaHienTai = unique_ptr<BangGia>(new GiaTheoGio());
    }

    int timViTriTrong(int soOCan) const {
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

    bool kiemTraBienSoTonTai(string bienSo) const {
        for (int i = 0; i < (int)danhSachVeDangGui.size(); ++i) {
            if (danhSachVeDangGui[i]->getXe()->getBienSo() == bienSo) return true;
        }
        return false;
    }

    bool laXeVeThang(string bienSo) const {
        for (int i = 0; i < (int)danhSachBienSoVeThang.size(); ++i) {
            if (danhSachBienSoVeThang[i] == bienSo) return true;
        }
        return false;
    }

    void dangKyVeThang(string bienSo, int loaiXe) {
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

    void choXeVao(int loaiXe, string bienSo, int gioVao) {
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

    void choXeRa(string maVe, int gioRa) {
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

    void hienThiSoDo() const {
        cout << "\n=== SO DO CHO DO (Tong: " << danhSachCho.size() << " o) ===\n";
        int oTrong = 0;
        for (int i = 0; i < (int)danhSachCho.size(); ++i) {
            if (danhSachCho[i].isTrong()) {
                cout << "[O " << setw(2) << danhSachCho[i].getMaCho() << ": Trong ] ";
                oTrong++;
            } else {
                cout << "[O " << setw(2) << danhSachCho[i].getMaCho() << ": " << setw(6) << danhSachCho[i].getMaVe() << "] ";
            }
            if ((i + 1) % 5 == 0) cout << "\n";
        }
        cout << "\nTinh trang: Con trong " << oTrong << "/" << danhSachCho.size() << " o.\n";
    }

    void doiBangGia(int loaiGia) {
        if (loaiGia == 1) bangGiaHienTai = unique_ptr<BangGia>(new GiaTheoGio());
        else if (loaiGia == 2) bangGiaHienTai = unique_ptr<BangGia>(new GiaTheoLuot());
        else if (loaiGia == 3) bangGiaHienTai = unique_ptr<BangGia>(new GiaBacThang());
        cout << "-> Da cap nhat bang gia: " << bangGiaHienTai->getTenBangGia() << "\n";
    }

    void xemThongKe() const {
        cout << "\n=== THONG KE HOAT DONG TRONG NGAY ===\n";
        cout << "Bang gia dang ap dung: " << bangGiaHienTai->getTenBangGia() << "\n";
        cout << "So xe dang gui trong bai: " << danhSachVeDangGui.size() << " xe\n";
        cout << "Tong doanh thu trong ngay: " << (long long)tongDoanhThuNgay << " VND\n";
        cout << "\nMuc do su dung bai theo khung gio (so o tiep nhan):\n";
        bool coDuLieu = false;
        for (int i = 0; i < 24; ++i) {
            if (thongKeTheoGio[i] > 0) {
                cout << " - Khung " << setw(2) << i << "h: " << thongKeTheoGio[i] << " o do\n";
                coDuLieu = true;
            }
        }
        if (!coDuLieu) cout << " (Chua co luot xe nao vao bai)\n";
    }
};

/* Ham nhap du lieu an toan */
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

/* Cac ham chuc nang cua menu */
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
