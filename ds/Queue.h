// Queue.h - Hang doi, vao truoc ra truoc - FIFO (chuong 4, 6).
//
// 1) ADT: them o cuoi (rear), lay o dau (front). enqueue, dequeue, getFront, isEmpty
// 2) Cai dat: danh sach lien ket don co hai con tro front va rear -> enqueue, dequeue deu O(1).
// 3) Ung dung: hang cho khi khung gio da kin. Co nguoi huy thi nguoi cho som nhat duoc xet truoc.
#ifndef QUEUE_H
#define QUEUE_H

#include <cstddef>

template <class T>
class Queue {
    struct Node {
        T data;
        Node* next;
    };
    Node* front;
    Node* rear;
    int len;

    Queue(const Queue&);                // khong cho sao chep
    Queue& operator=(const Queue&);

public:
    Queue() { front = NULL; rear = NULL; len = 0; }
    ~Queue() { clear(); }

    bool isEmpty() const { return front == NULL; }
    int getLen() const { return len; }

    void enqueue(const T& x) {
        Node* p = new Node();
        p->data = x;
        p->next = NULL;
        if (rear == NULL) front = p;
        else rear->next = p;
        rear = p;
        len++;
    }
    T dequeue() {
        if (front == NULL) throw "Queue underflow";
        Node* temp = front;
        T data = temp->data;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
        len--;
        return data;
    }
    T& getFront() {
        if (front == NULL) throw "Queue is empty";
        return front->data;
    }
    void clear() { while (!isEmpty()) dequeue(); }

    // Chi de ve: chep toi da toiDa phan tu, ra[0] la front. Tra ve so phan tu da chep.
    int veLen(T ra[], int toiDa) const {
        int i = 0;
        for (Node* p = front; p != NULL && i < toiDa; p = p->next) ra[i++] = p->data;
        return i;
    }
};

#endif
