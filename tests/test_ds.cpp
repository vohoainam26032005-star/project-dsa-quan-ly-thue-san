// test_ds.cpp - Unit test 7 kieu du lieu trong ds/ (rong, 1 phan tu, trung khoa, du lieu ngau nhien).
#include "kiem_tra.h"
#include "../ds/DynamicArray.h"
#include "../ds/DList.h"
#include "../ds/Stack.h"
#include "../ds/Queue.h"
#include "../ds/AVL.h"
#include "../ds/HashTable.h"
#include "../ds/MinHeap.h"
#include <cstdlib>
#include <string>

// Phan tu co khoa la chuoi, dung thu veLen cua cay
struct Ma {
    std::string ma;
    Ma(const char* s = "") : ma(s) {}
    std::string khoa() const { return ma; }
    bool operator<(const Ma& b) const { return ma < b.ma; }
};

// Duyet inorder phai cho day tang dan nghiem ngat, du so phan tu
static bool thuTuDung(const BST<int>& t) {
    DynamicArray<int*> ds;
    t.inorder(ds);
    for (int i = 1; i < ds.getLen(); i++) if (*ds[i] <= *ds[i - 1]) return false;
    return ds.getLen() == t.getLen();
}

static void testMang() {
    DynamicArray<int> a;
    KT(a.isEmpty() && a.viTriChen(5) == 0 && !a.removeFirst());
    a.addLast(10); a.addLast(30); a.addItem(1, 20); a.addFirst(5);
    KT(a.getLen() == 4 && a[0] == 5 && a[1] == 10 && a[2] == 20 && a[3] == 30);
    KT(a.viTriChen(1) == 0 && a.viTriChen(20) == 2 && a.viTriChen(21) == 3 && a.viTriChen(99) == 4);
    a.removeItem(1); a.removeLast();
    KT(a.getLen() == 2 && a[0] == 5 && a[1] == 20);
    DynamicArray<int> b = a;
    b[0] = 99;
    KT(a[0] == 5 && b.getLen() == 2);                     // sao chep sau, khong dung chung bo nho
    for (int i = 0; i < 100; i++) a.addLast(a[0]);        // x nam ngay trong mang dang noi rong
    DynamicArray<int> e;
    e.addLast(1); e.addLast(2); e.addLast(3);
    e.addItem(0, e[1]);                                   // x bi doi cho trong luc chen
    KT(a.getLen() == 102 && a[101] == 5 && e[0] == 2 && e[2] == 2);
    bool nem = false;
    try { a.getItem(500); } catch (const char*) { nem = true; }
    KT(nem);
    // tim nhi phan so voi tim tuan tu
    DynamicArray<int> c;
    for (int i = 0; i < 200; i++) c.addLast(i / 3 * 2);   // co phan tu trung
    bool dung = true;
    for (int x = -1; x < 140; x++) {
        int p = 0;
        while (p < c.getLen() && c[p] < x) p++;
        if (c.viTriChen(x) != p) dung = false;
    }
    KT(dung);
}

static void testDList() {
    typedef DList<int>::Node Node;
    DList<int> l;
    KT(l.isEmpty() && l.getHead() == NULL);
    l.removeFirst(); l.removeLast();                      // rong: khong loi
    l.removeItem(l.addLast(1));
    KT(l.isEmpty() && l.getHead() == NULL && l.getTail() == NULL);      // xoa phan tu duy nhat
    Node* hai = l.addLast(2);
    l.addLast(4); l.addFirst(1);
    Node* ba = l.addItem(hai, 3);
    int xuoi = 0, nguoc = 0;
    for (Node* p = l.getHead(); p != NULL; p = p->next) xuoi = xuoi * 10 + p->data;
    for (Node* p = l.getTail(); p != NULL; p = p->prev) nguoc = nguoc * 10 + p->data;
    KT(xuoi == 1234 && nguoc == 4321 && l.getLen() == 4);
    l.removeItem(ba); l.removeFirst(); l.removeLast();
    KT(l.getLen() == 1 && l.getHead() == hai && l.getTail() == hai);
    DList<int> m = l;
    m.addLast(9);
    KT(l.getLen() == 1 && m.getLen() == 2);
}

