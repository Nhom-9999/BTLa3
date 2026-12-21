#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Luu thong tin tung khoan thu da duoc tinh tien
struct KhoanThuHoaDon {
    string TenKhoanThu;
    long long SoTien;
};

// Luu tien phai tra cua tung nguoi
struct PhanBoTien {
    string MaNguoi;
    long long TienPhaiTra;
};

// HOA DON
class HoaDon {
private:
	friend class HoaDonThang;

    string MaPhong;
    string Thang;

    vector<KhoanThuHoaDon> DsKhoanThu;
    vector<PhanBoTien> DsPhanBo;

    long long TongTien;
    bool DaThanhToan;
public:
    HoaDon();
};

// HOA DON THANG 

class HoaDonThang {
protected:
    vector<HoaDon> DsHoaDon;

    // Cac buoc xu ly trong Template Method
    virtual long long TinhTongTien(
        const vector<KhoanThuHoaDon>& dsKhoanThu) const;

    virtual void ChiaTien(
        HoaDon& hd,
        const vector<string>& dsNguoi) const;

public:
    // Ham lap hoa don theo Template Method
    void lap(
        string MaPhong,
        string thang,
        const vector<KhoanThuHoaDon>& dsKhoanThu,
        const vector<string>& dsNguoi
    );

    // Danh sach phong chua thanh toan
    void DanhSachPhongNo() const;

    // Thanh toan hoa don
    void ThanhToan(string MaPhong, string thang);

    // Thong ke doanh thu theo thang
    void ThongKeDoanhThu(string thang) const;

    // Hien thi chi tiet hoa don
    void HienThiHoaDon(string MaPhong, string thang) const;

    virtual ~HoaDonThang();
};





// 1. KHOI TAO HOA DON
HoaDon::HoaDon() {
    TongTien = 0;
    DaThanhToan = false;
}

// 2. TINH TONG TIEN
long long HoaDonThang::TinhTongTien(
    const vector<KhoanThuHoaDon>& dsKhoanThu) const{

    long long tong = 0;
	int i;
    for (i = 0; i < dsKhoanThu.size(); i++) {
        tong = tong + dsKhoanThu[i].SoTien;
    }

    return tong;
}
// 3. CHIA TIEN CHO NGUOI THUE
void HoaDonThang::ChiaTien(
    HoaDon& hd,
    const vector<string>& dsNguoi) const {

    int SoNguoi = dsNguoi.size();

    if (SoNguoi == 0) {
        return;
    }

    long long TienMoiNguoi = hd.TongTien / SoNguoi;
    long long TienDu = hd.TongTien % SoNguoi;

    for (int i = 0; i < SoNguoi; i++) {
        PhanBoTien pb;

        pb.MaNguoi = dsNguoi[i];
        pb.TienPhaiTra = TienMoiNguoi;

        if (i < TienDu) {
            pb.TienPhaiTra = pb.TienPhaiTra + 1;
        }

        hd.DsPhanBo.push_back(pb);
    }
}

// 4. LAP HOA DON THANG
void HoaDonThang::lap(
    string MaPhong,
    string thang,
    const vector<KhoanThuHoaDon>& dsKhoanThu,
    const vector<string>& dsNguoi) {

    // Kiem tra hoa don da ton tai
    for (int i = 0; i < DsHoaDon.size(); i++) {
        if (DsHoaDon[i].MaPhong == MaPhong &&
            DsHoaDon[i].Thang == thang) {

            cout << "Hoa don thang nay da ton tai.\n";
            return;
        }
    }

    // Tao hoa don moi
    HoaDon hd;

    hd.MaPhong = MaPhong;
    hd.Thang = thang;
    hd.DsKhoanThu = dsKhoanThu;

    // Tinh tong tien
    hd.TongTien = TinhTongTien(dsKhoanThu);

    // Chia tien cho nguoi thue
    ChiaTien(hd, dsNguoi);

    // Luu hoa don
    DsHoaDon.push_back(hd);

    cout << "Lap hoa don thanh cong.\n";
}

// 5. HIEN THI DANH SACH PHONG NO
void HoaDonThang::DanhSachPhongNo() const {

    bool CoNo = false;

    cout << "\nDANH SACH PHONG CHUA THANH TOAN\n";

    for (int i = 0; i < DsHoaDon.size(); i++) {
        if (DsHoaDon[i].DaThanhToan == false) {
            cout << "Ma phong: " << DsHoaDon[i].MaPhong << "\n";
            cout << "Thang: " << DsHoaDon[i].Thang << "\n";
            cout << "Tong tien: " << DsHoaDon[i].TongTien << " dong\n";

            CoNo = true;
        }
    }

    if (CoNo == false) {
        cout << "Khong co phong nao dang no.\n";
    }
}

