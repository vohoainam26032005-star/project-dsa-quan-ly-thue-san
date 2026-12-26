// MinHeap.h - Heap nhi phan, phan tu NHO nhat o goc (chuong 11, phan Heap Sort).
//
// 1) ADT: them phan tu, lay phan tu nho nhat. insert, getMin, removeMin, isEmpty
// 2) Cai dat: cay nhi phan day du luu trong mang; con cua nut i la 2i+1 va 2i+2, cha la (i-1)/2.
//      insert: them vao cuoi mang roi siftUp. removeMin: dua phan tu cuoi len goc roi siftDown. O(log n).
//      Slide dung max-heap (goc lon nhat) de sap xep; o day chi doi chieu so sanh thanh min-heap.
// 3) Ung dung: TOPK. Giu heap gom k khach nhieu luot nhat da gap, goc la khach it luot nhat trong k do;
//      gap khach nhieu luot hon goc thi bo goc, them khach moi -> O(n log k).
#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include "DynamicArray.h"

template <class T>                      // T can co toan tu <
class MinHeap {
    DynamicArray<T> a;

    void Swap(T& x, T& y) { T temp = x; x = y; y = temp; }

    void siftUp(int i) {
        int cha = (i - 1) / 2;
        if (i > 0 && a[i] < a[cha]) {
            Swap(a[i], a[cha]);
            siftUp(cha);
        }
    }
    void siftDown(int i) {
        int child = 2 * i + 1;
        if (child >= a.getLen()) return;                                    // nut la
        if (child + 1 < a.getLen() && a[child + 1] < a[child]) child++;     // chon con nho hon
        if (a[child] < a[i]) {
            Swap(a[child], a[i]);
            siftDown(child);
        }
    }

public:
    bool isEmpty() const { return a.isEmpty(); }
    int getLen() const { return a.getLen(); }
    const T& operator[](int i) const { return a[i]; }       // chi de ve

    const T& getMin() const {
        if (a.isEmpty()) throw "Heap is empty";
        return a[0];
    }
    void insert(const T& x) {
        a.addLast(x);
        siftUp(a.getLen() - 1);
    }
    T removeMin() {
        if (a.isEmpty()) throw "Heap underflow";
        T min = a[0];
        a[0] = a[a.getLen() - 1];
        a.removeLast();
        siftDown(0);
        return min;
    }
};

#endif