static void testStackQueue() {
    Stack<int> s;
    bool nem = false;
    try { s.pop(); } catch (const char*) { nem = true; }
    KT(nem && s.isEmpty());
    for (int i = 1; i <= 5; i++) s.push(i);
    int v[3];
    KT(s.veLen(v, 3) == 3 && v[0] == 5 && v[2] == 3 && s.getTop() == 5);
    int so = 0;
    while (!s.isEmpty()) so = so * 10 + s.pop();
    KT(so == 54321);

    Queue<int> q;
    nem = false;
    try { q.dequeue(); } catch (const char*) { nem = true; }
    KT(nem && q.isEmpty());
    q.enqueue(7);
    KT(q.dequeue() == 7 && q.isEmpty());                  // ve rong roi them lai
    for (int i = 1; i <= 5; i++) q.enqueue(i);
    KT(q.veLen(v, 3) == 3 && v[0] == 1 && v[2] == 3 && q.getFront() == 1);
    so = 0;
    while (!q.isEmpty()) so = so * 10 + q.dequeue();
    KT(so == 12345);
}

static void testBST() {
    BST<int> t;
    KT(t.isEmpty() && t.height() == -1 && !t.find(1) && !t.remove(1) && !t.findMin());
    KT(t.insert(50) && !t.insert(50) && *t.find(50) == 50 && t.height() == 0);     // trung khoa
    KT(t.remove(50) && t.isEmpty());
    int k[] = {50, 30, 70, 20, 40, 60, 80, 65};
    for (int i = 0; i < 8; i++) t.insert(k[i]);
    KT(t.getLen() == 8 && t.height() == 3 && thuTuDung(t) && *t.findMin() == 20 && *t.findMax() == 80);
    KT(t.remove(20) && !t.find(20) && thuTuDung(t));      // TH1: la
    KT(t.remove(60) && t.find(65) && thuTuDung(t));       // TH2: mot con
    KT(t.remove(50) && t.find(65) && t.find(40) && thuTuDung(t) && t.getLen() == 5);  // TH3: hai con
    BST<int> lech;
    for (int i = 0; i < 1000; i++) lech.insert(i);
    KT(lech.height() == 999);                             // khoa tang dan -> suy bien, h = n - 1
}

static void testAVL() {
    int kieu[4][3] = {{3, 2, 1}, {1, 2, 3}, {3, 1, 2}, {1, 3, 2}};      // 4 truong hop xoay
    for (int i = 0; i < 4; i++) {
        AVL<int> t;
        for (int j = 0; j < 3; j++) t.insert(kieu[i][j]);
        KT(t.height() == 1 && t.getLen() == 3 && thuTuDung(t));
    }
    AVL<int> t;
    KT(!t.remove(1));
    for (int i = 1; i <= 1000; i++) t.insert(i);
    KT(t.getLen() == 1000 && t.height() <= 13 && thuTuDung(t));

    // Ngau nhien, doi chieu voi mang danh dau
    AVL<int> a;
    BST<int> b;
    bool co[300] = {false};
    int dem = 0;
    bool dung = true;
    std::srand(1);
    for (int i = 0; i < 20000; i++) {
        int x = std::rand() % 300;
        if (std::rand() % 2) {
            bool moi = !co[x];
            if (a.insert(x) != moi || b.insert(x) != moi) dung = false;
            if (moi) { co[x] = true; dem++; }
        } else {
            if (a.remove(x) != co[x] || b.remove(x) != co[x]) dung = false;
            if (co[x]) { co[x] = false; dem--; }
        }
        if (a.getLen() != dem || b.getLen() != dem) dung = false;
        if (i % 500 == 0) {
            if (!thuTuDung(a) || !thuTuDung(b) || a.height() > 11) dung = false;
            for (int j = 0; j < 300; j++)
                if ((a.find(j) != NULL) != co[j] || (b.find(j) != NULL) != co[j]) dung = false;
        }
    }
    KT(dung);
}

