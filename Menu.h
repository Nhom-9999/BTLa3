#ifndef MENU_H
#define MENU_H

#include <string>
#include "DuLieu.h"
using namespace std;

class Menu {
private:
    KhoDuLieu kho;          // du lieu cua chuong trinh
    string tepDuLieu;       // ten file luu du lieu

    void hienThi() const;

    // Moi chuc nang menu la mot ham rieng
    void themPhong();
    void themNguoiThue();
    void lapHopDong();
    void themNguoiOGhep();
    void traPhong();
    void nhapChiSo();
    void lapHoaDon();
    void thanhToan();
    void danhSachPhongNo() const;
    void thongKeThu() const;
    void danhSachPhong() const;
    void danhSachHopDong() const;
    void xemChiTietPhong();

    bool themNguoiO(HopDongThue& hd);   // them 1 nguoi vao hop dong, tra ve false neu loi
    void luu() const;                   // ghi du lieu ra file

public:
    Menu(string tep = "dulieu.txt");
    void chay();                        // lap menu cho den khi chon 0
};

#endif
