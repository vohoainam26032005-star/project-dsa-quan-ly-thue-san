// DList.h - Danh sach lien ket doi (chuong 5).
//
// 1) ADT: day phan tu noi nhau hai chieu.
//      addFirst, addLast, addItem(p, x) them sau nut p, removeItem(p), removeFirst, removeLast,
//      getHead, getTail, getLen, isEmpty
// 2) Cai dat: struct Node { data; next; prev; }. Giu them con tro tail nen addLast la O(1),
//      khong phai di tu head toi cuoi nhu vi du trong slide.
// 3) Ung dung: danh sach tat ca phieu dat. Huy phieu khi da co con tro nut -> O(1), khong doi phan tu.
//      Bang bam (HashTable.h) cung dung DList lam chuoi cua tung bucket.
#ifndef DLIST_H
#define DLIST_H

#include <cstddef>

template <class T>
class DList {
public:
    struct Node {
        T data;
        Node* next;
        Node* prev;
    };

private:
    Node* head;
    Node* tail;
    int len;

public:
    DList() { head = NULL; tail = NULL; len = 0; }
    DList(const DList& a) { head = NULL; tail = NULL; len = 0; *this = a; }
    ~DList() { clear(); }

    DList& operator=(const DList& a) {
        if (this == &a) return *this;
        clear();
        for (Node* p = a.head; p != NULL; p = p->next) addLast(p->data);
        return *this;
    }

    bool isEmpty() const { return head == NULL; }
    int getLen() const { return len; }
    Node* getHead() const { return head; }      // duyet xuoi: p = p->next
    Node* getTail() const { return tail; }      // duyet nguoc: p = p->prev

    // Cac ham them tra ve nut vua tao de noi khac giu con tro. O(1)
    Node* addFirst(const T& x) {
        Node* p = new Node();
        p->data = x;
        p->prev = NULL;
        p->next = head;
        if (head != NULL) head->prev = p;
        else tail = p;
        head = p;
        len++;
        return p;
    }
    Node* addLast(const T& x) {
        if (tail == NULL) return addFirst(x);
        return addItem(tail, x);
    }
    Node* addItem(Node* current, const T& x) {          // them sau nut current
        Node* newNode = new Node();
        newNode->data = x;
        newNode->prev = current;
        newNode->next = current->next;
        newNode->prev->next = newNode;
        if (newNode->next != NULL) newNode->next->prev = newNode;
        else tail = newNode;
        len++;
        return newNode;
    }

    // Noi nut truoc voi nut sau roi giai phong oldNode. O(1)
    void removeItem(Node* oldNode) {
        if (oldNode == NULL) return;
        if (oldNode->prev != NULL) oldNode->prev->next = oldNode->next;
        else head = oldNode->next;
        if (oldNode->next != NULL) oldNode->next->prev = oldNode->prev;
        else tail = oldNode->prev;
        delete oldNode;
        len--;
    }
    void removeFirst() { removeItem(head); }
    void removeLast() { removeItem(tail); }
    void clear() { while (head != NULL) removeFirst(); }
};

#endif
