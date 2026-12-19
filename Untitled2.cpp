#include "Untitled2.h"
#include <iostream>
#include <iomanip>

using namespace std;

// ==================== CAI DAT LOP NguoiThue ====================

NguoiThue::NguoiThue() : cccd(0), sdt(0) {}
// Ham tao (constructor) mac dinh khong tham so.
// Gan san cccd = 0, sdt = 0 khi tao bien dang: NguoiThue nt;

NguoiThue::NguoiThue(int cccd, string ten, int sdt)
    : cccd(cccd), ten(ten), sdt(sdt) {}
// Ham tao co 3 tham so.

void NguoiThue::nhap() {
    cout << "  Nhap ho va ten: ";
    getline(cin, ten);
    cout << "  Nhap CCCD: ";
    cin >> cccd;
    cout << "  Nhap so dien thoai: ";
    cin >> sdt;
    cin.ignore(); // Xoa ky tu Enter ('\n') con sot lai trong bo dem.
}

void NguoiThue::xuat() const {
    cout << left << setw(20) << ten
         << setw(16) << cccd
         << setw(14) << sdt << endl;
}

string NguoiThue::getTen() const { return ten; }
int NguoiThue::getCCCD() const { return cccd; }
int NguoiThue::getSDT() const { return sdt; }

void NguoiThue::setTen(string tenMoi) { ten = tenMoi; }
void NguoiThue::setSDT(int sdtMoi) { sdt = sdtMoi; }

// ==================== CAI DAT LOP HopDongThue ====================

HopDongThue::HopDongThue() : giaThue(0), soNguoiToiDa(1), dangHieuLuc(true) {}

bool HopDongThue::taoHopDong(const vector<NguoiThue>& dsNguoiThueHeThong) {
    // Tra ve true neu tao thanh cong, false neu that bai.
    cout << "Nhap ma hop dong: ";
    getline(cin, maHD);
    cout << "Nhap ma phong: ";
    getline(cin, maPhong);
    cout << "Nhap ngay bat dau (dd/mm/yyyy): ";
    getline(cin, ngayBatDau);
    cout << "Nhap ngay ket thuc du kien (dd/mm/yyyy): ";
    getline(cin, ngayKetThuc);
    cout << "Nhap gia thue (VND/thang): ";
    cin >> giaThue;
    cout << "Nhap so nguoi o toi da: ";
    cin >> soNguoiToiDa;

    if (soNguoiToiDa <= 0) soNguoiToiDa = 1;

    int cccd;
    cout << "Nhap so CCCD nguoi thue dai dien (phai co trong he thong): ";
    cin >> cccd;
    cin.ignore();

    for (size_t i = 0; i < dsNguoiThueHeThong.size(); i++) {
        if (dsNguoiThueHeThong[i].getCCCD() == cccd) {
            dsNguoiO.push_back(dsNguoiThueHeThong[i]);
            dangHieuLuc = true;
            cout << "=> Tao hop dong thue phong thanh cong!\n";
            return true;
        }
    }

    cout << "=> Khong tim thay nguoi thue co CCCD " << cccd << "!\n";
    return false;
}

void HopDongThue::themNguoiOGhep(const NguoiThue& nt) {
    if (!dangHieuLuc) {
        cout << "=> Hop dong da ket thuc, khong the them nguoi!\n";
        return;
    }
    if ((int)dsNguoiO.size() >= soNguoiToiDa) {
        cout << "=> Phong da du so nguoi toi da (" << soNguoiToiDa << " nguoi)!\n";
        return;
    }
    for (size_t i = 0; i < dsNguoiO.size(); i++) {
        if (dsNguoiO[i].getCCCD() == nt.getCCCD()) {
            cout << "=> Nguoi thue nay da co trong hop dong!\n";
            return;
        }
    }
    dsNguoiO.push_back(nt);
    cout << "=> Da them " << nt.getTen() << " vao phong " << maPhong << ".\n";
}

void HopDongThue::traPhong(const string& ngayTra) {
    if (!dangHieuLuc) {
        cout << "=> Hop dong nay da duoc tra phong truoc do!\n";
        return;
    }
    ngayKetThuc = ngayTra;
    dangHieuLuc = false;
    cout << "=> Da xu ly tra phong " << maPhong << " thanh cong (Ngay tra: " << ngayTra << ").\n";
}

void HopDongThue::kiemTraTrangThai() const {
    cout << "Ma HD: " << maHD << " | Phong: " << maPhong << endl;
    cout << "  Trang thai: " << (dangHieuLuc ? "DANG THUE (Hieu luc)" : "DA TRA PHONG (Het hieu luc)") << endl;
    cout << "  So nguoi o ghep: " << dsNguoiO.size() << " / " << soNguoiToiDa;
    if (dangHieuLuc && (int)dsNguoiO.size() < soNguoiToiDa) {
        cout << " (Con trong " << (soNguoiToiDa - (int)dsNguoiO.size()) << " cho)";
    } else if (dangHieuLuc) {
        cout << " (Da du nguoi)";
    }
    cout << endl;
}

void HopDongThue::xuat() const {
    cout << "------------------------------------------------------------\n";
    cout << "Ma HD: " << maHD << " | Phong: " << maPhong
         << " | Gia: " << fixed << setprecision(0) << giaThue << " VND\n";
    cout << "Thoi han: " << ngayBatDau << " -> " << ngayKetThuc << endl;
    cout << "Trang thai: " << (dangHieuLuc ? "DANG THUE" : "DA TRA PHONG")
         << " | So nguoi: " << dsNguoiO.size() << "/" << soNguoiToiDa << endl;
    cout << "Danh sach nguoi o:\n";
    for (size_t i = 0; i < dsNguoiO.size(); i++) {
        cout << "  - " << dsNguoiO[i].getTen()
             << " | CCCD: " << dsNguoiO[i].getCCCD()
             << " | SDT: " << dsNguoiO[i].getSDT() << endl;
    }
}

