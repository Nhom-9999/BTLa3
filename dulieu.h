#pragma once

#include <fstream> 
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct phong {std::string ma; int loai; long long gia; };
struct nguoithue {std::string cccd, ten, sdt; };
struct hopdong {std::string maphong; std::vector<std::string> nguoi; int nuoctheokhoi, soxe, internet; };
struct chiso { long long diencu, dienmoi, nuoccu, nuocmoi;};
struct hoadon { long long tong, dathu; int songuoi; };


struct khodulieu {
    std::map<std::string, phong> Phong;
    std::map<std::string, nguoithue> Nguoi;
    std::map<std::string, hopdong> Hopdong;
    std::map<std::pair<std::string, int>, chiso> Chiso;
    std::map<std::pair<std::string, int>, hoadon> Hoadon;
bool luu(const std::string& tep) const {
        std::ofstream f(tep);
        for (auto& [k, p] : Phong) f << "P|" << k << '|' << p.loai << '|' << p.gia << '\n';
        for (auto& [k, n] : Nguoi) f << "N|" << k << '|' << n.ten << '|' << n.sdt << '\n';
        for (auto& [k, h] : Hopdong) {
            f << "H|" << k << '|' << h.nuoctheokhoi << '|' << h.soxe << '|' << h.internet;
            for (auto& c : h.nguoi) f << '|' << c;
            f << '\n';
        }
        for (auto& [k, c] : Chiso)
            f << "C|" << k.first << '|' << k.second << '|' << c.diencu << '|' << c.dienmoi
              << '|' << c.nuoccu << '|' << c.nuocmoi << '\n';
        for (auto& [k, h] : Hoadon)
            f << "D|" << k.first << '|' << k.second << '|' << h.tong << '|' << h.dathu
              << '|' << h.songuoi << '\n';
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
                if (t == "P") Phong[k] = {k, (int)so(2), so(3)};
                else if (t == "N") Nguoi[k] = {k, v.at(2), v.at(3)};
                else if (t == "H") Hopdong[k] = {k, {v.begin() + 5, v.end()}, (int)so(2), (int)so(3), (int)so(4)};
                else if (t == "C") Chiso[{k, (int)so(2)}] = {so(3), so(4), so(5), so(6)};
                else if (t == "D") Hoadon[{k, (int)so(2)}] = {so(3), so(4), (int)so(5)};
            } catch (const std::exception&) { /* bo qua dong hong */ }
        }
    }
};