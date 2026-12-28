// do_hoa.h - Phan ve giao dien bang graphics.h (WinBGIm). Nam.
//
// Chuong trinh co 5 man hinh, phim 1-5 (hoac bam chuot vao tab) de chuyen:
//   1. San cau long va lich trong ngay   man_hinh_san.cpp
//   2. Cay AVL / BST                     man_hinh_cay.cpp
//   3. Bang bam khach hang               man_hinh_bang_bam.cpp
//   4. Queue cho + Stack hoan tac        man_hinh_queue_stack.cpp
//   5. DSLK doi + giai thuat             man_hinh_giai_thuat.cpp
// Moi man hinh chi ve tu TrangThaiVe (include/du_lieu_ve.h).
#ifndef DO_HOA_H
#define DO_HOA_H

#include "../include/du_lieu_ve.h"

// ---- Toa do thiet ke. Cac man hinh deu ve theo khung 1440 x 840,
//      cac ham ve o duoi tu nhan voi ti le de vua man hinh that.
const int RONG = 1440, CAO = 840;
const int LE = 48;                 // le trai, phai
const int DAU_VUNG = 70;           // vung ve cua tung man hinh: tu DAU_VUNG den CUOI_VUNG
const int CUOI_VUNG = 750;
const int SO_MAN_HINH = 5;

// ---- Khung chung (khung.cpp)
void moCuaSo(double tiLeEp = 0);   // 0: tu chon ti le theo man hinh
void dongCuaSo();
void veManHinh(int soManHinh, const TrangThaiVe& tt, int ngayXem, int gioXem);
void chupManHinh(const char* tenFile);
int docPhim();                     // phim mui ten tra ve 1000 + ma (vd 1000 + KEY_LEFT)

// ---- Ham ve co ban (ve_co_ban.cpp)
void datTiLe(double t);
int T(int v);                      // doi toa do thiet ke ra pixel
void chu(int x, int y, const std::string& s, int mau, int co, bool dam = false);        // co = chieu cao chu
void chuGiua(int x, int y, const std::string& s, int mau, int co, bool dam = false);
void chuPhai(int x, int y, const std::string& s, int mau, int co, bool dam = false);
int rongChu(const std::string& s, int co, bool dam = false);
void hop(int x1, int y1, int x2, int y2, int mau);
void hopBo(int x1, int y1, int x2, int y2, int r, int mau, int mauVien = -1, int day = 1);   // hop bo goc
void tron(int x, int y, int r, int mau, int mauVien = -1, int day = 2);
void doan(int x1, int y1, int x2, int y2, int mau, int day = 1);
void khungDut(int x1, int y1, int x2, int y2, int mau);
void muiTen(int x1, int y1, int x2, int y2, int mau, int day = 2);

// ---- Hinh ve theo chu de (hinh_ve.cpp)
void veSan(int x1, int y1, int x2, int y2, int mauSan);          // mat san cau long nhin tu tren xuong
void veNguoi(int x, int yChan, int cao, int mauAo);
void veCau(int x, int y, int co, int mau);                       // qua cau long
void veMatTroi(int x, int y, int r);
void veMatTrang(int x, int y, int r, int mauNen);
void veKhach(int x, int y, int r, const std::string& sdt, const std::string& ten);   // hinh tron co chu cai dau
int veNhanHSSV(int x, int y, bool giua = false);                 // nhan "HSSV", tra ve chieu rong

// ---- Tien ich
int mauKhach(const std::string& sdt);                            // moi khach mot mau
const KhachVe* timKhach(const TrangThaiVe& tt, const std::string& sdt);
std::string tenNgan(const TrangThaiVe& tt, const std::string& sdt);   // "An", chua co ten thi "..1222"
std::string tenNgan(const std::string& ten, const std::string& sdt);
std::string inTien(double x);      // 1050000 -> "1.050.000đ"
std::string so(int x);
std::string inKhoang(const PhieuDat& p);   // "07:00 - 08:30"

// ---- Bang mau (ve_co_ban.cpp)
extern int NEN, TRANG, CHU, CHU_PHU, VIEN, CHINH, CHINH_NHAT, SAN_TRONG, SAN_BAN, NHAN, NHAN_NHAT, LOI, CHO, CHO_NHAT;
void khoiTaoMau();

// ---- Tung man hinh
void veManHinhSan(const TrangThaiVe& tt, int ngayXem, int gioXem);   // 1
void veManHinhCay(const TrangThaiVe& tt);                            // 2
void veManHinhBangBam(const TrangThaiVe& tt);                        // 3
void veManHinhQueueStack(const TrangThaiVe& tt);                     // 4
void veManHinhGiaiThuat(const TrangThaiVe& tt);                      // 5

#endif
