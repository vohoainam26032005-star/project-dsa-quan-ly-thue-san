// bo_chay_lenh.h - Giao dien bo chay lenh (core/ cua Vu cai dat).
//
// BAN DE XUAT cho Hop Buoc 0. gui/ va main.cpp chi goi cac ham duoi day.
//   - Tuan 6: Vu cai bang STL tam (core/bo_chay_lenh.cpp).
//     Trong luc cho, gui/bo_chay_lenh_tam.cpp la ban gia lap cua Nam de test giao dien.
//   - Tuan 8: thay STL tam bang ADT cua Duong (ds/), giu nguyen giao dien nay.
#ifndef BO_CHAY_LENH_H
#define BO_CHAY_LENH_H

#include "kieu_nghiep_vu.h"
#include "du_lieu_ve.h"

class BoChayLenh {
public:
    BoChayLenh();
    ~BoChayLenh();

    // Doc san.csv (MaSan,TenSan,GiaGio). Tra ve false neu khong mo duoc file.
    bool napSan(const char* tenFile);
    // Doc lenh.csv vao danh sach lenh cho chay. Tra ve false neu khong mo duoc file.
    bool napLenh(const char* tenFile);

    bool conLenh() const;            // con lenh chua chay khong
    KetQuaLenh chayLenhTiepTheo();   // chay 1 lenh, tra ve ket qua
    void datLai();                   // xoa du lieu, quay ve lenh dau tien

    // Do trang thai hien tai ra de gui/ ve.
    void layTrangThaiVe(TrangThaiVe& tt) const;

private:
    struct DuLieu;      // an chi tiet cai dat (STL tam hoac ADT cua Duong)
    DuLieu* d;
    BoChayLenh(const BoChayLenh&);
    BoChayLenh& operator=(const BoChayLenh&);
};

#endif
