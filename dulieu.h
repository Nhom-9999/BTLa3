#pragma once
// Kho du lieu dung chung.
#include <fstream>
#include <functional>
#include <iomanip>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#include "PhongTro.h"   // PhongTro, PhongThuong, PhongGacLung, PhongKhepKin, PhongFactory

struct NguoiThue { std::string cccd, ten, sdt; };
struct HopDong   { std::string maPhong; std::vector<std::string> nguoi; int nuocTheoKhoi, soXe, internet; };
struct ChiSo     { long long dienCu, dienMoi, nuocCu, nuocMoi; };
struct HoaDon    { long long tong, daThu; int soNguoi; };
using KhoaThang = std::pair<std::string, int>;  

inline int loaiPhong(const PhongTro& p) {
    if (dynamic_cast<const PhongThuong*>(&p)) return 1;
    if (dynamic_cast<const PhongGacLung*>(&p)) return 2;
    return 3;
}

class KhoDuLieu {
    std::map<std::string, std::unique_ptr<PhongTro>> phong;   // private: chi di qua ham ben duoi

public:
    std::map<std::string, NguoiThue> nguoi;
    std::map<std::string, HopDong> hopDong;       // khoa: ma phong
    std::map<KhoaThang, ChiSo> chiSo;
    std::map<KhoaThang, HoaDon> hoaDon;

    bool themPhong(std::unique_ptr<PhongTro> p) {
        if (!p || phong.count(p->getSoPhong())) return false;
        std::string ma = p->getSoPhong();
        phong[ma] = std::move(p);
        return true;
    }
    PhongTro* timPhong(const std::string& ma) const {
        auto it = phong.find(ma);
        return it == phong.end() ? nullptr : it->second.get();
    }
    void duyetPhong(const std::function<void(const PhongTro&)>& f) const {
        for (auto& [k, p] : phong) f(*p);   // goi f -> hienThiThongTin() la ham ao (da hinh)
    }

    bool luu(const std::string& tep) const {
        std::ofstream f(tep);
        f << std::setprecision(15);
        for (auto& [k, p] : phong)
            f << "P|" << k << '|' << loaiPhong(*p) << '|' << p->getDienTich() << '|'
              << p->getGiaThue() << '|' << p->getTrangThai() << '\n';
        for (auto& [k, n] : nguoi) f << "N|" << k << '|' << n.ten << '|' << n.sdt << '\n';
        for (auto& [k, h] : hopDong) {
            f << "H|" << k << '|' << h.nuocTheoKhoi << '|' << h.soXe << '|' << h.internet;
            for (auto& c : h.nguoi) f << '|' << c;
            f << '\n';
        }
        for (auto& [k, c] : chiSo)
            f << "C|" << k.first << '|' << k.second << '|' << c.dienCu << '|' << c.dienMoi
              << '|' << c.nuocCu << '|' << c.nuocMoi << '\n';
        for (auto& [k, h] : hoaDon)
            f << "D|" << k.first << '|' << k.second << '|' << h.tong << '|' << h.daThu
              << '|' << h.soNguoi << '\n';
        f.close();
        return !f.fail();
    }

    void tai(const std::string& tep) {
        std::ifstream f(tep);
        std::string dong, o;
        while (std::getline(f, dong)) {
            std::vector<std::string> v;
            std::istringstream ss(dong);
            while (std::getline(ss, o, '|')) v.push_back(o);
            try {
                const std::string t = v.at(0), k = v.at(1);
                auto so = [&](int i) { return std::stoll(v.at(i)); };
                if (t == "P") themPhong(std::unique_ptr<PhongTro>(PhongFactory::taoPhong(
                                  (int)so(2), k, std::stod(v.at(3)), std::stod(v.at(4)), v.at(5))));
                else if (t == "N") nguoi[k] = {k, v.at(2), v.at(3)};
                else if (t == "H") hopDong[k] = {k, {v.begin() + 5, v.end()}, (int)so(2), (int)so(3), (int)so(4)};
                else if (t == "C") chiSo[{k, (int)so(2)}] = {so(3), so(4), so(5), so(6)};
                else if (t == "D") hoaDon[{k, (int)so(2)}] = {so(3), so(4), (int)so(5)};
            } catch (const std::exception&) { /* bo qua dong hong */ }
        }
    }
};