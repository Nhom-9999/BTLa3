#include "HoaDonThang.h"

// 1. HOA DON
HoaDon::HoaDon() : TongTien(0), DaThanhToan(false) {}

HoaDon::HoaDon(string maPhong, string thang)
    : MaPhong(maPhong), Thang(thang), TongTien(0), DaThanhToan(false) {}

string HoaDon::getMaPhong() const { return MaPhong; }
string HoaDon::getThang() const { return Thang; }
const vector<KhoanThuHoaDon>& HoaDon::getDsKhoanThu() const { return DsKhoanThu; }
const vector<PhanBoTien>& HoaDon::getDsPhanBo() const { return DsPhanBo; }
long long HoaDon::getTongTien() const { return TongTien; }
bool HoaDon::isDaThanhToan() const { return DaThanhToan; }

void HoaDon::themKhoanThu(const KhoanThuHoaDon& kt) { DsKhoanThu.push_back(kt); }
void HoaDon::themPhanBo(const PhanBoTien& pb) { DsPhanBo.push_back(pb); }

void HoaDon::setTongTien(long long tong) {
    if (tong >= 0) TongTien = tong;   // khong cho tong tien am
}

bool HoaDon::thanhToan() {
    if (DaThanhToan) return false;    // da thanh toan roi
    DaThanhToan = true;
    return true;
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

    long long TienMoiNguoi = hd.getTongTien() / SoNguoi;
    long long TienDu = hd.getTongTien() % SoNguoi;

    for (int i = 0; i < SoNguoi; i++) {
        PhanBoTien pb;

        pb.MaNguoi = dsNguoi[i];
        pb.TienPhaiTra = TienMoiNguoi;

        if (i < TienDu) {
            pb.TienPhaiTra = pb.TienPhaiTra + 1;
        }

        hd.themPhanBo(pb);
    }
}

// 4. LAP HOA DON THANG
bool HoaDonThang::lap(
    string MaPhong,
    string thang,
    const vector<KhoanThuHoaDon>& dsKhoanThu,
    const vector<string>& dsNguoi) {

    // Kiem tra hoa don da ton tai
    for (int i = 0; i < DsHoaDon.size(); i++) {
        if (DsHoaDon[i].getMaPhong() == MaPhong &&
            DsHoaDon[i].getThang() == thang) {

            return false;
        }
    }

    // Tao hoa don moi
    HoaDon hd(MaPhong, thang);

    for (int i = 0; i < dsKhoanThu.size(); i++) {
        hd.themKhoanThu(dsKhoanThu[i]);
    }

    // Tinh tong tien
    hd.setTongTien(TinhTongTien(dsKhoanThu));

    // Chia tien cho nguoi thue
    ChiaTien(hd, dsNguoi);

    // Luu hoa don
    DsHoaDon.push_back(hd);

    return true;
}

// 5. HIEN THI DANH SACH PHONG NO
void HoaDonThang::DanhSachPhongNo() const {

    bool CoNo = false;

    cout << "\nDANH SACH PHONG CHUA THANH TOAN\n";

    for (int i = 0; i < DsHoaDon.size(); i++) {
        if (!DsHoaDon[i].isDaThanhToan()) {
            cout << "Ma phong: " << DsHoaDon[i].getMaPhong() << "\n";
            cout << "Thang: " << DsHoaDon[i].getThang() << "\n";
            cout << "Tong tien: " << DsHoaDon[i].getTongTien() << " dong\n";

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
        if (DsHoaDon[i].getMaPhong() == MaPhong &&
            DsHoaDon[i].getThang() == thang) {

            if (DsHoaDon[i].thanhToan()) {
                cout << "Thanh toan hoa don thanh cong.\n";
            } else {
                cout << "Hoa don da duoc thanh toan truoc do.\n";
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
        if (DsHoaDon[i].getThang() == thang) {
            CoHoaDon = true;

            if (DsHoaDon[i].isDaThanhToan()) {
                DoanhThu = DoanhThu + DsHoaDon[i].getTongTien();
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
        if (DsHoaDon[i].getMaPhong() == MaPhong &&
            DsHoaDon[i].getThang() == thang) {

            cout << "\nCHI TIET HOA DON\n";
            cout << "Ma phong: " << DsHoaDon[i].getMaPhong() << "\n";
            cout << "Thang: " << DsHoaDon[i].getThang() << "\n";

            cout << "\nCAC KHOAN THU:\n";

            for (int j = 0; j < DsHoaDon[i].getDsKhoanThu().size(); j++) {
                cout << DsHoaDon[i].getDsKhoanThu()[j].TenKhoanThu
                     << ": "
                     << DsHoaDon[i].getDsKhoanThu()[j].SoTien
                     << " dong\n";
            }

            cout << "Tong tien: "
                 << DsHoaDon[i].getTongTien() << " dong\n";

            cout << "\nPHAN BO TIEN:\n";

            for (int j = 0; j < DsHoaDon[i].getDsPhanBo().size(); j++) {
                cout << DsHoaDon[i].getDsPhanBo()[j].MaNguoi
                     << ": "
                     << DsHoaDon[i].getDsPhanBo()[j].TienPhaiTra
                     << " dong\n";
            }

            if (DsHoaDon[i].isDaThanhToan()) {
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