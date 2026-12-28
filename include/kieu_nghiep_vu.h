// kieu_nghiep_vu.h - Cac kieu nghiep vu dung chung cho ca nhom (ds/, core/, gui/)
//
// Can doi thi bao ca nhom (Nam quyet dinh).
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
    std::string ten;     // Sân VND 1
    std::string khoa() const { return ma; }                         // khoa cua cay BST/AVL
    bool operator<(const San& b) const { return ma < b.ma; }        // nap chong toan tu (chuong 2)
};

// ---------------------------------------------------------------- Khung gia
// Gia mot gio choi trong khoang [tu, den). Ca 8 san dung chung bang gia.
struct KhungGia {
    int tu, den;                 // phut
    int giaThuong, giaHSSV;      // VND / gio
    KhungGia() : tu(0), den(0), giaThuong(0), giaHSSV(0) {}
};

// ---------------------------------------------------------------- Khach
struct Khach {
    std::string sdt;     // khoa cua bang bam
    std::string ten;
    bool hssv;           // hoc sinh, sinh vien: duoc tinh gia HSSV
    int soLuot;          // so phieu dang hieu luc, dung cho TOPK
    Khach() : hssv(false), soLuot(0) {}
    std::string khoa() const { return sdt; }    // HashTable dung de bam
};

// ---------------------------------------------------------------- Phieu dat
struct PhieuDat {
    int id;
    std::string maSan;
    int ngay;            // MMDD
    int batDau, ketThuc; // phut, [batDau, ketThuc)
    std::string sdt;
    double tien;         // tinh mot lan luc dat, theo bang gia va loai khach
    PhieuDat() : id(0), ngay(0), batDau(0), ketThuc(0), tien(0) {}
};

// Hai phieu cung san, cung ngay co trung gio khong (khoang nua mo).
inline bool trungGio(const PhieuDat& a, const PhieuDat& b) {
    return a.maSan == b.maSan && a.ngay == b.ngay &&
           a.batDau < b.ketThuc && b.batDau < a.ketThuc;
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
    LENH_GOI_Y_LUOT, // GOI_Y_LUOT,S01,05/12,,,   (tham lam: nhieu luot nhat)
    LENH_GOI_Y_TIEN, // GOI_Y_TIEN,S01,05/12,,,   (quy hoach dong: nhieu tien nhat)
    LENH_KHONG_RO
};

struct Lenh {
    LoaiLenh loai;
    std::string maSan;
    int ngay;
    int batDau, ketThuc;
    std::string sdt;     // ngay, gio: -1 neu de trong hoac sai dinh dang
    int k;
    int dong;            // so dong trong file CSV, de bao loi
    std::string goc;     // dong CSV goc, de hien thi
    Lenh() : loai(LENH_KHONG_RO), ngay(-1), batDau(-1), ketThuc(-1), k(0), dong(0) {}
};

// Ket qua sau khi chay 1 lenh
enum MaKetQua { KQ_THANH_CONG, KQ_VAO_HANG_CHO, KQ_KHONG_TIM_THAY, KQ_LOI };

struct KetQuaLenh {
    MaKetQua ma;
    std::string thongBao;  // UTF-8, hien o thanh trang thai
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
    if (s == "GOI_Y_LUOT") return LENH_GOI_Y_LUOT;
    if (s == "GOI_Y_TIEN") return LENH_GOI_Y_TIEN;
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
        case LENH_GOI_Y_LUOT: return "GOI_Y_LUOT";
        case LENH_GOI_Y_TIEN: return "GOI_Y_TIEN";
        default: return "?";
    }
}

// "05/12" -> 1205 ; tra ve -1 neu sai
inline int docNgay(const std::string& s) {
    int d, m;
    if (std::sscanf(s.c_str(), "%d/%d", &d, &m) != 2) return -1;
    const int soNgay[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12 || d < 1 || d > soNgay[m]) return -1;
    return m * 100 + d;
}

// "07:30" -> 450 ; tra ve -1 neu sai
inline int docGio(const std::string& s) {
    int h, p;
    if (std::sscanf(s.c_str(), "%d:%d", &h, &p) != 2) return -1;
    if (h < 0 || p < 0 || p > 59 || h * 60 + p > 24 * 60) return -1;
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
