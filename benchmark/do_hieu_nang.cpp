// do_hieu_nang.cpp - Do thoi gian chay that de so voi do phuc tap ly thuyet. Phien C - Nam (tuan 9).
//
// Ghi ket qua ra benchmark/thoi_gian.csv (mo bang Excel de ve bieu do).
// Moi phep do lap lai nhieu lan va lay gia tri NHO NHAT de bot nhieu do Windows chay viec khac.
#include "../core/giai_thuat.h"
#include "../ds/AVL.h"
#include "../ds/DList.h"
#include "../ds/DynamicArray.h"
#include "../ds/HashTable.h"
#include "../include/bo_chay_lenh.h"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <windows.h>

using namespace std;

static double msHienTai() {
    LARGE_INTEGER dem, tanSo;
    QueryPerformanceCounter(&dem);
    QueryPerformanceFrequency(&tanSo);
    return dem.QuadPart * 1000.0 / tanSo.QuadPart;
}
static int soNgauNhien(int n) { return (int)(((unsigned)rand() * 32768u + rand()) % (unsigned)n); }

static ofstream f;
static volatile long long chongToiUu = 0;       // giu ket qua lai de trinh bien dich khong bo vong lap

static void ghi(const char* bang, int n, const char* cach, double giaTri, const char* donVi) {
    printf("  %-14s n = %-7d %-26s %12.4f %s\n", bang, n, cach, giaTri, donVi);
    f << bang << "," << n << "," << cach << "," << giaTri << "," << donVi << "\n";
}

// ---------------------------------------------------------------- 1. Kiem tra trung lich
struct Lich {
    int ngay, batDau, ketThuc;
    bool operator<(const Lich& b) const { return ngay != b.ngay ? ngay < b.ngay : batDau < b.batDau; }
};
static bool chong(const Lich& a, const Lich& b) {
    return a.ngay == b.ngay && a.batDau < b.ketThuc && b.batDau < a.ketThuc;
}
static void doTrungLich(int n) {
    DynamicArray<Lich> lich;                    // moi ngay 8 phieu, moi phieu 60 phut, cach nhau 60 phut
    for (int i = 0; i < n; i++) {
        Lich p = {i / 8, 360 + i % 8 * 120, 420 + i % 8 * 120};
        lich.addLast(p);
    }
    const int SO_CAU_HOI = 1000;
    Lich* hoi = new Lich[SO_CAU_HOI];
    for (int i = 0; i < SO_CAU_HOI; i++) {      // cac khung gio trong -> duyet tuan tu phai xet het
        int k = soNgauNhien(n);
        hoi[i].ngay = k / 8; hoi[i].batDau = 420 + k % 8 * 120; hoi[i].ketThuc = 480 + k % 8 * 120;
    }
    double tuanTu = 1e18, nhiPhan = 1e18;
    int trung1 = 0, trung2 = 0;
    for (int lan = 0; lan < 3; lan++) {
        double t = msHienTai();
        trung1 = 0;
        for (int i = 0; i < SO_CAU_HOI; i++)
            for (int j = 0; j < n; j++) if (chong(lich[j], hoi[i])) { trung1++; break; }
        t = msHienTai() - t;
        if (t < tuanTu) tuanTu = t;
    }
    for (int lan = 0; lan < 20; lan++) {
        double t = msHienTai();
        trung2 = 0;
        for (int i = 0; i < SO_CAU_HOI; i++) {
            int p = lich.viTriChen(hoi[i]);
            if ((p > 0 && chong(lich[p - 1], hoi[i])) || (p < n && chong(lich[p], hoi[i]))) trung2++;
        }
        t = msHienTai() - t;
        if (t < nhiPhan) nhiPhan = t;
    }
    if (trung1 != trung2) printf("  SAI: hai cach cho ket qua khac nhau\n");
    ghi("trung_lich", n, "Duyet tuan tu O(k)", tuanTu * 1000 / SO_CAU_HOI, "us/lan");
    ghi("trung_lich", n, "Tim nhi phan O(log k)", nhiPhan * 1000 / SO_CAU_HOI, "us/lan");
    delete[] hoi;
}

