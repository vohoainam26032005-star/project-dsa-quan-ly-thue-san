// main.cpp - Chuong trinh chinh. Nam.
//
// Cach chay:
//   app.exe                         doc san.csv, bang_gia.csv, khach.csv, lenh.csv trong data/, mo cua so
//   app.exe lenh.csv                chay file lenh khac, vd app.exe data/lenh_test.csv
//   app.exe --chup N                chay N lenh roi chup 5 man hinh ra anh_chup/ va thoat
//                                   (dung de lay hinh cho bao cao / kiem tra nhanh)
// Phim: 1-5 doi man hinh, Space chay lenh tiep, <- -> doi ngay, len/xuong doi gio, B doi cay AVL/BST,
//       R chay lai, P chup anh, Esc thoat. Bam chuot vao tab va cac nut cung duoc.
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

// Gio mac dinh de xem: gio bat dau trong lenh vua chay
static int gioMacDinh(const TrangThaiVe& tt) { return tt.gioGanNhat >= 0 ? tt.gioGanNhat : 7 * 60; }

static void chupTatCa(TrangThaiVe& tt, int ngayXem, const char* tienTo) {
    CreateDirectoryA("anh_chup", NULL);
    char ten[128];
    for (int m = 1; m <= SO_MAN_HINH; m++) {
        veManHinh(m, tt, ngayXem, gioMacDinh(tt));
        std::sprintf(ten, "anh_chup/%s_man_hinh_%d.bmp", tienTo, m);
        chupManHinh(ten);
    }
    tt.xemBST = true;                                        // them 1 anh cay BST de so sanh
    veManHinh(2, tt, ngayXem, gioMacDinh(tt));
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
    bool coGia = bo.napGia("data/bang_gia.csv");
    bo.napKhach("data/khach.csv");      // khong co file nay van chay duoc
    bool coLenh = bo.napLenh(fileLenh);

    static TrangThaiVe tt;   // struct lon (gan 800 KB) nen khong dat tren stack
    bo.layTrangThaiVe(tt);
    if (!coSan || !coGia || !coLenh) {
        tt.lenhDaChay = 1;   // de thanh trang thai hien thong bao loi
        tt.ketQua.ma = KQ_LOI;
        tt.ketQua.thongBao = std::string("Không đọc được ") + (!coSan ? fileSan : (!coGia ? "data/bang_gia.csv" : fileLenh));
    }

    moCuaSo(soLenhChup >= 0 ? 1.25 : 0);          // chup anh thi co dinh ti le de anh nao cung nhu nhau

    // ---- Che do chup anh tu dong
    if (soLenhChup >= 0) {
        for (int i = 0; i < soLenhChup && bo.conLenh(); i++) bo.chayLenhTiepTheo();
        bo.layTrangThaiVe(tt);
        char tienTo[32];
        std::sprintf(tienTo, "sau_%02d_lenh", tt.lenhDaChay);
        chupTatCa(tt, tt.ngayGanNhat, tienTo);
        dongCuaSo();
        return 0;
    }

    // ---- Vong lap chinh
    int manHinh = 1;
    int lechNgay = 0;          // so ngay lech so voi ngay cua lenh vua chay (phim <- ->)
    int gioXem = gioMacDinh(tt);
    int gioMo = tt.soKhung > 0 ? tt.khung[0].tu : 0, gioDong = tt.soKhung > 0 ? tt.khung[tt.soKhung - 1].den : 24 * 60;
    int soAnh = 0;
    while (true) {
        int ngayXem = tt.ngayGanNhat;
        if (ngayXem > 0) ngayXem = congNgay(ngayXem, lechNgay);
        veManHinh(manHinh, tt, ngayXem, gioXem);

        int c = docPhim();
        if (c == 27) break;                                   // Esc
        else if (c >= '1' && c < '1' + SO_MAN_HINH) manHinh = c - '0';
        else if (c == 'b' || c == 'B') tt.xemBST = !tt.xemBST;
        else if (c == ' ') {
            if (bo.conLenh()) {
                bo.chayLenhTiepTheo();
                bo.layTrangThaiVe(tt);
                lechNgay = 0;                                 // nhay ve ngay, gio cua lenh moi
                gioXem = gioMacDinh(tt);
            } else {
                tt.ketQua.ma = KQ_KHONG_TIM_THAY;
                tt.ketQua.thongBao = "Đã hết lệnh trong file CSV";
            }
        }
        else if (c == 'r' || c == 'R') { bo.datLai(); bo.layTrangThaiVe(tt); lechNgay = 0; gioXem = gioMacDinh(tt); }
        else if (c == 1000 + KEY_LEFT) lechNgay--;
        else if (c == 1000 + KEY_RIGHT) lechNgay++;
        else if (c == 1000 + KEY_UP && gioXem - 30 >= gioMo) gioXem -= 30;
        else if (c == 1000 + KEY_DOWN && gioXem + 30 < gioDong) gioXem += 30;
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
