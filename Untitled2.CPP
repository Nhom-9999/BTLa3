#include "Untitled1.h"

// PHONG TRO 

PhongTro::PhongTro(string ma, long long tien, int dien, int nuoc) {
    MaPhong = ma;
    TienPhong = tien;
    SoDien = dien;
    SoNuoc = nuoc;
}

// KHOAN THU 

KhoanThu::~KhoanThu() {
}

long long TienNuocTheoKhoi::TinhTien(
    const PhongTro& p, int SoNguoi) const {

    return p.SoNuoc * 15000;
}

long long TienNuocTheoNguoi::TinhTien(
    const PhongTro& p, int SoNguoi) const {

    return SoNguoi * 30000;
}

// HOA DON

HoaDon::HoaDon() {
    TongTien = 0;
    DaThanhToan = false;
}

// HOA DON THANG 
void HoaDonThang::lap(
    const PhongTro& p,
    const vector<string>& dsNguoi,
    string thang) {

    HoaDon hd;

    hd.MaPhong = p.MaPhong;
    hd.thang = thang;

    int SoNguoi = dsNguoi.size();

    // Tinh tien phong va tien dien
    long long TienPhong = p.TienPhong;
    long long TienDien = p.SoDien * 3500;

    // Tinh tien nuoc
    KhoanThu* nuoc = TaoKhoanNuoc();

    long long TienNuoc = nuoc->TinhTien(p, SoNguoi);

    delete nuoc;

    // Tinh tong tien
    hd.TongTien = TienPhong + TienDien + TienNuoc;

    // Chia tien cho nguoi thue
    if (SoNguoi > 0) {

        long long TienMoiNguoi = hd.TongTien / SoNguoi;
        long long TienDu = hd.TongTien % SoNguoi;

        for (int i = 0; i < SoNguoi; i++) {

            PhanBo pb;

            pb.MaNguoi = dsNguoi[i];
            pb.TienPhaiTra = TienMoiNguoi;

            // Nguoi dau tien tra phan tien du
            if (i == 0) {
                pb.TienPhaiTra += TienDu;
            }

            hd.dsPhanBo.push_back(pb);
        }
    }

    dsHoaDon.push_back(hd);

    cout << "\nDa lap hoa don phong "
         << p.MaPhong << endl;

    cout << "Tong tien: "
         << hd.TongTien << " dong\n";
}

// DANH SACH PHONG NO 

void HoaDonThang::DanhSachPhongNo() const {

    cout << "\n===== DANH SACH PHONG NO =====\n";

    bool CoNo = false;

    for (int i = 0; i < dsHoaDon.size(); i++) {

        if (!dsHoaDon[i].DaThanhToan) {

            cout << "Phong: " << dsHoaDon[i].MaPhong
                 << " - Thang: " << dsHoaDon[i].thang
                 << " - Tien: " << dsHoaDon[i].TongTien
                 << " dong\n";

            CoNo = true;
        }
    }

    if (!CoNo) {
        cout << "Khong co phong no.\n";
    }
}

// THANH TOAN 

void HoaDonThang::ThanhToan(string MaPhong, string thang) {

    for (int i = 0; i < dsHoaDon.size(); i++) {

        if (dsHoaDon[i].MaPhong == MaPhong &&
            dsHoaDon[i].thang == thang) {

            if (dsHoaDon[i].DaThanhToan) {

                cout << "Hoa don da thanh toan.\n";

            } else {

                dsHoaDon[i].DaThanhToan = true;

                cout << "Thanh toan thanh cong.\n";
            }

            return;
        }
    }

    cout << "Khong tim thay hoa don.\n";
}

// THONG KE DOANH THU 

void HoaDonThang::ThongKeDoanhThu(string thang) const {

    long long DoanhThu = 0;

    for (int i = 0; i < dsHoaDon.size(); i++) {

        if (dsHoaDon[i].thang == thang &&
            dsHoaDon[i].DaThanhToan) {

            DoanhThu += dsHoaDon[i].TongTien;
        }
    }

    cout << "\nDoanh thu thang " << thang
         << ": " << DoanhThu << " dong\n";
}

// HUY HOA DON THANG 

HoaDonThang::~HoaDonThang() {
}

// HOA DON THEO KHOI 

KhoanThu* HoaDonTheoKhoi::TaoKhoanNuoc() const {

    return new TienNuocTheoKhoi();
}

// HOA DON THEO DAU NGUOI 

KhoanThu* HoaDonTheoNguoi::TaoKhoanNuoc() const {

    return new TienNuocTheoNguoi();
}
// HAM MAIN 

int main() {

    HoaDonTheoKhoi HoaDon;

    PhongTro p1("P101", 2000000, 100, 5);

    vector<string> dsNguoi;
    dsNguoi.push_back("N01");
    dsNguoi.push_back("N02");
    dsNguoi.push_back("N03");

    HoaDon.lap(p1, dsNguoi, "12/2026");

    HoaDon.DanhSachPhongNo();

    HoaDon.ThanhToan("P101", "12/2026");

    HoaDon.ThongKeDoanhThu("12/2026");

    return 0;
}

