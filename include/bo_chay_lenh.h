// bo_chay_lenh.h - Giao dien bo chay lenh (core/ cua Vu cai dat).
//
// gui/ va main.cpp chi goi cac ham duoi day, khong biet ben trong dung cau truc du lieu nao.
#ifndef BO_CHAY_LENH_H
#define BO_CHAY_LENH_H

#include "kieu_nghiep_vu.h"
#include "du_lieu_ve.h"

class BoChayLenh {
public:
    BoChayLenh();
    ~BoChayLenh();

    // Doc san.csv (MaSan,TenSan). Tra ve false neu khong mo duoc file.
    bool napSan(const char* tenFile);
    // Doc bang_gia.csv (Tu,Den,GiaThuong,GiaHSSV). Tra ve false neu file thieu hoac sai.
    bool napGia(const char* tenFile);
    // Doc khach.csv (SDT,TenKhach,HSSV) vao bang bam. Khong co file nay cung chay duoc:
    // khach moi se duoc them khi co lenh DAT.
    bool napKhach(const char* tenFile);
    // Doc lenh.csv vao danh sach lenh cho chay. Tra ve false neu khong mo duoc file.
    bool napLenh(const char* tenFile);

    bool conLenh() const;            // con lenh chua chay khong
    KetQuaLenh chayLenhTiepTheo();   // chay 1 lenh, tra ve ket qua
    void datLai();                   // xoa du lieu, quay ve lenh dau tien

    // Do trang thai hien tai ra de gui/ ve.
    void layTrangThaiVe(TrangThaiVe& tt) const;

private:
    struct DuLieu;      // cac cau truc du lieu trong ds/, an sau con tro
    DuLieu* d;
    BoChayLenh(const BoChayLenh&);
    BoChayLenh& operator=(const BoChayLenh&);
};

#endif
