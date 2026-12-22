#include "Menu.h"
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include "QuanLyKhoanThu.h"
using namespace std;

// Don gia (VND)
const long long GIA_DIEN = 3500;
const long long NUOC_KHOI = 10000;     // 1 khoi nuoc
const long long NUOC_NGUOI = 50000;    // 1 nguoi / thang
const long long RAC = 10000;
const long long INTERNET = 20000;
const long long GUI_XE = 20000;       // 1 xe / thang


//  CAC HAM NHAP DU LIEU (nhap sai thi bao va hoi lai, khong lam hong chuong trinh)
//  Cach lam: doc ca dong bang getline roi tu kiem tra, khong dung cin >>

void baoLoi(string thongDiep) {
    cout << "LOI: " << thongDiep << endl;
}

// Doc 1 dong, bo khoang trang o hai dau
string docDong(string nhac) {
    cout << nhac;
    string s;
    if (!getline(cin, s)) {            
        cout << "\nHet du lieu nhap, thoat.\n";
        exit(0);
    }
    while (!s.empty() && (s[s.size() - 1] == ' ' || s[s.size() - 1] == '\t' || s[s.size() - 1] == '\r'))
        s.erase(s.size() - 1);
    while (!s.empty() && (s[0] == ' ' || s[0] == '\t'))
        s.erase(0, 1);
    return s;
}

