

void BaiXe::hienThiSoDo() const {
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

void BaiXe::doiBangGia(int loaiGia) {
    if (loaiGia == 1) bangGiaHienTai = unique_ptr<BangGia>(new GiaTheoGio());
    else if (loaiGia == 2) bangGiaHienTai = unique_ptr<BangGia>(new GiaTheoLuot());
    else if (loaiGia == 3) bangGiaHienTai = unique_ptr<BangGia>(new GiaBacThang());
    cout << "-> Da cap nhat bang gia: " << bangGiaHienTai->getTenBangGia() << "\n";
}

void BaiXe::xemThongKe() const {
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
