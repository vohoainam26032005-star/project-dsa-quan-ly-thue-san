// HashTable.h - Bang bam, giai quyet dung do bang chuoi - separate chaining (chuong 10).
//
// 1) ADT: tap phan tu truy cap theo khoa. insertItem, searchItem, checkItem, deleteItem, loadFactor
// 2) Cai dat: mang BUCKET danh sach lien ket (dung lai DList cua chuong 5 thay cho list<int>).
//      Ham bam chuoi: hashVal = 37 * hashVal + key[i], roi lay % BUCKET (Hash Function 3 trong slide).
//      Phan tu moi chen vao dau chuoi. Load factor = so phan tu / BUCKET; vuot 0.75 thi rehash:
//      tao bang moi co so bucket la so nguyen to >= gap doi, bam lai tat ca phan tu.
//      Tim, chen, xoa O(1) trung binh, O(n) xau nhat (moi khoa vao cung mot bucket).
// 3) Ung dung: tra khach hang theo so dien thoai.
//
// T can co ham khoa() tra ve chuoi khoa.
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <string>
#include "DList.h"
#include "../include/du_lieu_ve.h"

template <class T>
class HashTable {
    int BUCKET;             // so bucket
    DList<T>* table;        // mang cac danh sach lien ket
    int len;                // so phan tu

    HashTable(const HashTable&);        // khong cho sao chep
    HashTable& operator=(const HashTable&);

    static bool laNguyenTo(int n) {
        if (n < 2) return false;
        for (int i = 2; i * i <= n; i++) if (n % i == 0) return false;
        return true;
    }
    void rehash() {
        DList<T>* cu = table;
        int soCu = BUCKET;
        BUCKET = 2 * BUCKET;
        while (!laNguyenTo(BUCKET)) BUCKET++;
        table = new DList<T>[BUCKET];
        for (int i = 0; i < soCu; i++)
            for (typename DList<T>::Node* p = cu[i].getHead(); p != NULL; p = p->next)
                table[hashFunction(p->data.khoa())].addFirst(p->data);
        delete[] cu;
    }
    typename DList<T>::Node* timNut(const std::string& key) const {
        typename DList<T>::Node* p = table[hashFunction(key)].getHead();
        while (p != NULL && p->data.khoa() != key) p = p->next;
        return p;
    }

public:
    HashTable(int b = 7) { BUCKET = b; table = new DList<T>[BUCKET]; len = 0; }
    ~HashTable() { delete[] table; }

    int getLen() const { return len; }
    int soBucket() const { return BUCKET; }
    double loadFactor() const { return (double)len / BUCKET; }

    // Dung unsigned nen tran so khong thanh so am, khong can cong them tableSize nhu ban int
    int hashFunction(const std::string& key) const {
        unsigned int hashVal = 0;
        for (int i = 0; i < (int)key.length(); i++) hashVal = 37 * hashVal + key[i];
        return hashVal % BUCKET;
    }

    // Tra ve con tro toi phan tu, NULL neu khong co.
    // Con tro het hieu luc sau lan insertItem ke tiep (co the rehash).
    T* searchItem(const std::string& key) const {
        typename DList<T>::Node* p = timNut(key);
        return p == NULL ? NULL : &p->data;
    }
    bool checkItem(const std::string& key) const { return timNut(key) != NULL; }

    // Tra ve false neu khoa da co (khong thay doi)
    bool insertItem(const T& x) {
        if (checkItem(x.khoa())) return false;
        table[hashFunction(x.khoa())].addFirst(x);
        len++;
        if (loadFactor() > 0.75) rehash();
        return true;
    }
    bool deleteItem(const std::string& key) {
        typename DList<T>::Node* p = timNut(key);
        if (p == NULL) return false;
        table[hashFunction(key)].removeItem(p);
        len--;
        return true;
    }

    // Lay chuoi cua bucket i de duyet (displayHash trong slide duyet tung bucket nhu vay)
    const DList<T>& getBucket(int i) const { return table[i]; }

    // Xuat cac bucket cho gui/ ve (chi dung voi T = Khach). Tra ve so phan tu da ghi.
    int veLen(KhachVe ra[], int toiDa) const {
        int dem = 0;
        for (int i = 0; i < BUCKET; i++) {
            int viTri = 0;
            for (typename DList<T>::Node* p = table[i].getHead(); p != NULL && dem < toiDa; p = p->next) {
                ra[dem].sdt = p->data.khoa();
                ra[dem].ten = p->data.ten;
                ra[dem].hssv = p->data.hssv;
                ra[dem].soLuot = p->data.soLuot;
                ra[dem].bucket = i;
                ra[dem].viTri = viTri++;
                dem++;
            }
        }
        return dem;
    }
};

#endif
