// du_lieu_ve.h - "Anh chup" trang thai de gui/ ve len man hinh.
//
// Y tuong: gui/ KHONG doc truc tiep vao ben trong cac ADT cua Duong.
// Sau moi lenh, bo chay lenh (core/ cua Vu) do du lieu ra struct TrangThaiVe,
// gui/ chi viec ve struct nay. Nho vay ba nguoi lam song song duoc.
//
// Dung mang co dinh, khong dung STL container.
// NutVe, KhachVe la dinh dang ma ham veLen() cua BST/AVL va HashTable do ra.
#ifndef DU_LIEU_VE_H
#define DU_LIEU_VE_H

#include <string>
#include "kieu_nghiep_vu.h"

const int VE_MAX_SAN   = 8;    // so san ve duoc tren man hinh 1
const int VE_MAX_KHUNG = 4;    // so khung gia ve duoc
const int VE_MAX_PHIEU = 8000; // so phieu dua sang phan ve (lenh_lon.csv co 6355 phieu)
const int VE_MAX_CHO   = 12;   // so phan tu hang cho ve duoc
const int VE_MAX_STACK = 12;   // so phan tu stack ve duoc

const int VE_MAX_NUT   = 31;   // so nut cay ve duoc
const int VE_MAX_KHACH = 3000; // so khach dua sang phan ve

const int VE_MAX_MUC   = 15;   // so nut heap / so cot thong ke ve duoc
const int VE_MAX_UNG_VIEN = 12; // so phieu ung vien (GOI_Y) ve duoc

// Mot nut cua cay BST/AVL (khoa = ma san). Toa do la "toa do luoi",
// gui/ tu doi ra pixel: x theo thuTu, y theo tang.
struct NutVe {
    std::string khoa;
    int thuTu;      // vi tri khi duyet trung thu tu: 0, 1, 2...
    int tang;       // do sau, goc = 0
    int cha;        // chi so nut cha trong mang (goc = -1)
    int canBang;    // he so can bang = cao(trai) - cao(phai)
    NutVe() : thuTu(0), tang(0), cha(-1), canBang(0) {}
};

// Mot khach trong bang bam (khoa = sdt)
struct KhachVe {
    std::string sdt;
    std::string ten;    // co the rong
    bool hssv;
    int soLuot;
    int bucket;         // chi so bucket
    int viTri;          // vi tri trong chuoi cua bucket: 0 = dau chuoi
    KhachVe() : hssv(false), soLuot(0), bucket(0), viTri(0) {}
};

// Mot phan tu trong stack hoan tac
struct MucHoanTac {
    LoaiLenh loai;      // LENH_DAT hoac LENH_HUY
    PhieuDat phieu;
    bool vaoCho;        // DAT: phieu vao hang cho
    int soTuCho;        // HUY: so phieu duoc xep tu hang cho
    MucHoanTac() : loai(LENH_KHONG_RO), vaoCho(false), soTuCho(0) {}
};

// Mot cap (ten, gia tri): nut cua heap, dong top-k, cot thong ke
struct MucVe {
    std::string ma;     // SDT hoac ma san
    std::string ten;    // ten khach hoac ten san, co the rong
    double giaTri;
    MucVe() : giaTri(0) {}
};

// Mot phieu ung vien cua bai toan goi y lich, da sap xep theo gio ket thuc
struct UngVienVe {
    PhieuDat phieu;
    bool dangCho;       // dang nam trong hang cho (chua duoc xep)
    bool chon;          // co trong loi giai khong
    double tien;
    int p;              // QHD: so ung vien ket thuc truoc hoac dung luc phieu nay bat dau
    double opt;         // QHD: OPT(j)
    UngVienVe() : dangCho(false), chon(false), tien(0), p(0), opt(0) {}
};

