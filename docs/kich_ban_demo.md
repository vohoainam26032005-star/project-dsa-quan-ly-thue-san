# Kịch bản demo (khoảng 6 phút)

Trước khi demo: chạy `build.bat`, mở `app.exe`, bấm `R` để về đầu. File lệnh là `data/lenh.csv` (28 lệnh). Bấm `Space` để chạy từng lệnh, phím `1` – `5` để đổi màn hình.

| Lệnh | Bấm | Chuyện gì xảy ra | Nên nói |
|---|---|---|---|
| Chưa chạy | `1` | 8 sân đang trống, hai bảng giá ở góc phải | 5h–16h 80.000đ, 16h–23h 120.000đ; HSSV 60.000đ và 100.000đ |
| 1–4 | `Space` ×4 | Bốn phiếu #1–#4 hiện trên sân và trên lịch ngày 05/12 | Lịch mỗi sân là mảng động sắp xếp theo giờ |
| 5 | `Space`, rồi `3` | Trùng phiếu #2, phiếu #5 vào hàng chờ. Khách thứ 6 làm bảng băm rehash 7 → 17 | 6/7 = 0,86 vượt 0,75; 17 là số nguyên tố ≥ 14 |
| 6–7 | `4`, `Space` ×2 | Phiếu #7 vào hàng chờ, sau #5 | Queue: vào cuối, ra đầu |
| 8 | `Space` | Hủy #2, phiếu #5 được xếp vào | Xét hàng chờ từ đầu, đúng một vòng |
| 9–10 | `Space` ×2 | Đặt #8 rồi UNDO | Stack push rồi pop |
| 11–12 | `Space` ×2 | Đặt #9; hủy #4, phiếu #7 được xếp vào | |
| 13 | `3`, `Space` | Tìm 0901234567 ở bucket 16 | O(1) trung bình, không duyệt cả bảng |
| 14 | `2`, `Space`, rồi `B` ×2 | 6 sân trống được tô màu; `B` đổi sang BST rồi đổi lại | AVL cao 3, BST cao 7 trên cùng dữ liệu |
| 15–17 | `1`, `Space` ×3 | Lịch chuyển sang ngày 06/12. Phiếu #12 từ 15:00 đến 17:00 giá 200.000đ | Phiếu vắt qua 16:00: một giờ 80.000đ cộng một giờ 120.000đ |
| 18–22 | `4`, `Space` ×5 | Năm phiếu ngày 07/12, ba phiếu trong đó vào hàng chờ | Có thể bấm nhanh |
| 23 | `5`, `Space` | Tham lam chọn 4/5 phiếu, 370.000đ | Luôn chọn phiếu kết thúc sớm nhất |
| 24 | `Space` | Quy hoạch động chọn 2/5 phiếu, 440.000đ | OPT(j) = max(OPT(j–1), tiền + OPT(p(j))) |
| 25 | `1`, `Space` | Hủy #13, ba phiếu #14 #15 #16 vào sân cùng lúc | |
| 26 | `Space`, rồi `4` | UNDO: #13 trở lại, ba phiếu về hàng chờ đúng thứ tự cũ | Bản ghi trong Stack giữ cả các phiếu đã xếp |
| 27 | `5`, `Space` | Top 3 khách: An 3 lượt, Chi 2, Đạt 1 | Min-heap 3 phần tử, gốc là người ít lượt nhất |
| 28 | `Space` | Tổng 1.590.000đ, cao nhất S01 740.000đ; ghi `bao_cao.csv` | Quick sort giảm dần. Mở `bao_cao.csv` bằng Excel |

Ở màn hình 1, bấm `↑` `↓` để kéo giờ xem: sân nào đang có người thì đổi màu và hiện tên khách.

**Nếu thầy muốn thử lệnh khác:** sửa sheet `lenh` trong `data/kich_ban.xlsx`, lưu đè `data/lenh.csv` dạng CSV UTF-8, đóng Excel rồi mở lại `app.exe`.

## Câu hỏi có thể gặp

- **Phiếu nằm giữa hai khung giá thì tính sao?** Với từng khung giờ, lấy phần chung của phiếu và khung đó nhân với giá, rồi cộng lại (`BangGia::tinhTien` trong `core/bang_gia.h`).
- **Làm sao biết khách là học sinh, sinh viên?** Tra bảng băm theo số điện thoại, trường `hssv` đọc từ `khach.csv`. Khách mới đặt lần đầu được thêm vào bảng với giá thường.
- **Đổi giá hoặc giờ mở cửa có phải sửa code không?** Không, chỉ sửa `data/bang_gia.csv`.
- **Vì sao chỉ so với hai phiếu kề?** Lịch đã sắp xếp và các phiếu không chồng nhau. Phiếu xa hơn về trước đã kết thúc trước khi phiếu i–1 bắt đầu; phiếu xa hơn về sau bắt đầu sau khi phiếu i kết thúc.
- **Vì sao danh sách sân dùng cây mà không dùng bảng băm?** Cần liệt kê sân theo thứ tự mã khi tìm sân trống và lập báo cáo.
- **Vì sao top-k dùng min-heap?** Cần biết ngay người kém nhất trong nhóm k để thay, người đó nằm ở gốc.
- **Khi nào quick sort xấu nhất?** Chốt là phần tử cuối nên mảng đã có thứ tự cho O(n²).
- **Vì sao tham lam không cho nhiều tiền nhất?** Tham lam chỉ nhìn giờ kết thúc, bỏ qua số tiền. Phiếu #13 dài 4 giờ, 320.000đ, đáng giá hơn ba phiếu ngắn #14 #15 #16 cộng lại (250.000đ).
- **Độ phức tạp của lệnh DAT?** Kiểm tra O(log k), nhưng chèn vào mảng phải dời phần tử nên tổng là O(k).
