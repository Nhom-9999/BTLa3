
#include<iostream>
#include<string>
#include<vector>
using namespace std;

// 1. LOP CHA TRUU TUONG
class KhoanThu {
protected:
    string TenKhoanThu;

public:
    // Constructor
    KhoanThu(string ten) {
        TenKhoanThu = ten;
    }

    // Getter
    string getTenKhoanThu() const {
        return TenKhoanThu;
    }

    // Ham thuan ao
    virtual double tinhTien() const = 0;

    // Hien thi thong tin chung
    void hienThiThongTinChung() const {
        cout << "\nTen khoan thu: " << TenKhoanThu;
        cout << "\nSo tien: " << tinhTien();
    }

    // Hien thi thong tin
    virtual void hienThiThongTin() const {
        hienThiThongTinChung();
    }

    // Destructor ao
    virtual ~KhoanThu() {}
};


// 2. LOP TIEN PHONG
class TienPhong : public KhoanThu {
private:
    double GiaThue;

public:
    TienPhong(double gia)
        : KhoanThu("Tien phong") {
        GiaThue = gia;
    }

    double tinhTien() const override {
        return GiaThue;
    }
};


// 3. LOP TIEN DIEN
class TienDien : public KhoanThu {
private:
    double ChiSoCu;
    double ChiSoMoi;
    double DonGia;

public:
    TienDien(double cu, double moi, double gia)
        : KhoanThu("Tien dien") {
        ChiSoCu = cu;
        ChiSoMoi = moi;
        DonGia = gia;
    }

    double tinhTien() const override {
        return (ChiSoMoi - ChiSoCu) * DonGia;
    }
};


// 4. LOP TIEN NUOC
class TienNuoc : public KhoanThu {
private:
    double SoKhoiNuoc;
    double DonGia;

public:
    TienNuoc(double khoi, double gia)
        : KhoanThu("Tien nuoc") {
        SoKhoiNuoc = khoi;
        DonGia = gia;
    }

    double tinhTien() const override {
        return SoKhoiNuoc * DonGia;
    }
};


// 5. LOP TIEN NUOC THEO DAU NGUOI
class TienNuocTheoDauNguoi : public KhoanThu {
private:
    int SoNguoi;
    double TienMoiNguoi;

public:
    TienNuocTheoDauNguoi(int nguoi, double tien)
        : KhoanThu("Tien nuoc theo dau nguoi") {
        SoNguoi = nguoi;
        TienMoiNguoi = tien;
    }

    double tinhTien() const override {
        return SoNguoi * TienMoiNguoi;
    }
};


// 6. LOP TIEN DICH VU
class TienDichVu : public KhoanThu {
private:
    double SoTienDichVu;

public:
    TienDichVu(double tien)
        : KhoanThu("Tien dich vu") {
        SoTienDichVu = tien;
    }

    double tinhTien() const override {
        return SoTienDichVu;
    }
};


// 7. QUAN LY KHOAN THU
class QuanLyKhoanThu {
private:
    vector<KhoanThu*> dsKhoanThu;

public:
    void ThemKhoanThu(KhoanThu* k);
    void hienThiDanhSach();
    double tinhTongTien();

    ~QuanLyKhoanThu();
};


// Them khoan thu
void QuanLyKhoanThu::ThemKhoanThu(KhoanThu* k) {
    if (k == NULL) {
        cout << "Khoan thu khong hop le!";
        return;
    }

    if (k->tinhTien() < 0) {
        cout << "So tien khong hop le!";
        delete k;
        return;
    }

    dsKhoanThu.push_back(k);

    cout << "Them khoan thu thanh cong!";
}


// Hien thi danh sach
void QuanLyKhoanThu::hienThiDanhSach() {
    if (dsKhoanThu.empty()) {
        cout << "Danh sach khoan thu trong!";
        return;
    }

    for (int i = 0; i < dsKhoanThu.size(); i++) {
        cout << "\n===== KHOAN THU " << i + 1 << " =====";
        dsKhoanThu[i]->hienThiThongTin();
        cout << endl;
    }
}


// Tinh tong tien
double QuanLyKhoanThu::tinhTongTien() {
    double tong = 0;

    for (int i = 0; i < dsKhoanThu.size(); i++) {
        tong += dsKhoanThu[i]->tinhTien();
    }

    return tong;
}


// Destructor
QuanLyKhoanThu::~QuanLyKhoanThu() {
    for (int i = 0; i < dsKhoanThu.size(); i++) {
        delete dsKhoanThu[i];
    }
}