string HopDongThue::getMaHD() const { return maHD; }
string HopDongThue::getMaPhong() const { return maPhong; }
bool HopDongThue::isDangHieuLuc() const { return dangHieuLuc; }

// ==================== CAC HAM HO TRO ====================

int timNguoiThueTheoCCCD(const vector<NguoiThue>& ds, int cccd) {
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].getCCCD() == cccd) return (int)i;
    }
    return -1;
}

int timHopDong(const vector<HopDongThue>& ds, const string& ma) {
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].getMaHD() == ma) return (int)i;
    }
    return -1;
}

// ==================== HAM MAIN ====================

int main() {
    vector<NguoiThue> dsNguoiThue;
    vector<HopDongThue> dsHopDong;

    dsNguoiThue.push_back(NguoiThue(112233, "An", 901234567));
    dsNguoiThue.push_back(NguoiThue(334455, "Binh", 912345678));

    int chon;
    do {
        cout << "\n===== QUAN LY NGUOI THUE & HOP DONG =====\n";
        cout << "1. Them nguoi thue moi\n";
        cout << "2. Hien thi danh sach nguoi thue\n";
        cout << "3. Cap nhat so dien thoai nguoi thue\n";
        cout << "4. Thue phong (Tao hop dong moi)\n";
        cout << "5. Them nguoi o ghep vao hop dong\n";
        cout << "6. Tra phong (Ket thuc hop dong)\n";
        cout << "7. Kiem tra so nguoi o ghep & trang thai HD\n";
        cout << "8. Hien thi tat ca hop dong\n";
        cout << "0. Thoat\n";
        cout << "Chon chuc nang: ";
        cin >> chon;
        cin.ignore();

        switch (chon) {
            case 1: {
                NguoiThue nt;
                nt.nhap();
                if (timNguoiThueTheoCCCD(dsNguoiThue, nt.getCCCD()) != -1) {
                    cout << "=> So CCCD nay da ton tai trong he thong!\n";
                } else {
                    dsNguoiThue.push_back(nt);
                    cout << "=> Them nguoi thue thanh cong!\n";
                }
                break;
            }
            case 2: {
                cout << "\n--- DANH SACH NGUOI THUE ---\n";
                cout << left << setw(20) << "Ten"
                     << setw(16) << "CCCD"
                     << setw(14) << "SDT" << endl;
                for (size_t i = 0; i < dsNguoiThue.size(); i++) {
                    dsNguoiThue[i].xuat();
                }
                break;
            }
            case 3: {
                int cccd, sdtMoi;
                cout << "Nhap so CCCD nguoi thue can sua: ";
                cin >> cccd;
                int idx = timNguoiThueTheoCCCD(dsNguoiThue, cccd);
                if (idx == -1) {
                    cout << "=> Khong tim thay nguoi thue!\n";
                } else {
                    cout << "Nhap so dien thoai moi: ";
                    cin >> sdtMoi;
                    dsNguoiThue[idx].setSDT(sdtMoi);
                    cout << "=> Cap nhat thanh cong!\n";
                }
                cin.ignore();
                break;
            }
            case 4: {
                HopDongThue hd;
                if (hd.taoHopDong(dsNguoiThue)) {
                    dsHopDong.push_back(hd);
                }
                break;
            }
            case 5: {
                string maHD;
                int cccd;
                cout << "Nhap ma hop dong: ";
                getline(cin, maHD);
                int idxHD = timHopDong(dsHopDong, maHD);
                if (idxHD == -1) {
                    cout << "=> Khong tim thay hop dong!\n";
                    break;
                }
                cout << "Nhap so CCCD nguoi thue muon o ghep: ";
                cin >> cccd;
                cin.ignore();
                int idxNT = timNguoiThueTheoCCCD(dsNguoiThue, cccd);
                if (idxNT == -1) {
                    cout << "=> Khong tim thay nguoi thue!\n";
                    break;
                }
                dsHopDong[idxHD].themNguoiOGhep(dsNguoiThue[idxNT]);
                break;
            }
            case 6: {
                string maHD, ngayTra;
                cout << "Nhap ma hop dong can tra phong: ";
                getline(cin, maHD);
                int idxHD = timHopDong(dsHopDong, maHD);
                if (idxHD == -1) {
                    cout << "=> Khong tim thay hop dong!\n";
                } else {
                    cout << "Nhap ngay tra phong (dd/mm/yyyy): ";
                    getline(cin, ngayTra);
                    dsHopDong[idxHD].traPhong(ngayTra);
                }
                break;
            }
            case 7: {
                if (dsHopDong.empty()) {
                    cout << "=> Chua co hop dong nao.\n";
                } else {
                    cout << "\n--- KIEM TRA TRANG THAI & SO NGUOI O GHEP ---\n";
                    for (size_t i = 0; i < dsHopDong.size(); i++) {
                        dsHopDong[i].kiemTraTrangThai();
                    }
                }
                break;
            }
            case 8: {
                if (dsHopDong.empty()) {
                    cout << "=> Chua co hop dong nao.\n";
                } else {
                    for (size_t i = 0; i < dsHopDong.size(); i++) {
                        dsHopDong[i].xuat();
                    }
                }
                break;
            }
            case 0:
                cout << "Tam biet!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    return 0;
}
