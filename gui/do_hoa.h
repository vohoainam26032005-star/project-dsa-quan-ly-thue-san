// do_hoa.h - Phan ve giao dien bang graphics.h (WinBGIm). Phien C - Nam.
//
// Chuong trinh co 5 man hinh, phim 1-5 de chuyen:
//   1. Luoi lich san        (tuan 6)  man_hinh_lich.cpp
//   2. Cay BST/AVL          (tuan 7)  man_hinh_cay.cpp
//   3. Bang bam + chuoi     (tuan 7)  man_hinh_bang_bam.cpp
//   4. Queue cho + Stack    (tuan 6)  man_hinh_queue_stack.cpp
//   5. DSLK doi + giai thuat (tuan 8) man_hinh_giai_thuat.cpp
// Moi man hinh chi ve tu TrangThaiVe (include/du_lieu_ve.h).
#ifndef DO_HOA_H
#define DO_HOA_H

#include "../include/du_lieu_ve.h"

// ---- Kich thuoc cua so
const int RONG_CUA_SO = 1180;
const int CAO_CUA_SO  = 700;
const int CAO_TIEU_DE = 64;     // thanh tab o tren
const int CAO_TRANG_THAI = 92;  // thanh trang thai o duoi

// ---- Khung chung (khung.cpp)
void moCuaSo();
void dongCuaSo();
// Ve toan bo man hinh `soManHinh` (1..5) len trang an roi lat trang (khong nhap nhay).
void veManHinh(int soManHinh, const TrangThaiVe& tt, int ngayXem);
// Luu man hinh hien tai ra file .bmp (dung de chup anh cho bao cao).
void chupManHinh(const char* tenFile);
// Doc 1 phim. Phim mui ten tra ve 1000 + ma (vd 1000 + KEY_LEFT).
int docPhim();

// ---- Ham ve tien ich (khung.cpp), dung chung cho cac man hinh
// WinBGIm ve chu co nen (khong trong suot) -> phai truyen mau nen o duoi chu.
// coChu = chieu cao chu tinh bang pixel (font Arial). nen = -1 nghia la mau nen cua so.
void chu(int x, int y, const std::string& s, int mau, int coChu = 15, int nen = -1);
void chuGiua(int x, int y, const std::string& s, int mau, int coChu = 15, int nen = -1);
int rongChu(const std::string& s, int coChu = 15);
void hop(int x1, int y1, int x2, int y2, int mauNen, int mauVien);
void muiTen(int x1, int y1, int x2, int y2, int mau);
int mauTheoSdt(const std::string& sdt);
std::string inTien(double x);      // 1050000 -> "1.050.000"

const int SO_MAN_HINH = 5;

// ---- Bang mau (khung.cpp)
extern int MAU_NEN, MAU_CHU, MAU_CHU_PHU, MAU_VIEN, MAU_NHAN, MAU_OK, MAU_CANH_BAO, MAU_LOI;
// To mau phan tu vua thao tac: vien dam MAU_NOI_BAT, nen MAU_NEN_NOI_BAT
extern int MAU_NOI_BAT, MAU_NEN_NOI_BAT;
void vienNoiBat(int x1, int y1, int x2, int y2);   // vien dam quanh 1 o

// ---- Tung man hinh
void veManHinhCay(const TrangThaiVe& tt, int top, int bottom);                      // 2
void veManHinhBangBam(const TrangThaiVe& tt, int top, int bottom);                  // 3
void veManHinhLich(const TrangThaiVe& tt, int ngayXem, int top, int bottom);        // 1
void veManHinhQueueStack(const TrangThaiVe& tt, int top, int bottom);               // 4
void veManHinhGiaiThuat(const TrangThaiVe& tt, int top, int bottom);                // 5

#endif