// ---------------------------------------------------------------- 2. Tim khach theo SDT
static void doTimKhach(int n) {
    DynamicArray<Khach> mang;
    HashTable<Khach> bang;
    for (int i = 0; i < n; i++) {
        char sdt[16];
        sprintf(sdt, "09%08d", i * 7);
        Khach k;
        k.sdt = sdt;
        k.soLuot = i;
        mang.addLast(k);
        bang.insertItem(k);
    }
    const int SO_CAU_HOI = 500;
    DynamicArray<string> hoi;
    for (int i = 0; i < SO_CAU_HOI; i++) hoi.addLast(mang[soNgauNhien(n)].sdt);
    double tuanTu = 1e18, bam = 1e18;
    long long tong1 = 0, tong2 = 0;
    for (int lan = 0; lan < 3; lan++) {
        double t = msHienTai();
        tong1 = 0;
        for (int i = 0; i < SO_CAU_HOI; i++)
            for (int j = 0; j < n; j++) if (mang[j].sdt == hoi[i]) { tong1 += mang[j].soLuot; break; }
        t = msHienTai() - t;
        if (t < tuanTu) tuanTu = t;
    }
    for (int lan = 0; lan < 20; lan++) {
        double t = msHienTai();
        tong2 = 0;
        for (int i = 0; i < SO_CAU_HOI; i++) tong2 += bang.searchItem(hoi[i])->soLuot;
        t = msHienTai() - t;
        if (t < bam) bam = t;
    }
    if (tong1 != tong2) printf("  SAI: hai cach cho ket qua khac nhau\n");
    ghi("tim_khach", n, "Duyet mang O(n)", tuanTu * 1000 / SO_CAU_HOI, "us/lan");
    ghi("tim_khach", n, "Bang bam O(1)", bam * 1000 / SO_CAU_HOI, "us/lan");
}

// ---------------------------------------------------------------- 3. BST va AVL khi khoa chen tang dan
static void doCay(int n) {
    BST<int> bst;
    AVL<int> avl;
    BST<int>* cay[2] = {&bst, &avl};            // da hinh: con tro lop cha tro toi ca hai loai cay
    const char* ten[2] = {"BST", "AVL"};
    for (int c = 0; c < 2; c++) {
        double t = msHienTai();
        for (int i = 0; i < n; i++) cay[c]->insert(i);
        t = msHienTai() - t;
        ghi("cay_cao", n, ten[c], cay[c]->height(), "tang");
        ghi("cay_chen", n, ten[c], t, "ms");
        double tim = 1e18;
        for (int lan = 0; lan < 3; lan++) {
            srand(1);
            double t2 = msHienTai();
            for (int i = 0; i < 2000; i++) chongToiUu += *cay[c]->find(soNgauNhien(n));
            t2 = msHienTai() - t2;
            if (t2 < tim) tim = t2;
        }
        ghi("cay_tim", n, ten[c], tim * 1000 / 2000, "us/lan");
    }
}

// ---------------------------------------------------------------- 4. Sap xep
struct Dong {
    int ma;
    double tien;
    bool operator<(const Dong& b) const { return tien < b.tien; }
};
static bool coThuTu(const Dong a[], int n) {
    for (int i = 1; i < n; i++) if (a[i] < a[i - 1]) return false;
    return true;
}
static void doSapXep(int n, bool daSapXep) {
    Dong* goc = new Dong[n];
    Dong* a = new Dong[n];
    for (int i = 0; i < n; i++) { goc[i].ma = i; goc[i].tien = daSapXep ? i : soNgauNhien(1000000000); }
    const char* bang = daSapXep ? "sap_xep_san" : "sap_xep";
    const char* ten[3] = {"Insertion sort", "Merge sort", "Quick sort"};
    int soLan = n <= 10000 ? 5 : 1;
    for (int c = 0; c < 3; c++) {
        double nhoNhat = 1e18;
        int lap = (c == 0 && !daSapXep) || (c == 2 && daSapXep) ? soLan : 5;    // cac truong hop O(n^2) chay it lan hon
        for (int lan = 0; lan < lap; lan++) {
            for (int i = 0; i < n; i++) a[i] = goc[i];
            double t = msHienTai();
            if (c == 0) insertionSort(a, n);
            else if (c == 1) mergeSort(a, 0, n - 1);
            else quickSort(a, 0, n - 1);
            t = msHienTai() - t;
            if (t < nhoNhat) nhoNhat = t;
            if (!coThuTu(a, n)) printf("  SAI: %s\n", ten[c]);
        }
        ghi(bang, n, ten[c], nhoNhat, "ms");
    }
    delete[] goc;
    delete[] a;
}

