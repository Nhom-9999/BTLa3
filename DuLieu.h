#ifndef DULIEU_H
#define DULIEU_H

#include <memory>
#include <string>
#include <vector>
#include "HoaDonThang.h"
#include "HopDongThue.h"
#include "NguoiThue.h"
#include "PhongFactory.h"
#include "PhongTro.h"
using namespace std;

// So lieu nhap moi thang cua mot phong (dien, nuoc, dich vu)
struct ChiSo {
    string maPhong;
    int thang;                    // dang yyyymm, vd 202612 la thang 12/2026
    long long dienCu, dienMoi;
    int nuocTheoKhoi;             // 0: tinh nuoc theo dau nguoi, 1: tinh theo khoi
    long long nuocCu, nuocMoi;    // chi dung khi nuocTheoKhoi = 1
    int soXe;
    int internet;                 // 0: khong dung, 1: co dung
};

// KHO DU LIEU: noi chua du lieu chung cua ca chuong trinh.
class KhoDuLieu {
private:
    vector<unique_ptr<PhongTro>> dsPhong;   
    vector<int> dsLoai;           // dsLoai[i] = loai (1,2,3) cua phong dsPhong[i]

public:
    vector<NguoiThue> dsNguoi;
    vector<HopDongThue> dsHopDong;
    vector<ChiSo> dsChiSo;
    HoaDonThang hoaDon;

    bool themPhong(PhongTro* p, int loai);  
    PhongTro* timPhong(string ma) const;    
    int soPhong() const;
    PhongTro* layPhong(int i) const;

    int timNguoi(string cccd) const;
    int timHopDong(string maHD) const;
    int timHopDongHieuLuc(string maPhong) const;   // hop dong dang thue cua phong
    int timHopDongCuaNguoi(string cccd) const;     // hop dong dang thue cua nguoi
    int timChiSo(string maPhong, int thang) const;
    int timChiSoMoiNhat(string maPhong) const;     // thang moi nhat da nhap cua phong

    bool luu(string tep) const;
    void tai(string tep);
};

#endif
