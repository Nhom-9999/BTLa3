BTLa3 - Quan ly tien thue nha tro
# Quản lý tiền thuê nhà trọ

Bài tập lớn A3 – học phần **Lập trình hướng đối tượng (INF211)**, Trường ĐHSP Hà Nội 2 – Viện Công nghệ thông tin.
**Chủ đề 20:** Quản lý tiền thuê nhà trọ. **Nhóm:** 09.

Chương trình chạy trên màn hình console (C++). Chủ nhà trọ quản lý phòng, người thuê, hợp đồng, chỉ số điện nước, lập hóa đơn hàng tháng, thu tiền và thống kê. Phòng ở ghép được chia tiền theo số người, phần dư do làm tròn được phân bổ để tổng các phần luôn bằng tổng hóa đơn.

## 1. Yêu cầu môi trường

- Trình biên dịch **g++ hỗ trợ C++17** (MSYS2/MinGW trên Windows, hoặc g++ trên Linux/macOS).
- Hoặc **Dev-C++**: bật `-std=c++17` ở *Tools → Compiler Options → Settings → Code Generation → Language standard*.

## 2. Biên dịch và chạy

Mở terminal trong thư mục mã nguồn và gõ một lệnh duy nhất:

```
g++ -std=c++17 main.cpp Menu.cpp DuLieu.cpp Ngay.cpp PhongTro.cpp PhongFactory.cpp KhoanThu.cpp QuanLyKhoanThu.cpp NguoiThue.cpp HopDongThue.cpp HoaDonThang.cpp -o nhatro
```

Chạy chương trình:

```
./nhatro        (Linux/macOS)
.\nhatro        (Windows PowerShell)
```

Nếu dùng Dev-C++: tạo project, thêm **tất cả file `.cpp`** vào project rồi biên dịch.

> Chạy chương trình **từ thư mục chứa file mã nguồn**, vì dữ liệu được lưu vào `dulieu.txt` trong thư mục hiện tại.

## 3. Các chức năng trong menu

| Mục | Chức năng |
|---|---|
| 1 | Thêm phòng (thường, gác lửng, khép kín) |
| 2 | Thêm người thuê |
| 3 | Lập hợp đồng (người đại diện, người ở ghép) |
| 4 | Thêm người ở ghép vào hợp đồng đang có |
| 5 | Trả phòng (kết thúc hợp đồng) |
| 6 | Nhập chỉ số điện nước và dịch vụ của tháng |
| 7 | Lập hóa đơn tháng (tự tính và chia tiền theo người) |
| 8 | Thanh toán hóa đơn |
| 9 | Danh sách phòng nợ |
| 10 | Thống kê thu theo tháng |
| 11 | Danh sách phòng |
| 12 | Danh sách hợp đồng |
| 13 | Xem chi tiết phòng |
| 0 | Thoát |

## 4. Hướng dẫn sử dụng nhanh

Thứ tự thao tác gợi ý cho lần chạy đầu tiên:

1. **Mục 1:** thêm phòng, ví dụ `P101`, loại 1, diện tích 20, giá 2000000.
2. **Mục 2:** thêm người thuê (CCCD 9–12 chữ số, số điện thoại 10–11 chữ số).
3. **Mục 3:** lập hợp đồng cho phòng đó, nhập người đại diện và người ở ghép nếu có.
4. **Mục 6:** nhập chỉ số điện của tháng. Tháng đầu nhập cả chỉ số cũ; các tháng sau chương trình tự lấy chỉ số cũ từ tháng trước.
5. **Mục 7:** lập hóa đơn của tháng đó, chương trình in từng khoản và số tiền mỗi người phải trả.
6. **Mục 8:** thanh toán hóa đơn. **Mục 9, 10:** xem phòng nợ và doanh thu theo tháng.

**Dùng dữ liệu mẫu:** chép `dulieu_mau.txt` thành `dulieu.txt` (cùng thư mục với file chạy) rồi mở chương trình. Dữ liệu mẫu gồm 3 phòng, 4 người thuê, 2 hợp đồng và 3 hóa đơn, trong đó có một hóa đơn **3 người chia không hết** (999.834 + 999.833 + 999.833). Muốn bắt đầu lại từ đầu, xóa `dulieu.txt`.

