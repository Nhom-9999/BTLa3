
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// 1. LOP PHONG TRO

class PhongTro {
private:
    string MaPhong;
    long long TienPhong;
    int SoDien;
    int SoNuoc;
    long long TienDichVu;

public:
    PhongTro(string ma, long long tien, int dien, int nuoc, long long dichvu) {
        MaPhong = ma;
        TienPhong = tien;
        SoDien = dien;
        SoNuoc = nuoc;
        TienDichVu = dichvu;
    }

    string getMaPhong() const {
        return MaPhong;
    }

    long long getTienPhong() const {
        return TienPhong;
    }

    int getSoDien() const {
        return SoDien;
    }

    int getSoNuoc() const {
        return SoNuoc;
    }

    long long getTienDichVu() const {
        return TienDichVu;
    }
};

// 2. LOP KHOAN THU 

class KhoanThu {
public:
    virtual long long TinhTien(const PhongTro& p,   int SoNguoi) = 0;

    virtual ~KhoanThu() {}
};

	// Tien phong
class TienPhong : public KhoanThu {
public:
    long long TinhTien(const PhongTro& p, int SoNguoi) {
        return p.getTienPhong();
    }
};

	// Tien dien
class TienDien : public KhoanThu {
public:
    long long TinhTien(const PhongTro& p, int SoNguoi) {
        return p.getSoDien() * 3500LL;
    }
};

	// Tien nuoc theo khoi
class TienNuocTheoKhoi : public KhoanThu {
public:
    long long TinhTien(const PhongTro& p, int SoNguoi) {
        return p.getSoNuoc() * 15000LL;
    }
};

	// Tien nuoc theo dau nguoi
class TienNuocTheoNguoi : public KhoanThu {
public:
    long long TinhTien(const PhongTro& p, int SoNguoi) {
        return SoNguoi * 50000LL;
    }
};

// 3. LOP HOA DON 

class HoaDon {
public:
    string MaPhong;
    string thang;
    long long TongTien;
    vector<string> dsNguoi;
    vector<long long> TienTungNguoi;
    bool DaThanhToan;

    HoaDon() {
        TongTien = 0;
        DaThanhToan = false;
    }
};

// 4. LOP HOA DON THANG 

class HoaDonThang {
private:
    static vector<HoaDon> dsHoaDon;

protected:
    // Ham ao de cac lop con thay doi cach tinh tien nuoc
    virtual long long TinhTienNuoc(const PhongTro& p, int SoNguoi) = 0;

public:
    // TEMPLATE METHOD: Lap hoa don
    void lap(const PhongTro& p,
             vector<string> dsNguoi, string thang) {

        int SoNguoi = dsNguoi.size();

        if (SoNguoi == 0) {
            cout << "Phong chua co nguoi thue!\n";
            return;
        }

        // Kiem tra hoa don da ton tai
        for (int i = 0; i < dsHoaDon.size(); i++) {
            if (dsHoaDon[i].MaPhong == p.getMaPhong()
                && dsHoaDon[i].thang == thang) {
                cout << "Hoa don da ton tai!\n";
                return;
            }
        }

        HoaDon hd;
        hd.MaPhong = p.getMaPhong();
        hd.thang = thang;
        hd.dsNguoi = dsNguoi;

        // 1. Tinh tien phong
        TienPhong tp;
        long long tien1 = tp.TinhTien(p, SoNguoi);

        // 2. Tinh tien dien
        TienDien td;
        long long tien2 = td.TinhTien(p, SoNguoi);

        // 3. Tinh tien nuoc
        long long tien3 = TinhTienNuoc(p, SoNguoi);

        // 4. Tinh tien dich vu
        long long tien4 = p.getTienDichVu();

        // 5. Tong hop cac khoan thu
        hd.TongTien = tien1 + tien2 + tien3 + tien4;

        // 6. Chia tien cho nguoi o ghep
        long long TienMoiNguoi = hd.TongTien / SoNguoi;
        long long PhanDu = hd.TongTien % SoNguoi;

        for (int i = 0; i < SoNguoi; i++) {
            long long tien = TienMoiNguoi;

            // Phan du cong them cho nhung nguoi dau tien
            if (i < PhanDu) {
                tien++;
            }

            hd.TienTungNguoi.push_back(tien);
        }

        // Luu hoa don
        dsHoaDon.push_back(hd);

        // Hien thi hoa don
        cout << "\n HOA DON THANG \n";
        cout << "Ma phong: " << hd.MaPhong << endl;
        cout << "Thang: " << hd.thang << endl;
        cout << "Tien phong: " << tien1 << endl;
        cout << "Tien dien: " << tien2 << endl;
        cout << "Tien nuoc: " << tien3 << endl;
        cout << "Tien dich vu: " << tien4 << endl;
        cout << "Tong tien: " << hd.TongTien << endl;

        cout << "\nTien tung nguoi phai tra:\n";

        for (int i = 0; i < SoNguoi; i++) {
            cout << dsNguoi[i] << ": "
                 << hd.TienTungNguoi[i] << " dong\n";
        }
    }