static void testVeLen() {
    AVL<Ma> t;
    const char* ma[] = {"S01", "S02", "S03", "S04", "S05", "S06", "S07"};
    for (int i = 0; i < 7; i++) t.insert(Ma(ma[i]));
    NutVe v[10];
    int n = t.veLen(v, 10), goc = 0;
    bool dung = true;
    for (int i = 0; i < n; i++) {
        if (v[i].khoa != ma[i] || v[i].thuTu != i || v[i].canBang != 0) dung = false;
        if (v[i].cha < 0) goc++;
        else if (v[v[i].cha].tang + 1 != v[i].tang) dung = false;
    }
    // chen, xoa ngau nhien: moi nut cua cay AVL luon co |cao(trai) - cao(phai)| <= 1
    AVL<Ma> a;
    static NutVe w[100];
    for (int i = 0; i < 3000; i++) {
        char s[8];
        std::sprintf(s, "%02d", std::rand() % 100);
        if (std::rand() % 2) a.insert(Ma(s)); else a.remove(Ma(s));
        int m = a.veLen(w, 100);
        for (int j = 0; j < m; j++) if (w[j].canBang > 1 || w[j].canBang < -1) dung = false;
    }
    KT(n == 7 && goc == 1 && dung && v[3].cha == -1);
}

static Khach taoKhach(int i) {
    char sdt[16];
    std::sprintf(sdt, "09%08d", i);
    Khach k;
    k.sdt = sdt;
    k.soLuot = i;
    return k;
}

static void testHash() {
    HashTable<Khach> h;
    KT(h.getLen() == 0 && !h.checkItem("0900000001") && !h.deleteItem("0900000001"));
    for (int i = 1; i <= 5; i++) h.insertItem(taoKhach(i));
    KT(!h.insertItem(taoKhach(1)) && h.getLen() == 5);    // trung khoa
    KT(h.soBucket() == 7);                                // 5/7 = 0.71: chua rehash
    h.insertItem(taoKhach(6));
    KT(h.soBucket() == 17 && h.getLen() == 6);            // 6/7 = 0.86 > 0.75: rehash, 17 nguyen to >= 14
    bool du = true;
    for (int i = 1; i <= 6; i++) {
        Khach* k = h.searchItem(taoKhach(i).sdt);
        if (k == NULL || k->soLuot != i) du = false;
    }
    KT(du);
    KT(h.deleteItem(taoKhach(3).sdt) && !h.checkItem(taoKhach(3).sdt) && h.getLen() == 5);
    KhachVe v[10];
    int n = h.veLen(v, 10);
    du = n == 5;
    for (int i = 0; i < n; i++) if (v[i].bucket != h.hashFunction(v[i].sdt)) du = false;
    KT(du);
    HashTable<Khach> dung(1);                             // luc dau moi khoa deu dung do
    for (int i = 0; i < 5000; i++) dung.insertItem(taoKhach(i));
    du = true;
    for (int i = 0; i < 5000; i++) if (!dung.checkItem(taoKhach(i).sdt)) du = false;
    KT(du && dung.getLen() == 5000 && dung.loadFactor() <= 0.75);
}

static void testHeap() {
    MinHeap<int> h;
    bool nem = false;
    try { h.removeMin(); } catch (const char*) { nem = true; }
    KT(nem);
    h.insert(5);
    KT(h.getMin() == 5 && h.removeMin() == 5 && h.isEmpty());
    for (int i = 0; i < 2000; i++) h.insert(std::rand() % 500);
    bool dung = true;
    for (int i = 1; i < h.getLen(); i++) if (h[i] < h[(i - 1) / 2]) dung = false;     // cha <= con
    int truoc = -1;
    while (!h.isEmpty()) {
        int x = h.removeMin();
        if (x < truoc) dung = false;
        truoc = x;
    }
    KT(dung);                                             // lay lien tuc cho day tang dan
}

int main() {
    testMang(); testDList(); testStackQueue(); testBST(); testAVL(); testVeLen(); testHash(); testHeap();
    return tongKet("ds/ - 7 kieu du lieu");
}