// 6. THANH TOAN HOA DON
void HoaDonThang::ThanhToan(string MaPhong, string thang) {

    for (int i = 0; i < DsHoaDon.size(); i++) {
        if (DsHoaDon[i].MaPhong == MaPhong &&
            DsHoaDon[i].Thang == thang) {

            if (DsHoaDon[i].DaThanhToan == true) {
                cout << "Hoa don da duoc thanh toan truoc do.\n";
            } else {
                DsHoaDon[i].DaThanhToan = true;
                cout << "Thanh toan hoa don thanh cong.\n";
            }

            return;
        }
    }

    cout << "Khong tim thay hoa don.\n";
}

// 7. THONG KE DOANH THU THEO THANG
void HoaDonThang::ThongKeDoanhThu(string thang) const {

    long long DoanhThu = 0;
    bool CoHoaDon = false;

    cout << "\nTHONG KE DOANH THU THANG " << thang << "\n";

    for (int i = 0; i < DsHoaDon.size(); i++) {
        if (DsHoaDon[i].Thang == thang) {
            CoHoaDon = true;

            if (DsHoaDon[i].DaThanhToan == true) {
                DoanhThu = DoanhThu + DsHoaDon[i].TongTien;
            }
        }
    }

    if (CoHoaDon == false) {
        cout << "Khong co hoa don trong thang nay.\n";
    } else {
        cout << "Tong doanh thu da thu: "
             << DoanhThu << " dong\n";
    }
}

// 8. HIEN THI CHI TIET HOA DON
void HoaDonThang::HienThiHoaDon(
    string MaPhong,
    string thang) const {

    for (int i = 0; i < DsHoaDon.size(); i++) {
        if (DsHoaDon[i].MaPhong == MaPhong &&
            DsHoaDon[i].Thang == thang) {

            cout << "\nCHI TIET HOA DON\n";
            cout << "Ma phong: " << DsHoaDon[i].MaPhong << "\n";
            cout << "Thang: " << DsHoaDon[i].Thang << "\n";

            cout << "\nCAC KHOAN THU:\n";

            for (int j = 0; j < DsHoaDon[i].DsKhoanThu.size(); j++) {
                cout << DsHoaDon[i].DsKhoanThu[j].TenKhoanThu
                     << ": "
                     << DsHoaDon[i].DsKhoanThu[j].SoTien
                     << " dong\n";
            }

            cout << "Tong tien: "
                 << DsHoaDon[i].TongTien << " dong\n";

            cout << "\nPHAN BO TIEN:\n";

            for (int j = 0; j < DsHoaDon[i].DsPhanBo.size(); j++) {
                cout << DsHoaDon[i].DsPhanBo[j].MaNguoi
                     << ": "
                     << DsHoaDon[i].DsPhanBo[j].TienPhaiTra
                     << " dong\n";
            }

            if (DsHoaDon[i].DaThanhToan == true) {
                cout << "Trang thai: Da thanh toan\n";
            } else {
                cout << "Trang thai: Chua thanh toan\n";
            }

            return;
        }
    }

    cout << "Khong tim thay hoa don.\n";
}

// 9. HUY HOA DON THANG
HoaDonThang::~HoaDonThang() {
}
// 10. HAM MAIN

int main() {

    HoaDonThang hd;

    // Tao danh sach khoan thu
    vector<KhoanThuHoaDon> dsKhoanThu;

    KhoanThuHoaDon kt1;
    kt1.TenKhoanThu = "Tien dien";
    kt1.SoTien = 200000;
    dsKhoanThu.push_back(kt1);

    KhoanThuHoaDon kt2;
    kt2.TenKhoanThu = "Tien nuoc";
    kt2.SoTien = 100000;
    dsKhoanThu.push_back(kt2);

    // Tao danh sach nguoi thue
    vector<string> dsNguoi;

    dsNguoi.push_back("SV01");
    dsNguoi.push_back("SV02");

    // Lap hoa don
    hd.lap("P01", "12/2026", dsKhoanThu, dsNguoi);

    // Hien thi hoa don
    hd.HienThiHoaDon("P01", "12/2026");

    // Thanh toan hoa don
    hd.ThanhToan("P01", "12/2026");

    // Thong ke doanh thu
    hd.ThongKeDoanhThu("12/2026");

    return 0;
}
