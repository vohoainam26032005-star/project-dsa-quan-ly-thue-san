// kieu_nghiep_vu.h - Cac kieu nghiep vu dung chung cho ca nhom (ds/, core/, gui/)
//
// BAN DE XUAT cho Hop Buoc 0. Neu Duong da co ban chot thi thay file nay bang
// ban cua Duong. Sau khi chot: KHONG tu sua, can doi thi bao ca nhom (Nam quyet dinh).
//
// Quy uoc:
//   - Ngay luu dang so nguyen MMDD (05/12 -> 1205) de so sanh truc tiep.
//   - Gio luu bang so phut tu 00:00 (07:30 -> 450).
//   - Khung gio la khoang nua mo [batDau, ketThuc).
//   - Khoa sap xep lich cua mot san la cap (ngay, batDau).
#ifndef KIEU_NGHIEP_VU_H
#define KIEU_NGHIEP_VU_H

#include <string>
#include <cstdio>
#include <cstdlib>

// ---------------------------------------------------------------- San
struct San {
    std::string ma;      // S01
    std::string ten;     // San 5 nguoi so 1
    int giaGio;          // VND / gio
    San() : giaGio(0) {}
};

// ---------------------------------------------------------------- Khach
struct Khach {
    std::string sdt;     // khoa cua bang bam
    std::string ten;
    int soLuot;          // so lan dat, dung cho TOPK
    Khach() : soLuot(0) {}
};

// ---------------------------------------------------------------- Phieu dat
struct PhieuDat {
    int id;
    std::string maSan;
    int ngay;            // MMDD
    int batDau, ketThuc; // phut, [batDau, ketThuc)
    std::string sdt;
    PhieuDat() : id(0), ngay(0), batDau(0), ketThuc(0) {}
};

// Hai phieu cung san, cung ngay co trung gio khong (khoang nua mo).
inline bool trungGio(const PhieuDat& a, const PhieuDat& b) {
    return a.maSan == b.maSan && a.ngay == b.ngay &&
           a.batDau < b.ketThuc && b.batDau < a.ketThuc;
}

// So sanh theo khoa (ngay, batDau) - dung cho mang dong / DSLK co sap xep.
inline bool truocKhoa(const PhieuDat& a, const PhieuDat& b) {
    if (a.ngay != b.ngay) return a.ngay < b.ngay;
    return a.batDau < b.batDau;
}

// ---------------------------------------------------------------- Lenh (1 dong CSV)
// Dinh dang lenh.csv:  Lenh,San,Ngay,BatDau,KetThuc,SDT,K
enum LoaiLenh {
    LENH_DAT,        // DAT,S01,05/12,07:00,08:30,0901234567
    LENH_HUY,        // HUY,S01,05/12,07:00,,
    LENH_UNDO,       // UNDO,,,,,
    LENH_TIM,        // TIM,,,,,0901234567        (bang bam)
    LENH_TIM_TRONG,  // TIM_TRONG,,05/12,18:00,19:00,   (BST)
    LENH_TOPK,       // TOPK,,,,,,3               (heap)
    LENH_THONG_KE,   // THONG_KE,,,,,             (sap xep, ghi bao_cao.csv)
    LENH_KHONG_RO
};

struct Lenh {
    LoaiLenh loai;
    std::string maSan;
    int ngay;
    int batDau, ketThuc;
    std::string sdt;
    int k;
    int dong;            // so dong trong file CSV, de bao loi
    std::string goc;     // dong CSV goc, de hien thi
    Lenh() : loai(LENH_KHONG_RO), ngay(0), batDau(0), ketThuc(0), k(0), dong(0) {}
};

// Ket qua sau khi chay 1 lenh
enum MaKetQua { KQ_THANH_CONG, KQ_VAO_HANG_CHO, KQ_KHONG_TIM_THAY, KQ_LOI };

struct KetQuaLenh {
    MaKetQua ma;
    std::string thongBao;  // khong dau, de ve bang graphics.h
    int idPhieu;           // phieu vua thao tac (-1 neu khong co)
    KetQuaLenh() : ma(KQ_LOI), idPhieu(-1) {}
};

// ---------------------------------------------------------------- Ham tien ich
inline LoaiLenh docLoaiLenh(const std::string& s) {
    if (s == "DAT") return LENH_DAT;
    if (s == "HUY") return LENH_HUY;
    if (s == "UNDO") return LENH_UNDO;
    if (s == "TIM") return LENH_TIM;
    if (s == "TIM_TRONG") return LENH_TIM_TRONG;
    if (s == "TOPK") return LENH_TOPK;
    if (s == "THONG_KE") return LENH_THONG_KE;
    return LENH_KHONG_RO;
}

inline const char* tenLenh(LoaiLenh l) {
    switch (l) {
        case LENH_DAT: return "DAT";
        case LENH_HUY: return "HUY";
        case LENH_UNDO: return "UNDO";
        case LENH_TIM: return "TIM";
        case LENH_TIM_TRONG: return "TIM_TRONG";
        case LENH_TOPK: return "TOPK";
        case LENH_THONG_KE: return "THONG_KE";
        default: return "?";
    }
}

// "05/12" -> 1205 ; tra ve -1 neu sai
inline int docNgay(const std::string& s) {
    int d, m;
    if (std::sscanf(s.c_str(), "%d/%d", &d, &m) != 2) return -1;
    if (d < 1 || d > 31 || m < 1 || m > 12) return -1;
    return m * 100 + d;
}

// "07:30" -> 450 ; tra ve -1 neu sai
inline int docGio(const std::string& s) {
    int h, p;
    if (std::sscanf(s.c_str(), "%d:%d", &h, &p) != 2) return -1;
    if (h < 0 || h > 24 || p < 0 || p > 59) return -1;
    return h * 60 + p;
}

inline std::string inNgay(int mmdd) {
    char buf[8];
    std::sprintf(buf, "%02d/%02d", mmdd % 100, mmdd / 100);
    return buf;
}

inline std::string inGio(int phut) {
    char buf[8];
    std::sprintf(buf, "%02d:%02d", phut / 60, phut % 60);
    return buf;
}

#endif
