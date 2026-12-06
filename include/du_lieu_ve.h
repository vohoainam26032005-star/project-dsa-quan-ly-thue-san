// du_lieu_ve.h - "Anh chup" trang thai de gui/ ve len man hinh.
//
// Y tuong: gui/ KHONG doc truc tiep vao ben trong cac ADT cua Duong.
// Sau moi lenh, bo chay lenh (core/ cua Vu) do du lieu ra struct TrangThaiVe,
// gui/ chi viec ve struct nay. Nho vay 3 phien lam song song duoc.
//
// Dung mang co dinh, khong dung STL container.
// Tuan 7 se them phan cay BST/AVL va bang bam (do veLen() cua Duong do ra).
#ifndef DU_LIEU_VE_H
#define DU_LIEU_VE_H

#include <string>
#include "kieu_nghiep_vu.h"

const int VE_MAX_SAN   = 10;   // so hang toi da tren luoi lich
const int VE_MAX_PHIEU = 200;  // so o lich toi da
const int VE_MAX_CHO   = 12;   // so phan tu hang cho ve duoc
const int VE_MAX_STACK = 12;   // so phan tu stack ve duoc

// Mot phan tu trong stack hoan tac
struct MucHoanTac {
    std::string moTa;   // vd: "DAT S01 05/12 07:00-08:30"
};

struct TrangThaiVe {
    // --- Man hinh 1: luoi lich san
    int soSan;
    San dsSan[VE_MAX_SAN];
    int soPhieu;
    PhieuDat dsPhieu[VE_MAX_PHIEU];   // tat ca phieu dang hieu luc (moi ngay)

    // --- Man hinh 4: hang cho (Queue) va hoan tac (Stack)
    int soCho;                        // tong so phan tu that su trong queue
    PhieuDat hangCho[VE_MAX_CHO];     // [0] = front ... (chi lay VE_MAX_CHO phan tu dau)
    int soHoanTac;                    // tong so phan tu that su trong stack
    MucHoanTac hoanTac[VE_MAX_STACK]; // [0] = top ... (chi lay VE_MAX_STACK phan tu tren cung)

    // --- Thanh trang thai
    int lenhDaChay, tongSoLenh;
    std::string lenhVuaChay;          // dong CSV vua chay
    KetQuaLenh ketQua;
    int ngayGanNhat;                  // ngay cua lenh vua chay (MMDD), 0 neu chua co

    TrangThaiVe() : soSan(0), soPhieu(0), soCho(0), soHoanTac(0),
                    lenhDaChay(0), tongSoLenh(0), ngayGanNhat(0) {}
};

#endif
