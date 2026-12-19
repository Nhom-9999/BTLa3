#include<iostream>
#include<string>
#include<vector>
using namespace std;

// 1. LOP CHA TRUU TUONG
class PhongTro {
protected:
    string SoPhong;
    double DienTich;
    double GiaThue;
    string TrangThai;

public:
    // Constructor
    PhongTro(string so, double dt, double gia, string tt) {
        SoPhong = so;
        DienTich = dt;
        GiaThue = gia;
        TrangThai = tt;
    }

    // Getter
    string getSoPhong() const {
        return SoPhong;
    }

    double getDienTich() const {
        return DienTich;
    }

    double getGiaThue() const {
        return GiaThue;
    }

    string getTrangThai() const {
        return TrangThai;
    }

    // Setter
    void setDienTich(double dt) {
        DienTich = dt;
    }

    void setGiaThue(double gia) {
        GiaThue = gia;
    }

    void setTrangThai(string tt) {
        TrangThai = tt;
    }

    // Hien thi thong tin chung
    void hienThiThongTinChung() const {
        cout << "\nSo phong: " << SoPhong;
        cout << "\nDien tich: " << DienTich;
        cout << "\nGia thue: " << GiaThue;
        cout << "\nTrang thai: " << TrangThai;
    }

    // Ham thuan ao
    virtual void hienThiThongTin() const = 0;

    // Destructor ao
    virtual ~PhongTro() {}
};


// 2. LOP PHONG THUONG
class PhongThuong : public PhongTro {
public:
    PhongThuong(string so, double dt, double gia, string tt)
        : PhongTro(ma, dt, gia, tt) {}

    void hienThiThongTin() const override {
        cout << "\nLoai phong: Phong thuong";
        hienThiThongTinChung();
    }
};


// 3. LOP PHONG GAC LUNG
class PhongGacLung : public PhongTro {
public:
    PhongGacLung(string so, double dt, double gia, string tt)
        : PhongTro(ma, dt, gia, tt) {}

    void hienThiThongTin() const override {
        cout << "\nLoai phong: Phong gac lung";
        hienThiThongTinChung();
    }
};


// 4. LOP PHONG KHEP KIN
class PhongKhepKin : public PhongTro {
public:
    PhongKhepKin(string so, double dt, double gia, string tt)
        : PhongTro(ma, dt, gia, tt) {}

    void hienThiThongTin() const override {
        cout << "\nLoai phong: Phong khep kin";
        hienThiThongTinChung();
    }
};
// 5. PHONG FACTORY
class PhongFactory {
public:
    static PhongTro* taoPhong(int loai, string so, double dt,
                              double gia, string tt) {
        switch (loai) {
            case 1:
                return new PhongThuong(ma, dt, gia, tt);

            case 2:
                return new PhongGacLung(ma, dt, gia, tt);

            case 3:
                return new PhongKhepKin(ma, dt, gia, tt);

            default:
                return NULL;
        }
    }
};
//6. QUAN LY PHONG
class QuanLyPhong {
private:
    vector<PhongTro*> dsPhong;

public:
    bool kiemTraSoPhong(string so);
    void ThemPhong(PhongTro* p);
    PhongTro* timKiemPhong(string so);
    void hienThiDanhSach();

    ~QuanLyPhong();
};
bool QuanLyPhong::kiemTraMaPhong(string so) {
    for (int i = 0; i < dsPhong.size(); i++) {
        if (dsPhong[i]->getSoPhong() == so) {
            return false;
        }
    }
    return true;
}
void QuanLyPhong::ThemPhong(PhongTro* p) {
    if (p == NULL) {
        cout << "Phong khong hop le!";
        return;
    }

    if (p->getSoPhong().empty()) {
        cout << "Ma phong khong duoc de trong!";
        delete p;
        return;
    }

    if (p->getDienTich() <= 0 || p->getGiaThue() <= 0) {
        cout << "Dien tich hoac gia thue khong hop le!";
        delete p;
        return;
    }

    if (!kiemTraMaPhong(p->getSoPhong())) {
        cout << "Ma phong da ton tai!";
        delete p;
        return;
    }

    dsPhong.push_back(p);

    cout << "Them phong thanh cong!";
}

PhongTro* QuanLyPhong::timKiemPhong(string so) {
    for (int i = 0; i < dsPhong.size(); i++) {
        if (dsPhong[i]->getSoPhong() == so) {
            return dsPhong[i];
        }
    }

    return NULL;
}
void QuanLyPhong::hienThiDanhSach() {
    if (dsPhong.empty()) {
        cout << "Danh sach phong trong!";
        return;
    }

    for (int i = 0; i < dsPhong.size(); i++) {
        cout << "\n===== PHONG " << i + 1 << " =====";
        dsPhong[i]->hienThiThongTin();
        cout << endl;
    }
}
QuanLyPhong::~QuanLyPhong() {
    for (int i = 0; i < dsPhong.size(); i++) {
        delete dsPhong[i];
    }
}
