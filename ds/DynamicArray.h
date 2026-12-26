// DynamicArray.h - Danh sach cai bang MANG DONG (chuong 4, 5; tim nhi phan: chuong 10).
//
// 1) ADT: day phan tu danh so 0..len-1.
//      addItem(p, x), addFirst, addLast, removeItem(p), removeFirst, removeLast,
//      getItem / [], getLen, isEmpty, viTriChen(x) (tim nhi phan)
// 2) Cai dat: mang cap phat bang new[]. ArrList trong slide co MAX phan tu co dinh;
//      o day het cho thi cap phat mang moi gap doi roi chep sang -> khong gioi han so phan tu.
// 3) Ung dung: lich dat cua tung san, luon sap xep theo (ngay, gio bat dau)
//      -> tim vi tri chen bang tim nhi phan O(log n).
#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <cstddef>

template <class T>
class DynamicArray {
    T* items;
    int len;        // so phan tu dang co
    int maxLen;     // so phan tu mang chua duoc

    void moRong() {
        maxLen = (maxLen == 0) ? 4 : 2 * maxLen;
        T* moi = new T[maxLen];
        for (int i = 0; i < len; i++) moi[i] = items[i];
        delete[] items;
        items = moi;
    }

    // Binary search (chuong 10), chia doi doan [first, first + size)
    int timNhiPhan(const T& x, int first, int size) const {
        if (size == 0) return first;
        int middle = first + size / 2;
        if (items[middle] < x)
            return timNhiPhan(x, middle + 1, (size - 1) / 2);   // tim nua sau
        return timNhiPhan(x, first, size / 2);                  // tim nua truoc
    }

public:
    DynamicArray() { items = NULL; len = 0; maxLen = 0; }
    DynamicArray(const DynamicArray& a) { items = NULL; len = 0; maxLen = 0; *this = a; }
    ~DynamicArray() { delete[] items; }

    DynamicArray& operator=(const DynamicArray& a) {
        if (this == &a) return *this;
        delete[] items;
        items = NULL; len = 0; maxLen = 0;
        for (int i = 0; i < a.len; i++) addLast(a.items[i]);
        return *this;
    }

    bool isEmpty() const { return len == 0; }
    int getLen() const { return len; }
    T* getArray() { return items; }             // de goi cac ham sap xep T arr[]
    void clear() { len = 0; }

    T& operator[](int p) { return items[p]; }
    const T& operator[](int p) const { return items[p]; }
    T& getItem(int p) {
        if (p < 0 || p >= len) throw "DynamicArray: chi so ngoai pham vi";
        return items[p];
    }

    // Them x vao vi tri p: doi cac phan tu tu p sang phai 1 o. O(n)
    void addItem(int p, const T& x) {
        T moi = x;                              // chep truoc, phong khi x nam ngay trong mang
        if (p < 0) p = 0;
        if (p > len) p = len;
        if (len == maxLen) moRong();
        for (int i = len; i > p; i--) items[i] = items[i - 1];
        items[p] = moi;
        len++;
    }
    void addFirst(const T& x) { addItem(0, x); }
    void addLast(const T& x) { addItem(len, x); }      // O(1) trung binh

    // Xoa phan tu o vi tri p: doi cac phan tu sau p sang trai 1 o. O(n)
    bool removeItem(int p) {
        if (p < 0 || p >= len) return false;
        for (int i = p; i < len - 1; i++) items[i] = items[i + 1];
        len--;
        return true;
    }
    bool removeFirst() { return removeItem(0); }
    bool removeLast() { return removeItem(len - 1); }

    // Mang da sap xep tang dan: tra ve vi tri dau tien co items[p] >= x. O(log n)
    // T can co toan tu <
    int viTriChen(const T& x) const { return timNhiPhan(x, 0, len); }
};

#endif
