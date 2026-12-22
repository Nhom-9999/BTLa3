#include "DuLieu.h"
#include <cstdlib>
#include <fstream>
#include <iomanip>

bool KhoDuLieu::themPhong(PhongTro* p, int loai) {
    if (p == NULL) return false;
    if (timPhong(p->getSoPhong()) != NULL) {   // trung ma
        delete p;
        return false;
    }
    dsPhong.push_back(unique_ptr<PhongTro>(p)); 
    dsLoai.push_back(loai);
    return true;
}

PhongTro* KhoDuLieu::timPhong(string ma) const {
    for (size_t i = 0; i < dsPhong.size(); i++)
        if (dsPhong[i]->getSoPhong() == ma) return dsPhong[i].get();
    return NULL;
}

int KhoDuLieu::soPhong() const { return (int)dsPhong.size(); }

PhongTro* KhoDuLieu::layPhong(int i) const { return dsPhong[i].get(); }

//Tim kiem
int KhoDuLieu::timNguoi(string cccd) const {
    for (size_t i = 0; i < dsNguoi.size(); i++)
        if (dsNguoi[i].getCCCD() == cccd) return (int)i;
    return -1;
}

int KhoDuLieu::timHopDong(string maHD) const {
    for (size_t i = 0; i < dsHopDong.size(); i++)
        if (dsHopDong[i].getMaHD() == maHD) return (int)i;
    return -1;
}

int KhoDuLieu::timHopDongHieuLuc(string maPhong) const {
    for (size_t i = 0; i < dsHopDong.size(); i++)
        if (dsHopDong[i].isDangHieuLuc() && dsHopDong[i].getMaPhong() == maPhong) return (int)i;
    return -1;
}

int KhoDuLieu::timHopDongCuaNguoi(string cccd) const {
    for (size_t i = 0; i < dsHopDong.size(); i++) {
        if (!dsHopDong[i].isDangHieuLuc()) continue;
        const vector<NguoiThue>& ds = dsHopDong[i].getDsNguoiO();
        for (size_t j = 0; j < ds.size(); j++)
            if (ds[j].getCCCD() == cccd) return (int)i;
    }
    return -1;
}

int KhoDuLieu::timChiSo(string maPhong, int thang) const {
    for (size_t i = 0; i < dsChiSo.size(); i++)
        if (dsChiSo[i].maPhong == maPhong && dsChiSo[i].thang == thang) return (int)i;
    return -1;
}

int KhoDuLieu::timChiSoMoiNhat(string maPhong) const {
    int vt = -1;
    for (size_t i = 0; i < dsChiSo.size(); i++)
        if (dsChiSo[i].maPhong == maPhong && (vt < 0 || dsChiSo[i].thang > dsChiSo[vt].thang))
            vt = (int)i;
    return vt;
}

// Luu
// Moi doi tuong ghi tren 1 dong, cac truong cach nhau bang dau '|'.
// Chu cai dau dong cho biet loai: P=phong, N=nguoi thue, H=hop dong, C=chi so, D=hoa don.
bool KhoDuLieu::luu(string tep) const {
    ofstream f(tep.c_str());
    f << setprecision(15);   // de gia tien khong bi in dang 2e+06

    for (size_t i = 0; i < dsPhong.size(); i++) {
        PhongTro* p = dsPhong[i].get();
        f << "P|" << p->getSoPhong() << '|' << dsLoai[i] << '|' << p->getDienTich() << '|'
          << p->getGiaThue() << '|' << p->getTrangThai() << '\n';
    }
    for (size_t i = 0; i < dsNguoi.size(); i++)
        f << "N|" << dsNguoi[i].getCCCD() << '|' << dsNguoi[i].getTen() << '|'
          << dsNguoi[i].getSDT() << '\n';

    for (size_t i = 0; i < dsHopDong.size(); i++) {
        const HopDongThue& h = dsHopDong[i];
        f << "H|" << h.getMaHD() << '|' << h.getMaPhong() << '|' << h.getNgayBatDau() << '|'
          << h.getNgayKetThuc() << '|' << h.getGiaThue() << '|' << h.getSoNguoiToiDa() << '|'
          << h.isDangHieuLuc();
        const vector<NguoiThue>& ds = h.getDsNguoiO();
        for (size_t j = 0; j < ds.size(); j++) f << '|' << ds[j].getCCCD();
        f << '\n';
    }
    for (size_t i = 0; i < dsChiSo.size(); i++) {
        const ChiSo& c = dsChiSo[i];
        f << "C|" << c.maPhong << '|' << c.thang << '|' << c.dienCu << '|' << c.dienMoi << '|'
          << c.nuocTheoKhoi << '|' << c.nuocCu << '|' << c.nuocMoi << '|' << c.soXe << '|'
          << c.internet << '\n';
    }
    const vector<HoaDon>& dsHD = hoaDon.getDsHoaDon();
    for (size_t i = 0; i < dsHD.size(); i++) {
        const HoaDon& hd = dsHD[i];
        const vector<KhoanThuHoaDon>& dsKT = hd.getDsKhoanThu();
        const vector<PhanBoTien>& dsPB = hd.getDsPhanBo();
        f << "D|" << hd.getMaPhong() << '|' << hd.getThang() << '|' << hd.getTongTien() << '|'
          << hd.isDaThanhToan() << '|' << dsKT.size();
        for (size_t j = 0; j < dsKT.size(); j++)
            f << '|' << dsKT[j].TenKhoanThu << '|' << dsKT[j].SoTien;
        f << '|' << dsPB.size();
        for (size_t j = 0; j < dsPB.size(); j++)
            f << '|' << dsPB[j].MaNguoi << '|' << dsPB[j].TienPhaiTra;
        f << '\n';
    }
    f.close();
    return !f.fail();
}

