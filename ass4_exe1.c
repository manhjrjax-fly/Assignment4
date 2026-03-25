#include <stdio.h>
#include <stdlib.h>

// 1. Định nghĩa cấu trúc node [cite: 145]
struct node {
    int data;
    struct node* next;
};

// 2. Hàm cấp phát node mới (nalloc) [cite: 147, 148]
struct node* nalloc(int data) {
    struct node* p = (struct node*)malloc(sizeof(struct node));
    if (p != NULL) {
        p->data = data;
        p->next = NULL;
    }
    return p;
}

// 3. THÊM CÁC HÀM BẠN ĐÃ VIẾT Ở CÁC CÂU (a), (b), (c), (d), (e) VÀO ĐÂY

void display(struct node* head) {
    struct node* p;
    for (p = head; p != NULL; p = p->next) { // [cite: 151]
        printf("%d -> ", p->data);
    }
    printf("NULL\n");
}

struct node* addback(struct node* head, int data) {
    struct node* p = nalloc(data);
    if (p == NULL) return head;
    if (head == NULL) return p;
    struct node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = p;
    return head;
}

struct node* find(struct node* head, int data) {
    struct node* p;
    for (p = head; p != NULL; p = p->next) {
        if (p->data == data) return p;
    }
    return NULL;
}

struct node* delnode(struct node* head, struct node* pelement) {
    if (head == NULL || pelement == NULL) return head;
    if (head == pelement) {
        struct node* new_head = head->next;
        free(head); // 
        return new_head;
    }
    struct node* prev = head;
    while (prev->next != NULL && prev->next != pelement) {
        prev = prev->next;
    }
    if (prev->next == pelement) {
        prev->next = pelement->next;
        free(pelement);
    }
    return head;
}

void freelist(struct node* head) {
    struct node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp); // 
    }
}

// 4. Hàm main sử dụng các hàm trên
int main() {
    struct node* head = NULL;

    head = addback(head, 10);
    head = addback(head, 20);
    head = addback(head, 30);
    
    printf("Danh sach ban dau: ");
    display(head);

    struct node* target = find(head, 20);
    if (target) printf("Tim thay: %d\n", target->data);

    head = delnode(head, target);
    printf("Sau khi xoa 20: ");
    display(head);

    freelist(head);
    return 0;
}