bool toanChuSo(string s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

// Chuoi khong rong, khong co dau '|' (dau '|' dung de ngan cach trong file)
string nhapChuoi(string nhac) {
    while (true) {
        string s = docDong(nhac);
        if (s.empty()) cout << "  Khong duoc de trong.\n";
        else if (s.find('|') != string::npos) cout << "  Khong duoc chua ky tu '|'.\n";
        else return s;
    }
}

// Chuoi chi gom chu so, dai tu minLen den maxLen (dung cho CCCD, so dien thoai)
string nhapChuoiSo(string nhac, size_t minLen, size_t maxLen) {
    while (true) {
        string s = docDong(nhac);
        if (toanChuSo(s) && s.size() >= minLen && s.size() <= maxLen) return s;
        cout << "  Chi nhap chu so, do dai tu " << minLen << " den " << maxLen << ".\n";
    }
}

// So nguyen khong am trong khoang [mn, mx]
long long nhapSo(string nhac, long long mn, long long mx) {
    while (true) {
        string s = docDong(nhac);
        if (toanChuSo(s) && s.size() <= 18) {
            long long x = atoll(s.c_str());
            if (x >= mn && x <= mx) return x;
        }
        cout << "  Nhap so nguyen tu " << mn << " den " << mx << ".\n";
    }
}

// So thuc (vd 25.5) trong khoang [mn, mx]
double nhapThuc(string nhac, double mn, double mx) {
    while (true) {
        string s = docDong(nhac);
        int soCham = 0, soChuSo = 0;
        bool hopLe = !s.empty() && s.size() <= 15;
        for (size_t i = 0; i < s.size(); i++) {
            if (s[i] == '.') soCham++;
            else if (s[i] >= '0' && s[i] <= '9') soChuSo++;
            else hopLe = false;
        }
        if (hopLe && soCham <= 1 && soChuSo >= 1) {
            double x = atof(s.c_str());
            if (x >= mn && x <= mx) return x;
        }
        cout << "  Nhap so tu " << mn << " den " << mx << ".\n";
    }
}

// Nhap ngay dang dd/mm/yyyy, tra ve doi tuong Ngay (sai thi hoi lai)
Ngay nhapNgay(string nhac) {
    while (true) {
        string s = docDong(nhac);
        Ngay n;
        if (Ngay::tuChuoi(s, n)) return n;
        cout << "  Ngay khong hop le, nhap dang dd/mm/yyyy.\n";
    }
}

// Nhap thang + nam, tra ve dang yyyymm (vd 202612)
int nhapThang() {
    int thang = (int)nhapSo("Thang (1-12): ", 1, 12);
    int nam = (int)nhapSo("Nam: ", 2000, 2100);
    return nam * 100 + thang;
}

// 202612 -> "12/2026"
string tenThang(int k) {
    return to_string(k % 100) + "/" + to_string(k / 100);
}

//  MENU

Menu::Menu(string tep) {
    tepDuLieu = tep;
    kho.tai(tepDuLieu);      // mo chuong trinh: doc lai du lieu da luu
}

void Menu::hienThi() const {
    cout << "\n===== QUAN LY NHA TRO =====\n";
    cout << " 1. Them phong\n";
    cout << " 2. Them nguoi thue\n";
    cout << " 3. Lap hop dong\n";
    cout << " 4. Them nguoi o ghep\n";
    cout << " 5. Tra phong\n";
    cout << " 6. Nhap chi so dien nuoc\n";
    cout << " 7. Lap hoa don thang\n";
    cout << " 8. Thanh toan hoa don\n";
    cout << " 9. Danh sach phong no\n";
    cout << "10. Thong ke thu theo thang\n";
    cout << "11. Danh sach phong\n";
    cout << "12. Danh sach hop dong\n";
    cout << "13. Xem chi tiet phong\n";
    cout << " 0. Thoat\n";
}

void Menu::chay() {
    int chon;
    do {
        hienThi();
        chon = (int)nhapSo("Chon: ", 0, 13 );
        switch (chon) {
            case 1: themPhong(); break;
            case 2: themNguoiThue(); break;
            case 3: lapHopDong(); break;
            case 4: themNguoiOGhep(); break;
            case 5: traPhong(); break;
            case 6: nhapChiSo(); break;
            case 7: lapHoaDon(); break;
            case 8: thanhToan(); break;
            case 9: danhSachPhongNo(); break;
            case 10: thongKeThu(); break;
            case 11: danhSachPhong(); break;
            case 12: danhSachHopDong(); break;
            case 13: xemChiTietPhong(); break;
        }
    } while (chon != 0);
}

void Menu::luu() const {
    if (kho.luu(tepDuLieu)) cout << "Da luu.\n";
    else baoLoi("Khong ghi duoc tep du lieu.");
}

// ---------- 1. Them phong ----------
void Menu::themPhong() {
    string ma = nhapChuoi("So phong: ");
    if (kho.timPhong(ma) != NULL) {
        baoLoi("So phong da ton tai.");
        return;
    }
    int loai = (int)nhapSo("Loai (1.Thuong 2.Gac lung 3.Khep kin): ", 1, 3);
    double dienTich = nhapThuc("Dien tich (m2): ", 1, 1000);
    double gia = nhapThuc("Gia phong/thang: ", 1, 1000000000);

    PhongTro* p = PhongFactory::taoPhong(loai, ma, dienTich, gia, "Trong");
    if (!kho.themPhong(p, loai)) {
        baoLoi("Khong tao duoc phong.");
        return;
    }
    luu();
}

// ---------- 2. Them nguoi thue ----------
void Menu::themNguoiThue() {
    string cccd = nhapChuoiSo("CCCD (9-12 chu so): ", 9, 12);
    if (kho.timNguoi(cccd) >= 0) {
        baoLoi("CCCD da ton tai.");
        return;
    }
    string ten = nhapChuoi("Ho ten: ");
    string sdt = nhapChuoiSo("So dien thoai (10-11 chu so): ", 10, 11);
    kho.dsNguoi.push_back(NguoiThue(cccd, ten, sdt));
    luu();
}

// Them 1 nguoi vao hop dong hd (dung cho lap hop dong va them nguoi o ghep)
bool Menu::themNguoiO(HopDongThue& hd) {
    string cccd = nhapChuoiSo("CCCD nguoi o (9-12 chu so): ", 9, 12);
    int vt = kho.timNguoi(cccd);
    if (vt < 0) {
        baoLoi("Chua co nguoi thue nay (chon muc 2 truoc).");
        return false;
    }
    int hdKhac = kho.timHopDongCuaNguoi(cccd);
    if (hdKhac >= 0) {
        baoLoi("Nguoi nay dang o trong hop dong " + kho.dsHopDong[hdKhac].getMaHD() + ".");
        return false;
    }
    string loi = hd.themNguoiOGhep(kho.dsNguoi[vt]);   // "" nghia la thanh cong
    if (loi != "") {
        baoLoi(loi);
        return false;
    }
    return true;
}

// ---------- 3. Lap hop dong ----------
void Menu::lapHopDong() {
    string maHD = nhapChuoi("Ma hop dong: ");
    if (kho.timHopDong(maHD) >= 0) {
        baoLoi("Ma hop dong da ton tai.");
        return;
    }
    string maPhong = nhapChuoi("So phong: ");
    PhongTro* p = kho.timPhong(maPhong);
    if (p == NULL) {
        baoLoi("Khong tim thay phong.");
        return;
    }
    if (kho.timHopDongHieuLuc(maPhong) >= 0) {
        baoLoi("Phong dang co hop dong hieu luc.");
        return;
    }
    Ngay ngayBD = nhapNgay("Ngay bat dau (dd/mm/yyyy): ");
    Ngay ngayKT = nhapNgay("Ngay ket thuc du kien (dd/mm/yyyy): ");
    while (ngayKT < ngayBD) {
        cout << "  Ngay ket thuc khong duoc truoc ngay bat dau.\n";
        ngayKT = nhapNgay("Ngay ket thuc du kien (dd/mm/yyyy): ");
    }
    int toiDa = (int)nhapSo("So nguoi o toi da (1-10): ", 1, 10);

    HopDongThue hd(maHD, maPhong, ngayBD, ngayKT, p->getGiaThue(), toiDa);
    cout << "Nguoi thue dai dien:\n";
    if (!themNguoiO(hd)) return;             // loi thi huy hop dong

    // Hoi them nguoi o ghep cho den khi du nguoi hoac chon "Khong"
    while ((int)hd.getDsNguoiO().size() < toiDa &&
           nhapSo("Them nguoi o ghep? (0.Khong 1.Co): ", 0, 1) == 1) {
        themNguoiO(hd);                      // loi thi bao roi hoi tiep
    }
    kho.dsHopDong.push_back(hd);
    p->setTrangThai("Dang thue");
    luu();
}

// ---------- 4. Them nguoi o ghep ----------
void Menu::themNguoiOGhep() {
    string maHD = nhapChuoi("Ma hop dong: ");
    int vt = kho.timHopDong(maHD);
    if (vt < 0) {
        baoLoi("Khong tim thay hop dong.");
        return;
    }
    if (themNguoiO(kho.dsHopDong[vt])) luu();
}

// ---------- 5. Tra phong ----------
void Menu::traPhong() {
    string maHD = nhapChuoi("Ma hop dong: ");
    int vt = kho.timHopDong(maHD);
    if (vt < 0) {
        baoLoi("Khong tim thay hop dong.");
        return;
    }
    Ngay ngay = nhapNgay("Ngay tra phong (dd/mm/yyyy): ");
    string loi = kho.dsHopDong[vt].traPhong(ngay);
    if (loi != "") {
        baoLoi(loi);
        return;
    }
    PhongTro* p = kho.timPhong(kho.dsHopDong[vt].getMaPhong());
    if (p != NULL) p->setTrangThai("Trong");
    cout << "Da tra phong.\n";
    luu();
}

// ---------- 6. Nhap chi so dien nuoc ----------
void Menu::nhapChiSo() {
    string ma = nhapChuoi("So phong: ");
    if (kho.timHopDongHieuLuc(ma) < 0) {
        baoLoi("Phong chua co hop dong hieu luc.");
        return;
    }
    int thang = nhapThang();

    // Chi so cua thang gan nhat (neu co): lam chi so cu cho thang nay
    int truoc = kho.timChiSoMoiNhat(ma);
    if (truoc >= 0 && kho.dsChiSo[truoc].thang >= thang) {
        baoLoi("Da co chi so thang " + tenThang(kho.dsChiSo[truoc].thang) + ", phai nhap thang sau do.");
        return;
    }

    const long long MAX = 1000000;
    ChiSo c;
    c.maPhong = ma;
    c.thang = thang;
    c.nuocCu = 0;
    c.nuocMoi = 0;

    if (truoc >= 0) {
        c.dienCu = kho.dsChiSo[truoc].dienMoi;
        cout << "Chi so dien cu: " << c.dienCu << '\n';
    } else {
        c.dienCu = nhapSo("Chi so dien cu: ", 0, MAX);
    }
    c.dienMoi = nhapSo("Chi so dien moi: ", c.dienCu, MAX);

    c.nuocTheoKhoi = (int)nhapSo("Tinh nuoc (0.Theo dau nguoi 1.Theo khoi): ", 0, 1);
    if (c.nuocTheoKhoi == 1) {
        if (truoc >= 0 && kho.dsChiSo[truoc].nuocTheoKhoi == 1) {
            c.nuocCu = kho.dsChiSo[truoc].nuocMoi;
            cout << "Chi so nuoc cu: " << c.nuocCu << '\n';
        } else {
            c.nuocCu = nhapSo("Chi so nuoc cu: ", 0, MAX);
        }
        c.nuocMoi = nhapSo("Chi so nuoc moi: ", c.nuocCu, MAX);
    }
    c.soXe = (int)nhapSo("So xe gui: ", 0, 20);
    c.internet = (int)nhapSo("Dung internet (0.Khong 1.Co): ", 0, 1);

    kho.dsChiSo.push_back(c);
    luu();
}

// ---------- 7. Lap hoa don thang ----------
void Menu::lapHoaDon() {
    string ma = nhapChuoi("So phong: ");
    int vtHD = kho.timHopDongHieuLuc(ma);
    if (vtHD < 0) {
        baoLoi("Phong chua co hop dong hieu luc.");
        return;
    }
    int thang = nhapThang();
    int vtCS = kho.timChiSo(ma, thang);
    if (vtCS < 0) {
        baoLoi("Chua nhap chi so thang nay.");
        return;
    }
    HopDongThue& hd = kho.dsHopDong[vtHD];
    ChiSo c = kho.dsChiSo[vtCS];
    int soNguoi = (int)hd.getDsNguoiO().size();

    // Buoc 1: tao cac khoan thu (moi khoan la mot lop con cua KhoanThu)
    QuanLyKhoanThu ql;
    ql.ThemKhoanThu(new TienPhong(hd.getGiaThue()));
    ql.ThemKhoanThu(new TienDien((double)c.dienCu, (double)c.dienMoi, GIA_DIEN));
    if (c.nuocTheoKhoi == 1)
        ql.ThemKhoanThu(new TienNuoc((double)(c.nuocMoi - c.nuocCu), NUOC_KHOI));
    else
        ql.ThemKhoanThu(new TienNuocTheoDauNguoi(soNguoi, NUOC_NGUOI));
    ql.ThemKhoanThu(new TienDichVu((double)(RAC + c.internet * INTERNET + c.soXe * GUI_XE)));

    // Buoc 2: doi sang dang (ten, so tien) de dua cho HoaDonThang::lap()
    vector<KhoanThuHoaDon> dsKhoanThu;
    const vector<KhoanThu*>& dsKT = ql.getDsKhoanThu();
    for (size_t i = 0; i < dsKT.size(); i++) {
        KhoanThuHoaDon kt;
        kt.TenKhoanThu = dsKT[i]->getTenKhoanThu();
        kt.SoTien = (long long)(dsKT[i]->tinhTien() + 0.5);   // lam tron
        dsKhoanThu.push_back(kt);
    }

    // Buoc 3: danh sach nguoi o (de chia tien)
    vector<string> dsNguoi;
    const vector<NguoiThue>& nguoiO = hd.getDsNguoiO();
    for (size_t i = 0; i < nguoiO.size(); i++) dsNguoi.push_back(nguoiO[i].getCCCD());

    // Buoc 4: lap hoa don (tinh tong, chia tien cho tung nguoi)
    string thangStr = tenThang(thang);
    if (!kho.hoaDon.lap(ma, thangStr, dsKhoanThu, dsNguoi)) {
        baoLoi("Hoa don thang nay da lap.");
        return;
    }
    kho.hoaDon.HienThiHoaDon(ma, thangStr);
    luu();
}

// ---------- 8. Thanh toan ----------
void Menu::thanhToan() {
    string ma = nhapChuoi("So phong: ");
    int thang = nhapThang();
    kho.hoaDon.ThanhToan(ma, tenThang(thang));
    luu();
}

// ---------- 9. Danh sach phong no ----------
void Menu::danhSachPhongNo() const {
    kho.hoaDon.DanhSachPhongNo();
}

// ---------- 10. Thong ke thu theo thang ----------
void Menu::thongKeThu() const {
    int thang = nhapThang();
    kho.hoaDon.ThongKeDoanhThu(tenThang(thang));
}

// ---------- 11. Danh sach phong ----------
void Menu::danhSachPhong() const {
    if (kho.soPhong() == 0) {
        cout << "Chua co phong nao.\n";
        return;
    }
    for (int i = 0; i < kho.soPhong(); i++) {
        kho.layPhong(i)->hienThiThongTin();   // moi loai phong tu in 
        cout << '\n';
    }
}

// ---------- 12. Danh sach hop dong ----------
void Menu::danhSachHopDong() const {
    if (kho.dsHopDong.empty()) {
        cout << "Chua co hop dong nao.\n";
        return;
    }
    for (size_t i = 0; i < kho.dsHopDong.size(); i++) kho.dsHopDong[i].xuat();
}

// ---------- 13. Xem chi tiet phong ----------
void Menu::xemChiTietPhong() {
    string ma = nhapChuoi("So phong: ");
    PhongTro* p = kho.timPhong(ma);
    if (p == NULL) {
        baoLoi("Khong tim thay phong.");
        return;
    }
    cout << defaultfloat << setprecision(15);   
    p->hienThiThongTin();
    cout << '\n';

    // Hop dong dang thue va nguoi o
    int vtHD = kho.timHopDongHieuLuc(ma);
    if (vtHD < 0) cout << "Phong chua co hop dong hieu luc.\n";
    else kho.dsHopDong[vtHD].xuat();

    // Chi so dien nuoc
    int vtCS = kho.timChiSoMoiNhat(ma);
    if (vtCS < 0) cout << "Chua co chi so dien nuoc.\n";
    else {
        const ChiSo& c = kho.dsChiSo[vtCS];
        cout << "Chi so thang " << tenThang(c.thang) << ": dien " << c.dienMoi;
        if (c.nuocTheoKhoi == 1) cout << ", nuoc " << c.nuocMoi;
        cout << '\n';
    }

    // Cac hoa don chua thanh toan
    long long tongNo = 0;
    const vector<HoaDon>& ds = kho.hoaDon.getDsHoaDon();
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].getMaPhong() == ma && !ds[i].isDaThanhToan()) {
            cout << "No thang " << ds[i].getThang() << ": " << ds[i].getTongTien() << " dong\n";
            tongNo += ds[i].getTongTien();
        }
    }
    cout << "Tong no: " << tongNo << " dong\n";
}