struct TrangThaiVe {
    // --- Man hinh 1: san va lich trong ngay
    int soKhung;
    KhungGia khung[VE_MAX_KHUNG];     // bang gia
    int soSan;
    San dsSan[VE_MAX_SAN];
    int soPhieu;
    PhieuDat dsPhieu[VE_MAX_PHIEU];   // phieu dang hieu luc (moi ngay), dung thu tu trong DSLK doi
    int tongSoPhieu;                  // tong so phieu that su (co the > soPhieu)

    // --- Man hinh 4: hang cho (Queue) va hoan tac (Stack)
    int soCho;                        // tong so phan tu that su trong queue
    PhieuDat hangCho[VE_MAX_CHO];     // [0] = front ... (chi lay VE_MAX_CHO phan tu dau)
    int soHoanTac;                    // tong so phan tu that su trong stack
    MucHoanTac hoanTac[VE_MAX_STACK]; // [0] = top ... (chi lay VE_MAX_STACK phan tu tren cung)

    // --- Man hinh 2: cay san. nut[] la cay AVL chuong trinh dang dung,
    //     nutBST[] la cay BST chen cung thu tu, chi de so sanh (phim B).
    int soNut;
    NutVe nut[VE_MAX_NUT];
    int soNutBST;
    NutVe nutBST[VE_MAX_NUT];
    bool xemBST;                      // main.cpp dat khi bam phim B

    // --- Man hinh 3: bang bam khach. soBucket = 0 neu core/ chua do du lieu.
    int soBucket;
    int soKhach;                      // tong so khach that su (de tinh load factor)
    int soKhachVe;                    // so phan tu trong khach[]
    KhachVe khach[VE_MAX_KHACH];

    // --- Man hinh 5: DSLK doi (ve tu dsPhieu) va ket qua giai thuat gan nhat
    LoaiLenh loaiGiaiThuat;           // TOPK, THONG_KE, GOI_Y_LUOT, GOI_Y_TIEN; KHONG_RO neu chua chay
    int soHeap;
    MucVe heap[VE_MAX_MUC];           // TOPK: mang cua min-heap, con cua i la 2i+1 va 2i+2
    int soMuc;
    MucVe muc[VE_MAX_MUC];            // TOPK, THONG_KE: ket qua da sap xep giam dan
    int soUngVien;
    UngVienVe ungVien[VE_MAX_UNG_VIEN];
    int soLuotChon;                   // GOI_Y: so phieu duoc chon
    double tienChon;                  // GOI_Y: tong tien cac phieu duoc chon

    // --- To mau phan tu vua thao tac (idPhieu vua them nam trong ketQua)
    LoaiLenh loaiVuaChay;
    std::string sanVuaDung;           // ma san trong lenh vua chay, "" neu khong co
    std::string sdtVuaDung;           // sdt trong lenh vua chay, "" neu khong co
    bool coPhieuVuaBo;                // HUY / UNDO DAT: phieu vua bi bo khoi luoi
    PhieuDat phieuVuaBo;
    int soSanTrong;                   // ket qua TIM_TRONG
    std::string sanTrong[VE_MAX_SAN];

    // --- Thanh trang thai
    int lenhDaChay, tongSoLenh;
    std::string lenhVuaChay;          // dong CSV vua chay
    KetQuaLenh ketQua;
    int ngayGanNhat;                  // ngay cua lenh vua chay (MMDD), <= 0 neu khong co
    int gioGanNhat;                   // gio bat dau trong lenh vua chay (phut), -1 neu chua co

    TrangThaiVe() : soKhung(0), soSan(0), soPhieu(0), tongSoPhieu(0), soCho(0), soHoanTac(0),
                    soNut(0), soNutBST(0), xemBST(false), soBucket(0), soKhach(0), soKhachVe(0),
                    loaiGiaiThuat(LENH_KHONG_RO), soHeap(0), soMuc(0), soUngVien(0),
                    soLuotChon(0), tienChon(0),
                    loaiVuaChay(LENH_KHONG_RO), coPhieuVuaBo(false), soSanTrong(0),
                    lenhDaChay(0), tongSoLenh(0), ngayGanNhat(0), gioGanNhat(-1) {}
};

#endif