// ---------------------------------------------------------------- 5. Xoa phieu o giua: mang va DSLK doi
static void doXoaGiua(int n) {
    const int SO_LAN = 500;
    DynamicArray<PhieuDat> mang;
    DList<PhieuDat> ds;
    DynamicArray<DList<PhieuDat>::Node*> nut;
    PhieuDat p;
    p.maSan = "S01"; p.sdt = "0901234567";
    for (int i = 0; i < n; i++) { p.id = i; mang.addLast(p); nut.addLast(ds.addLast(p)); }
    double t1 = msHienTai();
    for (int i = 0; i < SO_LAN; i++) mang.removeItem(mang.getLen() / 2);
    t1 = msHienTai() - t1;
    double t2 = msHienTai();
    for (int i = 0; i < SO_LAN; i++) ds.removeItem(nut[n / 2 - SO_LAN / 2 + i]);
    t2 = msHienTai() - t2;
    ghi("xoa_giua", n, "Mang dong O(n)", t1 * 1000 / SO_LAN, "us/lan");
    ghi("xoa_giua", n, "DSLK doi O(1)", t2 * 1000 / SO_LAN, "us/lan");
}

// ---------------------------------------------------------------- 6. Ca chuong trinh voi lenh_lon.csv
static void doChuongTrinh() {
    BoChayLenh bo;
    if (!bo.napSan("data/san.csv") || !bo.napLenh("data/lenh_lon.csv")) {
        printf("  Khong co data/lenh_lon.csv, bo qua\n");
        return;
    }
    int dem[4] = {0, 0, 0, 0}, n = 0;
    double t = msHienTai();
    while (bo.conLenh()) { dem[bo.chayLenhTiepTheo().ma]++; n++; }
    t = msHienTai() - t;
    ghi("chuong_trinh", n, "Chay het lenh_lon.csv", t, "ms");
    printf("    thanh cong %d, vao hang cho %d, khong tim thay %d, loi %d\n", dem[0], dem[1], dem[2], dem[3]);
}

int main() {
    f.open("benchmark/thoi_gian.csv");
    if (!f) { printf("Khong ghi duoc benchmark/thoi_gian.csv (dang mo trong Excel?)\n"); return 1; }
    f << "Bang,N,CachLam,GiaTri,DonVi\n";
    srand(2026);
    int co[3] = {1000, 10000, 100000};
    printf("1. Kiem tra trung lich\n");
    for (int i = 0; i < 3; i++) doTrungLich(co[i]);
    printf("2. Tim khach theo SDT\n");
    for (int i = 0; i < 3; i++) doTimKhach(co[i]);
    printf("3. BST va AVL, khoa chen tang dan\n");
    int coCay[5] = {1000, 2000, 5000, 10000, 20000};    // BST la O(n^2) nen khong do toi 100000
    for (int i = 0; i < 5; i++) doCay(coCay[i]);
    printf("4a. Sap xep du lieu ngau nhien\n");
    for (int i = 0; i < 3; i++) doSapXep(co[i], false);
    printf("4b. Sap xep du lieu da co thu tu (truong hop xau nhat cua quick sort)\n");
    int coSan[3] = {1000, 5000, 10000};
    for (int i = 0; i < 3; i++) doSapXep(coSan[i], true);
    printf("5. Xoa phieu o giua danh sach\n");
    for (int i = 0; i < 3; i++) doXoaGiua(co[i]);
    printf("6. Ca chuong trinh\n");
    doChuongTrinh();
    printf("Da ghi benchmark/thoi_gian.csv\n");
    return 0;
}
