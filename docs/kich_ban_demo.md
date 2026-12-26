# Kịch bản demo (khoảng 6 phút)

Trước khi demo: chạy `build.bat`, mở `app.exe`, bấm `R` để về đầu. File lệnh là `data/lenh.csv` (28 lệnh). Bấm `Space` để chạy từng lệnh.

| Lệnh | Bấm | Chuyện gì xảy ra | Nên nói |
|---|---|---|---|
| 1–4 | `1`, `Space` ×4 | Bốn phiếu #1–#4 hiện trên lịch ngày 05/12 | Lịch mỗi sân là mảng động sắp xếp theo giờ |
| 5 | `Space`, rồi `3` | Trùng phiếu #2, phiếu #5 vào hàng chờ. Khách thứ 6 làm bảng băm rehash 7 → 17 | 6/7 = 0,86 vượt 0,75; 17 là số nguyên tố ≥ 14 |
| 6–7 | `4`, `Space` ×2 | Phiếu #7 vào hàng chờ, sau #5 | Queue: vào cuối, ra đầu |
| 8 | `Space` | Hủy #2, phiếu #5 được xếp vào | Xét hàng chờ từ đầu, đúng một vòng |
| 9–10 | `Space` ×2 | Đặt #8 rồi UNDO | Stack push rồi pop |
| 11–12 | `Space` ×2 | Hủy #4, phiếu #7 được xếp vào | |
| 13 | `3`, `Space` | Tìm 0901234567 ở bucket 16 | O(1) trung bình, không duyệt cả bảng |
| 14 | `2`, `Space`, rồi `B` ×2 | 6 sân trống được tô màu; `B` đổi sang BST | AVL cao 3, BST cao 7 trên cùng dữ liệu |
| 15–22 | `4`, `Space` ×8 | Thêm phiếu ngày 06/12 và 07/12, bốn phiếu vào hàng chờ | Có thể bấm nhanh |
| 23 | `5`, `Space` | Tham lam chọn 4/5 phiếu, 1.100.000 đ | Luôn chọn phiếu kết thúc sớm nhất |
| 24 | `Space` | Quy hoạch động chọn 2/5 phiếu, 1.200.000 đ | OPT(j) = max(OPT(j–1), tiền + OPT(p(j))) |
| 25 | `1`, `Space` | Hủy #13, ba phiếu #14 #15 #16 vào sân cùng lúc | |
| 26 | `Space`, rồi `4` | UNDO: #13 trở lại, ba phiếu về hàng chờ đúng thứ tự cũ | Bản ghi trong Stack giữ cả các phiếu đã xếp |
| 27 | `5`, `Space` | Top 3 khách | Min-heap 3 phần tử, gốc là người ít lượt nhất |
| 28 | `Space` | Tổng 4.085.000 đ, cao nhất S01; ghi `bao_cao.csv` | Quick sort giảm dần. Mở `bao_cao.csv` bằng Excel |

**Nếu thầy muốn thử lệnh khác:** đóng Excel, sửa `data/lenh.csv` (hoặc sheet `lenh` trong `data/kich_ban.xlsx` rồi lưu CSV UTF-8), chạy lại `app.exe`.

## Câu hỏi có thể gặp

- **Vì sao chỉ so với hai phiếu kề?** Lịch đã sắp xếp và các phiếu không chồng nhau. Phiếu xa hơn về trước đã kết thúc trước khi phiếu i–1 bắt đầu; phiếu xa hơn về sau bắt đầu sau khi phiếu i kết thúc.
- **Vì sao danh sách sân dùng cây mà không dùng bảng băm?** Cần liệt kê sân theo thứ tự mã khi tìm sân trống và lập báo cáo.
- **Vì sao top-k dùng min-heap?** Cần biết ngay người kém nhất trong nhóm k để thay, người đó nằm ở gốc.
- **Khi nào quick sort xấu nhất?** Chốt là phần tử cuối nên mảng đã có thứ tự cho O(n²).
- **Vì sao tham lam không cho nhiều tiền nhất?** Tham lam chỉ nhìn giờ kết thúc, bỏ qua số tiền. Phiếu #13 dài 4 giờ, 800.000 đ, đáng giá hơn ba phiếu ngắn cộng lại (700.000 đ).
- **Độ phức tạp của lệnh DAT?** Kiểm tra O(log k), nhưng chèn vào mảng phải dời phần tử nên tổng là O(k).
