#include "Ngay.h"

static bool laNamNhuan(int nam) {
    return (nam % 4 == 0 && nam % 100 != 0) || nam % 400 == 0;
}

static int soNgayTrongThang(int thang, int nam) {
    int bang[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (thang == 2 && laNamNhuan(nam)) return 29;
    return bang[thang - 1];
}

Ngay::Ngay() : ngay(1), thang(1), nam(2000) {}

Ngay::Ngay(int ngay, int thang, int nam) : ngay(ngay), thang(thang), nam(nam) {}

int Ngay::getNgay() const { return ngay; }
int Ngay::getThang() const { return thang; }
int Ngay::getNam() const { return nam; }

bool Ngay::laHopLe() const {
    if (nam < 2000 || nam > 2100 || thang < 1 || thang > 12) return false;
    return ngay >= 1 && ngay <= soNgayTrongThang(thang, nam);
}

string Ngay::toString() const {
    string s = "";
    if (ngay < 10) s = s + "0";
    s = s + to_string(ngay) + "/";
    if (thang < 10) s = s + "0";
    s = s + to_string(thang) + "/" + to_string(nam);
    return s;
}

// Doc ngay tu chuoi "dd/mm/yyyy". Dung dinh dang va ngay co that thi gan vao ketQua, tra ve true.
bool Ngay::tuChuoi(string s, Ngay& ketQua) {
    if (s.size() != 10 || s[2] != '/' || s[5] != '/') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (s[i] < '0' || s[i] > '9') return false;
    }
    int d = (s[0] - '0') * 10 + (s[1] - '0');
    int m = (s[3] - '0') * 10 + (s[4] - '0');
    int y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    Ngay tam(d, m, y);
    if (!tam.laHopLe()) return false;
    ketQua = tam;
    return true;
}

// Dem so ngay tu 01/01/0001 den ngay nay (de tru hai ngay cho nhau)
int Ngay::soNgay() const {
    int tong = 0;
    for (int n = 1; n < nam; n++) tong += laNamNhuan(n) ? 366 : 365;   // cac nam truoc
    for (int t = 1; t < thang; t++) tong += soNgayTrongThang(t, nam);  // cac thang truoc trong nam
    return tong + ngay;
}

// ---------------- Toan tu ----------------
bool Ngay::operator<(const Ngay& b) const {
    if (nam != b.nam) return nam < b.nam;
    if (thang != b.thang) return thang < b.thang;
    return ngay < b.ngay;
}

bool Ngay::operator==(const Ngay& b) const {
    return ngay == b.ngay && thang == b.thang && nam == b.nam;
}

bool Ngay::operator!=(const Ngay& b) const { return !(*this == b); }
bool Ngay::operator<=(const Ngay& b) const { return !(b < *this); }
bool Ngay::operator>(const Ngay& b) const { return b < *this; }
bool Ngay::operator>=(const Ngay& b) const { return !(*this < b); }

int Ngay::operator-(const Ngay& b) const { return soNgay() - b.soNgay(); }

ostream& operator<<(ostream& os, const Ngay& n) {
    return os << n.toString();
}
