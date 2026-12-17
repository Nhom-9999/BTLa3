#include "menu.h"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
using namespace std;

namespace{
//Dongia(VND)
const long long dien =1, nuoc =2, rac =3, internet =4;

string docdong(const string& ) {

}

string nhapchuoi(const string& ) {

}

long long nhapso(const string& , long long, long long ){

}

int nhapthang(){

}

void baoloi(){

}
}
void menu::hienthi() const {
    cout << "\n===== QUAN LY NHA TRO =====\n"
            "1. Them phong\n2. Them nguoi thue\n3. Lap hop dong\n"
            "4. Nhap chi so dien nuoc\n5. Lap hoa don thang\n6. Thu tien\n"
            "7. Danh sach phong no\n8. Thong ke thu theo thang\n0. Thoat\n";
}

void menu::chay(){
    while (true) {
        hienthi();
        int chon = (int)nhapso("Chon: ", 0, 8);
        if (chon == 0) return;
        try {
            switch (chon){
                case 1: themphong(); break;
                case 2: themnguoithue(); break;
                case 3: laphopdong(); break;
                case 4: nhapchiso(); break;
                case 5: taohoadon(); break;
                case 6: thutien(); break;
                case 7: danhsachphongno(); break;
                case 8: thongkethu(); break;
            }
        }catch (const exception& e) {
            cout << "LOI: " << e.what() << '\n';
        }
    }
    
}
