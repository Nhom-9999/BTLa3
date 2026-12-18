#include <iostream>
#include <string>
#include <iomanip>
#include <vector>

using namespace std;

class NguoiThue {
private:
    int cccd;
    string ten;
    int sdt;

public:
    NguoiThue() : cccd(0), sdt(0) {}
    // Ham tao (constructor) mac dinh khong tham so.
    // Gan san cccd = 0, sdt = 0 khi tao bien dang: NguoiThue nt;

    NguoiThue(int cccd, string ten, int sdt)
        : cccd(cccd), ten(ten), sdt(sdt) {}
    // Ham tao co 3 tham so.
    // Danh sach khoi tao phia sau dau ":" gan gia tri tham so vao cac thuoc tinh tuong ung.

    void nhap() {
        cout << "  Nhap ho va ten: ";
        getline(cin, ten);
        cout << "  Nhap CCCD: ";
        cin >> cccd;
        cout << "  Nhap so dien thoai: ";
        cin >> sdt;
        cin.ignore(); // Xóa ky tu Enter ('\n') con sot lai trong bo dem .
    }

    void xuat() const {
        cout << left << setw(20) << ten
             << setw(16) << cccd
             << setw(14) << sdt << endl;
    }

	// Cac ham getter: lay gia tri thuoc tinh private ra ngoai
    string getTen() const { return ten; }
    int getCCCD() const { return cccd; }
    int getSDT() const { return sdt; }

	// Cac ham setter: cho phep cap nhat lai gia tri thuoc tinh private tu ben ngoai
    void setTen(string tenMoi) { ten = tenMoi; }
    void setSDT(int sdtMoi) { sdt = sdtMoi; }
};

class HopDongThue {
private:
    string maHD;
    string maPhong;
    string ngayBatDau;
    string ngayKetThuc;
    double giaThue;
    int soNguoiToiDa;
    bool dangHieuLuc; // Trang thai hop dong: true (dang thue), false (da tra phong).
    vector<NguoiThue> dsNguoiO; // Danh sach cac doi tuong NguoiThue dang o trong phòng này.

public:
    HopDongThue() : giaThue(0), soNguoiToiDa(1), dangHieuLuc(true) {}

    bool taoHopDong(const vector<NguoiThue>& dsNguoiThueHeThong) {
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
        // Neu nguoi dung nhap so <= 0 thi tu dong ep ve 1 nguoi de hop ly.

        int cccd;
        cout << "Nhap so CCCD nguoi thue dai dien (phai co trong he thong): ";
        cin >> cccd;
        cin.ignore();

        for (size_t i = 0; i < dsNguoiThueHeThong.size(); i++) {
        	// Duyet tu phan tu 0 den cuoi danh sach nguoi thue he thong (size_t là kieu so nguyen khong am).
            if (dsNguoiThueHeThong[i].getCCCD() == cccd) {
                dsNguoiO.push_back(dsNguoiThueHeThong[i]); // Them nguoi do vao cuoi vector dsNguoiO.
                dangHieuLuc = true; // Dat trang thai hop dong dang co hieu luc.
                cout << "=> Tao hop dong thue phong thanh cong!\n";
                return true;
            }
        }

        cout << "=> Khong tim thay nguoi thue co CCCD " << cccd << "!\n";
        return false;
    }

    void themNguoiOGhep(const NguoiThue& nt) {
        if (!dangHieuLuc) {
            cout << "=> Hop dong da ket thuc, khong the them nguoi!\n";
            return;
        }
        if ((int)dsNguoiO.size() >= soNguoiToiDa) {
        	// Ep kieu kich thuoc vector sang int roi so sanh voi so nguoi toi da.
            cout << "=> Phong da du so nguoi toi da (" << soNguoiToiDa << " nguoi)!\n";
            return;
        }
        for (size_t i = 0; i < dsNguoiO.size(); i++) {
            if (dsNguoiO[i].getCCCD() == nt.getCCCD()) {
                cout << "=> Nguoi thue nay da co trong hop dong!\n";
                return;
            }
        }
        dsNguoiO.push_back(nt); // Qua het 3 kiem tra tren thi them nguoi o ghep vao danh sach.
        cout << "=> Da them " << nt.getTen() << " vao phong " << maPhong << ".\n";
    }

    void traPhong(const string& ngayTra) {
        if (!dangHieuLuc) {
            cout << "=> Hop dong nay da duoc tra phong truoc do!\n";
            return;
        }
        ngayKetThuc = ngayTra;  // Cap nhat lai ngay ket thuc bang ngay tra phong thuc te.
        dangHieuLuc = false;  // Doi trang thai hop dong thanh het hieu luc.
        cout << "=> Da xu ly tra phong " << maPhong << " thanh cong (Ngay tra: " << ngayTra << ").\n";
    }

    void kiemTraTrangThai() const {
        cout << "Ma HD: " << maHD << " | Phong: " << maPhong << endl;
        cout << "  Trang thai: " << (dangHieuLuc ? "DANG THUE (Hieu luc)" : "DA TRA PHONG (Het hieu luc)") << endl;
        // Toan tu 3 ngoi (dieu kien ? gia_tri_neu_dung : gia_tri_neu_sai).
        cout << "  So nguoi o ghep: " << dsNguoiO.size() << " / " << soNguoiToiDa;
        if (dangHieuLuc && (int)dsNguoiO.size() < soNguoiToiDa) {
            cout << " (Con trong " << (soNguoiToiDa - (int)dsNguoiO.size()) << " cho)";
        } else if (dangHieuLuc) {
            cout << " (Da du nguoi)";
        }
        cout << endl;
    }

    void xuat() const {
        cout << "------------------------------------------------------------\n";
        cout << "Ma HD: " << maHD << " | Phong: " << maPhong
             << " | Gia: " << fixed << setprecision(0) << giaThue << " VND\n";
             // fixed << setprecision(0): in so tien day du dang so thuong (vd: 3000000)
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

    string getMaHD() const { return maHD; }
    string getMaPhong() const { return maPhong; }
    bool isDangHieuLuc() const { return dangHieuLuc; }
};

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
