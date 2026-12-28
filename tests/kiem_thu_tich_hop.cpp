// kiem_thu_tich_hop.cpp - Kiem thu ca chuong trinh (ds/ + core/), khong can cua so do hoa. Nam.
//
//   Phan 1: chay data/lenh_test.csv, so ket qua tung lenh voi cot MongDoi trong file do.
//   Phan 2: chay nhieu file lenh ngau nhien, sau MOI lenh kiem tra cac tinh chat luon phai dung.
//   Phan 3: TOPK chi xep hang khach dang co phieu.
#include "kiem_tra.h"
#include "../include/bo_chay_lenh.h"
#include "../core/csv.h"
#include "../ds/Stack.h"
#include <cstdlib>
#include <fstream>
#include <iostream>

using namespace std;

static const char* tenKetQua(MaKetQua m) {
    switch (m) {
        case KQ_THANH_CONG: return "OK";
        case KQ_VAO_HANG_CHO: return "CHO";
        case KQ_KHONG_TIM_THAY: return "KHONG";
        default: return "LOI";
    }
}

static string so(int x) { char b[16]; sprintf(b, "%d", x); return b; }

// Ghi trang thai thanh chuoi de so sanh truoc / sau khi hoan tac
static string chupTrangThai(const TrangThaiVe& tt) {
    string s = "phieu";
    for (int i = 0; i < tt.soPhieu; i++) s += " " + so(tt.dsPhieu[i].id);
    s += " | cho " + so(tt.soCho) + ":";
    for (int i = 0; i < tt.soCho && i < VE_MAX_CHO; i++) s += " " + so(tt.hangCho[i].id);
    return s;
}

static bool coPhieu(const TrangThaiVe& tt, int id) {
    for (int i = 0; i < tt.soPhieu; i++) if (tt.dsPhieu[i].id == id) return true;
    return false;
}

// Tinh tien cach khac: cong tung phut. Dung de doi chieu voi BangGia::tinhTien
static double tienTungPhut(const TrangThaiVe& tt, const PhieuDat& p) {
    bool hssv = false;
    for (int i = 0; i < tt.soKhachVe; i++) if (tt.khach[i].sdt == p.sdt) hssv = tt.khach[i].hssv;
    long tong = 0;                                          // don vi: dong x phut
    for (int m = p.batDau; m < p.ketThuc; m++)
        tong += m < 16 * 60 ? (hssv ? 60000 : 80000) : (hssv ? 100000 : 120000);
    return tong / 60.0;
}

// Cac tinh chat phai dung sau moi lenh. Tra ve "" neu dung het.
static string kiemTraTinhChat(const TrangThaiVe& tt) {
    for (int i = 0; i < tt.soPhieu; i++)
        for (int j = 0; j < i; j++)
            if (trungGio(tt.dsPhieu[i], tt.dsPhieu[j])) return "hai phieu trung gio";
    for (int i = 0; i < tt.soCho && i < VE_MAX_CHO; i++) {
        bool trung = false;
        for (int j = 0; j < tt.soPhieu; j++) if (trungGio(tt.hangCho[i], tt.dsPhieu[j])) trung = true;
        if (!trung) return "phieu cho #" + so(tt.hangCho[i].id) + " xep duoc ma chua xep";
        if (i > 0 && tt.hangCho[i].id < tt.hangCho[i - 1].id) return "hang cho sai thu tu den truoc";
    }
    for (int i = 0; i < tt.soPhieu; i++) {
        const PhieuDat& p = tt.dsPhieu[i];
        if (p.batDau < 5 * 60 || p.ketThuc > 23 * 60) return "phieu nam ngoai gio mo cua";
        if (p.tien != tienTungPhut(tt, p)) return "tien phieu #" + so(p.id) + " sai";
    }
    int tong = 0;
    for (int i = 0; i < tt.soKhachVe; i++) tong += tt.khach[i].soLuot;
    if (tong != tt.tongSoPhieu) return "tong so luot cua khach khac so phieu";
    if (tt.soKhach > 0.75 * tt.soBucket) return "load factor vuot 0.75";
    for (int i = 0; i < tt.soNut; i++)
        if (tt.nut[i].canBang > 1 || tt.nut[i].canBang < -1) return "cay AVL mat can bang";
    return "";
}

