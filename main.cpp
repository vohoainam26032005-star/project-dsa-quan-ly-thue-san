// main.cpp - Chuong trinh chinh. Phien C - Nam.
//
// Cach chay:
//   app.exe                         doc san.csv, khach.csv, lenh.csv trong data/, mo cua so
//   app.exe lenh.csv                chay file lenh khac, vd app.exe data/lenh_test.csv
//   app.exe --chup N                chay N lenh roi chup 5 man hinh ra anh_chup/ va thoat
//                                   (dung de lay hinh cho bao cao / kiem tra nhanh)
// Phim: 1-5 doi man hinh, Space chay lenh tiep, <- -> doi ngay, B doi cay AVL/BST,
//       R chay lai, P chup anh, Esc thoat.
#include "include/bo_chay_lenh.h"
#include "gui/do_hoa.h"

#include <graphics.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>

// Cong/tru ngay tren dinh dang MMDD (nam 2026, khong nhuan)
static int congNgay(int mmdd, int delta) {
    static const int soNgay[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int m = mmdd / 100, d = mmdd % 100;
    if (m < 1 || m > 12) return mmdd;
    d += delta;
    while (d < 1)  { m = (m == 1 ? 12 : m - 1); d += soNgay[m]; }
    while (d > soNgay[m]) { d -= soNgay[m]; m = (m == 12 ? 1 : m + 1); }
    return m * 100 + d;
}

// Ngay mac dinh de xem: ngay cua lenh vua chay, neu chua co thi ngay cua phieu dau tien
static int ngayMacDinh(const TrangThaiVe& tt) {
    if (tt.ngayGanNhat > 0) return tt.ngayGanNhat;
    if (tt.soPhieu > 0) return tt.dsPhieu[0].ngay;
    return 0;
}

static void chupTatCa(TrangThaiVe& tt, int ngayXem, const char* tienTo) {
    CreateDirectoryA("anh_chup", NULL);
    char ten[128];
    for (int m = 1; m <= SO_MAN_HINH; m++) {
        veManHinh(m, tt, ngayXem);
        std::sprintf(ten, "anh_chup/%s_man_hinh_%d.bmp", tienTo, m);
        chupManHinh(ten);
    }
    tt.xemBST = true;                                        // them 1 anh cay BST de so sanh
    veManHinh(2, tt, ngayXem);
    std::sprintf(ten, "anh_chup/%s_man_hinh_2_BST.bmp", tienTo);
    chupManHinh(ten);
    tt.xemBST = false;
}

int main(int argc, char** argv) {
    const char* fileSan = "data/san.csv";
    const char* fileLenh = "data/lenh.csv";
    int soLenhChup = -1;

    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--chup") == 0 && i + 1 < argc) soLenhChup = std::atoi(argv[++i]);
        else fileLenh = argv[i];
    }

    BoChayLenh bo;
    bool coSan = bo.napSan(fileSan);
    bo.napKhach("data/khach.csv");      // khong co file nay van chay duoc
    bool coLenh = bo.napLenh(fileLenh);

    TrangThaiVe tt;
    bo.layTrangThaiVe(tt);
    if (!coSan || !coLenh) {
        tt.lenhDaChay = 1;   // de thanh trang thai hien thong bao loi
        tt.ketQua.ma = KQ_LOI;
        tt.ketQua.thongBao = std::string("Khong mo duoc ") + (!coSan ? fileSan : fileLenh) +
                             " - hay chay app.exe tu thu muc project";
    }

    moCuaSo();

    // ---- Che do chup anh tu dong
    if (soLenhChup >= 0) {
        for (int i = 0; i < soLenhChup && bo.conLenh(); i++) bo.chayLenhTiepTheo();
        bo.layTrangThaiVe(tt);
        char tienTo[32];
        std::sprintf(tienTo, "sau_%02d_lenh", tt.lenhDaChay);
        chupTatCa(tt, ngayMacDinh(tt), tienTo);
        dongCuaSo();
        return 0;
    }

    // ---- Vong lap chinh
    int manHinh = 1;
    int lechNgay = 0;          // so ngay lech so voi ngay mac dinh (phim mui ten)
    int soAnh = 0;
    while (true) {
        int ngayXem = ngayMacDinh(tt);
        if (ngayXem > 0) ngayXem = congNgay(ngayXem, lechNgay);
        veManHinh(manHinh, tt, ngayXem);

        int c = docPhim();
        if (c == 27) break;                                   // Esc
        else if (c >= '1' && c < '1' + SO_MAN_HINH) manHinh = c - '0';
        else if (c == 'b' || c == 'B') tt.xemBST = !tt.xemBST;
        else if (c == ' ') {
            if (bo.conLenh()) {
                bo.chayLenhTiepTheo();
                bo.layTrangThaiVe(tt);
                lechNgay = 0;                                 // nhay ve ngay cua lenh moi
            } else {
                tt.ketQua.ma = KQ_KHONG_TIM_THAY;
                tt.ketQua.thongBao = "Da het lenh trong file CSV - bam R de chay lai tu dau";
            }
        }
        else if (c == 'r' || c == 'R') { bo.datLai(); bo.layTrangThaiVe(tt); lechNgay = 0; }
        else if (c == 1000 + KEY_LEFT) lechNgay--;
        else if (c == 1000 + KEY_RIGHT) lechNgay++;
        else if (c == 'p' || c == 'P') {
            CreateDirectoryA("anh_chup", NULL);
            char ten[64];
            std::sprintf(ten, "anh_chup/anh_%02d.bmp", ++soAnh);
            chupManHinh(ten);
        }
    }
    dongCuaSo();
    return 0;
}