// Doc
// Cat 1 dong thanh cac phan theo dau '|'.  VD "P|P1|1" -> {"P", "P1", "1"}
vector<string> tachDong(string dong) {
    vector<string> v;
    string phan = "";
    for (size_t i = 0; i < dong.size(); i++) {
        if (dong[i] == '|') {
            v.push_back(phan);
            phan = "";
        } else {
            phan = phan + dong[i];
        }
    }
    v.push_back(phan);
    return v;
}

void KhoDuLieu::tai(string tep) {
    ifstream f(tep.c_str());
    string dong;
    while (getline(f, dong)) {
        vector<string> v = tachDong(dong);
        string loai = v[0];

        if (loai == "P" && v.size() == 6) {
            int l = atoi(v[2].c_str());
            themPhong(PhongFactory::taoPhong(l, v[1], atof(v[3].c_str()), atof(v[4].c_str()), v[5]), l);
        }
        else if (loai == "N" && v.size() == 4) {
            dsNguoi.push_back(NguoiThue(v[1], v[2], v[3]));
        }
        else if (loai == "H" && v.size() >= 8) {
            Ngay ngayBD, ngayKT;
            if (!Ngay::tuChuoi(v[3], ngayBD) || !Ngay::tuChuoi(v[4], ngayKT)) continue;   // dong hong
            HopDongThue hd(v[1], v[2], ngayBD, ngayKT, atof(v[5].c_str()), atoi(v[6].c_str()));
            for (size_t i = 8; i < v.size(); i++) {
                int vt = timNguoi(v[i]);
                if (vt >= 0) hd.themNguoiOGhep(dsNguoi[vt]);
            }
            if (atoi(v[7].c_str()) == 0) hd.traPhong(ngayKT);   // hop dong da ket thuc
            dsHopDong.push_back(hd);
        }
        else if (loai == "C" && v.size() == 10) {
            ChiSo c;
            c.maPhong = v[1];
            c.thang = atoi(v[2].c_str());
            c.dienCu = atoll(v[3].c_str());
            c.dienMoi = atoll(v[4].c_str());
            c.nuocTheoKhoi = atoi(v[5].c_str());
            c.nuocCu = atoll(v[6].c_str());
            c.nuocMoi = atoll(v[7].c_str());
            c.soXe = atoi(v[8].c_str());
            c.internet = atoi(v[9].c_str());
            dsChiSo.push_back(c);
        }
        else if (loai == "D" && v.size() >= 7) {
            // D|maPhong|thang|tong|daThu|soKhoan|(ten|tien)...|soNguoi|(maNguoi|tien)...
            int nk = atoi(v[5].c_str());
            if (nk < 0 || (size_t)(6 + 2 * nk) >= v.size()) continue;   // dong hong
            int np = atoi(v[6 + 2 * nk].c_str());
            if (np < 0 || v.size() != (size_t)(7 + 2 * nk + 2 * np)) continue;

            HoaDon hd(v[1], v[2]);
            hd.setTongTien(atoll(v[3].c_str()));
            size_t i = 6;
            for (int j = 0; j < nk; j++) {
                KhoanThuHoaDon kt;
                kt.TenKhoanThu = v[i];
                kt.SoTien = atoll(v[i + 1].c_str());
                hd.themKhoanThu(kt);
                i += 2;
            }
            i++;   // bo qua o "soNguoi"
            for (int j = 0; j < np; j++) {
                PhanBoTien pb;
                pb.MaNguoi = v[i];
                pb.TienPhaiTra = atoll(v[i + 1].c_str());
                hd.themPhanBo(pb);
                i += 2;
            }
            if (atoi(v[4].c_str()) != 0) hd.thanhToan();   // hoa don da thanh toan
            hoaDon.themHoaDon(hd);
        }
    }
}