**Quy tắc nhập liệu:**

- Ngày nhập dạng `dd/mm/yyyy` (năm 2000–2100, kiểm tra cả năm nhuận).
- Không dùng ký tự `|` trong chuỗi nhập (dấu này dùng để ngăn cách trong tệp dữ liệu).
- Nhập sai (chữ vào chỗ số, để trống, ngoài phạm vi) chương trình báo lỗi và hỏi lại, không bị treo. Lỗi nghiệp vụ (trùng mã, phòng chưa có hợp đồng…) báo `LOI: ...` rồi quay lại menu.

## 5. Quy tắc tính tiền

Đơn giá là hằng số do nhóm giả định, khai báo ở đầu `Menu.cpp`.

| Khoản | Cách tính | Đơn giá |
|---|---|---|
| Tiền phòng | Giá thuê của phòng | Theo từng phòng |
| Tiền điện | (chỉ số mới − chỉ số cũ) × đơn giá | 3.500 đ/số |
| Tiền nước theo khối | số khối × đơn giá | 10.000 đ/khối |
| Tiền nước theo đầu người | số người × đơn giá | 50.000 đ/người |
| Dịch vụ | rác + internet (nếu dùng) + giữ xe × số xe | 10.000 + 20.000 + 20.000/xe |

Chia tiền ở ghép: tổng ÷ n người; phần dư r = tổng mod n, **r người đầu** mỗi người trả thêm 1 đồng.

## 6. Cấu trúc mã nguồn

| Tệp | Nội dung |
|---|---|
| `main.cpp` | Điểm vào, tạo `Menu` và chạy |
| `Menu.h/.cpp` | Menu lặp, nhập liệu an toàn, mỗi chức năng một hàm |
| `DuLieu.h/.cpp` | `KhoDuLieu`: chứa dữ liệu dùng chung, lưu và nạp tệp `dulieu.txt` |
| `PhongTro.h/.cpp` | `PhongTro` (trừu tượng) và `PhongThuong`, `PhongGacLung`, `PhongKhepKin` |
| `PhongFactory.h/.cpp` | Mẫu Factory tạo phòng theo loại |
| `KhoanThu.h/.cpp` | `KhoanThu` (trừu tượng) và `TienPhong`, `TienDien`, `TienNuoc`, `TienNuocTheoDauNguoi`, `TienDichVu` |
| `QuanLyKhoanThu.h/.cpp` | Quản lý các khoản thu của một hóa đơn |
| `NguoiThue.h/.cpp` | Người thuê |
| `HopDongThue.h/.cpp` | Hợp đồng thuê, người ở ghép, trả phòng |
| `HoaDonThang.h/.cpp` | `HoaDon` và `HoaDonThang` (khung Template Method `lap()`, chia tiền, thanh toán, thống kê) |
| `Ngay.h/.cpp` | Lớp ngày với toán tử `<`, `==`, `-` (số ngày giữa hai ngày), `<<` |
| `dulieu_mau.txt` | Dữ liệu mẫu |

## 7. Các kỹ thuật hướng đối tượng đã dùng

- **Đóng gói:** thuộc tính `private`/`protected`, truy cập qua hàm get/set (ví dụ `HoaDon::thanhToan()` không cho thanh toán hai lần).
- **Kế thừa và đa hình:** `PhongTro` và `KhoanThu` là lớp trừu tượng có hàm ảo thuần túy; `Menu::lapHoaDon()` gọi `tinhTien()` qua con trỏ lớp cha, không dùng `if/switch` dò kiểu.
- **Mẫu thiết kế:** Factory (`PhongFactory`), Template Method (`HoaDonThang::lap()`).
- **Nạp chồng toán tử:** lớp `Ngay`.
- **Quản lý bộ nhớ:** `KhoDuLieu` giữ phòng bằng `vector<unique_ptr<PhongTro>>`.