static void phan1() {
    BoChayLenh bo;
    KT(bo.napSan("data/san.csv") && bo.napGia("data/bang_gia.csv") && bo.napKhach("data/khach.csv") && bo.napLenh("data/lenh_test.csv"));
    ifstream f("data/lenh_test.csv");
    string dong, cot[9];
    int soDong = 0, soLenh = 0;
    docDong(f, dong, soDong);
    TrangThaiVe tt;
    printf("  %-6s%-12s%-9s%-9s%s\n", "Dong", "Lenh", "MongDoi", "KetQua", "Mo ta / thong bao");
    while (docDong(f, dong, soDong)) {
        tachCot(dong, cot, 9);
        KetQuaLenh kq = bo.chayLenhTiepTheo();
        bo.layTrangThaiVe(tt);
        soLenh++;
        bool dung = cot[7] == tenKetQua(kq.ma);
        printf("  %-6d%-12s%-9s%-9s%s\n", soDong, cot[0].c_str(), cot[7].c_str(), tenKetQua(kq.ma), cot[8].c_str());
        if (!dung) printf("      SAI: %s\n", kq.thongBao.c_str());
        KT(dung);
        string loi = kiemTraTinhChat(tt);
        if (loi != "") printf("      SAI TINH CHAT: %s\n", loi.c_str());
        KT(loi == "");
        // kiem tra ky hon o mot so dong
        if (soLenh == 19) KT(!coPhieu(tt, 1) && coPhieu(tt, 5) && tt.soCho == 3);
        if (soLenh == 20) KT(coPhieu(tt, 1) && !coPhieu(tt, 5) && tt.soCho == 4 && tt.hangCho[2].id == 5);
        if (soLenh == 21) KT(tt.soCho == 3);
        if (soLenh == 24) KT(tt.soSanTrong == 6);
        if (soLenh == 25) KT(tt.soMuc == 2 && tt.muc[0].giaTri == 3 && tt.muc[1].giaTri == 1);
        if (soLenh == 27) KT(tt.soLuotChon == 2);
        if (soLenh == 28) KT(tt.tienChon == 320000);        // 06:00-10:00 mot phieu 4 gio x 80000, khach thuong
        if (soLenh == 30) KT(tt.muc[0].ma == "S01" && tt.muc[0].giaTri == 200000);
    }
    KT(!bo.conLenh() && tt.soPhieu == 0 && tt.soCho == 0 && tt.soHoanTac == 0);
    bo.datLai();                                            // phim R: ve lai trang thai dau
    bo.layTrangThaiVe(tt);
    KT(bo.conLenh() && tt.lenhDaChay == 0 && tt.soKhach == 5 && tt.soBucket == 7);
}