    // Danh sach phong no
    void DanhSachPhongNo() {
        cout << "\n DANH SACH PHONG NO \n";

        bool CoNo = false;

        for (int i = 0; i < dsHoaDon.size(); i++) {
            if (dsHoaDon[i].DaThanhToan == false) {
                CoNo = true;

                cout << "\nMa phong: "
                     << dsHoaDon[i].MaPhong << endl;

                cout << "Thang: "
                     << dsHoaDon[i].thang << endl;

                cout << "Tong tien no: "
                     << dsHoaDon[i].TongTien << " dong\n";
            }
        }

        if (CoNo == false) {
            cout << "Khong co phong no!\n";
        }
    }

    // Thanh toan hoa don
    void ThanhToan(string MaPhong, string thang) {
        for (int i = 0; i < dsHoaDon.size(); i++) {
            if (dsHoaDon[i].MaPhong == MaPhong
                && dsHoaDon[i].thang == thang) {

                if (dsHoaDon[i].DaThanhToan == true) {
                    cout << "Hoa don da thanh toan!\n";
                    return;
                }

                dsHoaDon[i].DaThanhToan = true;
                cout << "Thanh toan thanh cong!\n";
                return;
            }
        }

        cout << "Khong tim thay hoa don!\n";
    }

    // Thong ke doanh thu theo thang
    void ThongKeDoanhThu(string thang) {
        long long TongTien = 0;
        long long DaThu = 0;
        long long ChuaThu = 0;

        for (int i = 0; i < dsHoaDon.size(); i++) {
            if (dsHoaDon[i].thang == thang) {
                TongTien += dsHoaDon[i].TongTien;

                if (dsHoaDon[i].DaThanhToan == true) {
                    DaThu += dsHoaDon[i].TongTien;
                }
                else {
                    ChuaThu += dsHoaDon[i].TongTien;
                }
            }
        }

        cout << "\n========== THONG KE DOANH THU ==========\n";
        cout << "Thang: " << thang << endl;
        cout << "Tong tien phai thu: " << TongTien << endl;
        cout << "Tien da thu: " << DaThu << endl;
        cout << "Tien chua thu: " << ChuaThu << endl;
    }

    virtual ~HoaDonThang() {}
};

	// Khoi tao danh sach hoa don
vector<HoaDon> HoaDonThang::dsHoaDon;


// 5. CAC LOAI HOA DON 

	// Hoa don tinh nuoc theo khoi
class HoaDonTheoKhoi : public HoaDonThang {
protected:
    long long TinhTienNuoc(const PhongTro& p, int SoNguoi) {
        TienNuocTheoKhoi tn;
        return tn.TinhTien(p, SoNguoi);
    }
};

	// Hoa don tinh nuoc theo dau nguoi
class HoaDonTheoNguoi : public HoaDonThang {
protected:
    long long TinhTienNuoc(const PhongTro& p, int SoNguoi) {
        TienNuocTheoNguoi tn;
        return tn.TinhTien(p, SoNguoi);
    }
};


// 6. HAM MAIN KIEM THU 

int main() {
    // Tao phong tro
    // Ma phong, tien phong, so dien, so nuoc, tien dich vu
    PhongTro p("P01", 1000000, 100, 10, 50000);

    // Danh sach nguoi thue
    vector<string> dsNguoi;
    dsNguoi.push_back("NT01");
    dsNguoi.push_back("NT02");
    dsNguoi.push_back("NT03");

    // Chon cach tinh tien nuoc theo khoi
    HoaDonTheoKhoi hd;

    // Lap hoa don
    hd.lap(p, dsNguoi, "12/2026");

    // Hien thi phong no
    hd.DanhSachPhongNo();

    // Thanh toan hoa don
    hd.ThanhToan("P01", "12/2026");

    // Thong ke doanh thu
    hd.ThongKeDoanhThu("12/2026");

    return 0;
}