static void phan2(int soFile, int soLenhMoiFile) {
    int tongLenh = 0, tongUndo = 0, tongCho = 0, soLoi = 0;
    for (int lan = 0; lan < soFile && soLoi == 0; lan++) {
        {
            ofstream f("tests/ngau_nhien.csv");
            f << "Lenh,San,Ngay,BatDau,KetThuc,SDT,K\n";
            for (int i = 0; i < soLenhMoiFile; i++) {
                int r = rand() % 10, bd = 300 + rand() % 31 * 30, kt = bd + (1 + rand() % 6) * 30;
                string san = "S0" + so(1 + rand() % 3), ngay = rand() % 2 ? "05/12" : "06/12";
                if (r < 6) f << "DAT," << san << "," << ngay << "," << inGio(bd) << "," << inGio(kt) << ",09" << rand() % 40 << ",\n";
                else if (r < 8) f << "HUY," << san << "," << ngay << "," << inGio(bd) << ",,,\n";
                else f << "UNDO,,,,,,\n";
            }
        }
        BoChayLenh bo;
        bo.napSan("data/san.csv");
        bo.napGia("data/bang_gia.csv");
        bo.napLenh("tests/ngau_nhien.csv");
        Stack<string> truoc;                                // trang thai truoc moi lenh DAT/HUY co hieu luc
        TrangThaiVe tt;
        bo.layTrangThaiVe(tt);
        while (bo.conLenh()) {
            string cu = chupTrangThai(tt);
            KetQuaLenh kq = bo.chayLenhTiepTheo();
            bo.layTrangThaiVe(tt);
            tongLenh++;
            string loi = kiemTraTinhChat(tt);
            if (kq.ma == KQ_LOI) loi = "lenh dung ma bao loi: " + kq.thongBao;
            bool doiDuLieu = kq.ma == KQ_THANH_CONG || kq.ma == KQ_VAO_HANG_CHO;
            if (tt.loaiVuaChay == LENH_UNDO) {
                if (doiDuLieu) {
                    tongUndo++;
                    if (chupTrangThai(tt) != truoc.pop()) loi = "hoan tac khong ve dung trang thai cu";
                }
                else if (!truoc.isEmpty()) loi = "stack con phan tu ma UNDO bao rong";
            }
            else if (doiDuLieu) truoc.push(cu);
            else if (chupTrangThai(tt) != cu) loi = "lenh khong thanh cong ma du lieu bi doi";
            if (kq.ma == KQ_VAO_HANG_CHO) tongCho++;
            if (tt.soHoanTac != truoc.getLen()) loi = "so phan tu stack sai";
            if (loi != "") {
                printf("  SAI o file %d, lenh %d (%s): %s\n", lan, tt.lenhDaChay, tt.lenhVuaChay.c_str(), loi.c_str());
                soLoi++;
                break;
            }
        }
    }
    printf("  Ngau nhien: %d file, %d lenh, trong do %d lan vao hang cho, %d lan hoan tac\n",
           soFile, tongLenh, tongCho, tongUndo);
    KT(soLoi == 0);
    if (soLoi == 0) remove("tests/ngau_nhien.csv");         // co loi thi giu lai file de xem
}

// Bang bam co san 5 khach trong khach.csv voi 0 luot, va UNDO dua so luot ve 0.
// Nhung khach do khong duoc vao bang xep hang.
static void phan3() {
    {
        ofstream f("tests/topk.csv");
        f << "Lenh,San,Ngay,BatDau,KetThuc,SDT,K\n"
          << "TOPK,,,,,,3\n"
          << "DAT,S01,05/12,07:00,08:00,0901234567,\n"
          << "TOPK,,,,,,3\n"
          << "UNDO,,,,,,\n"
          << "TOPK,,,,,,3\n";
    }
    BoChayLenh bo;
    KT(bo.napSan("data/san.csv") && bo.napGia("data/bang_gia.csv") && bo.napKhach("data/khach.csv") && bo.napLenh("tests/topk.csv"));
    TrangThaiVe tt;
    KT(bo.chayLenhTiepTheo().ma == KQ_KHONG_TIM_THAY);      // chua ai dat san
    bo.chayLenhTiepTheo();
    KT(bo.chayLenhTiepTheo().ma == KQ_THANH_CONG);
    bo.layTrangThaiVe(tt);
    KT(tt.soMuc == 1 && tt.muc[0].giaTri == 1);             // xin top 3 nhung chi mot khach co phieu
    bo.chayLenhTiepTheo();
    KT(bo.chayLenhTiepTheo().ma == KQ_KHONG_TIM_THAY);      // UNDO xong lai khong con ai
    bo.layTrangThaiVe(tt);
    KT(tt.soMuc == 0);
    remove("tests/topk.csv");
}

int main() {
    srand(2026);
    printf("Phan 1: data/lenh_test.csv\n");
    phan1();
    printf("Phan 2: lenh ngau nhien\n");
    phan2(300, 200);
    printf("Phan 3: TOPK bo qua khach khong co phieu\n");
    phan3();
    return tongKet("tich hop ds/ + core/");
}
