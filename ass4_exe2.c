ls#include <stdio.h>
#include <stdlib.h>

struct tnode {
    int data;
    struct tnode *left;
    struct tnode *right;
};

struct tnode* talloc(int data) {
    struct tnode* p = (struct tnode*)malloc(sizeof(struct tnode));
    if (p != NULL) {
        p->data = data;
        p->left = NULL;
        p->right = NULL;
    }
    return p;
}

struct tnode* addnode(struct tnode* root, int data) {
    if (root == NULL) {
        return talloc(data); // Tạo root mới nếu cây rỗng [cite: 162]
    }
    if (data < root->data) {
        root->left = addnode(root->left, data); // Đệ quy bên trái [cite: 162]
    } else if (data > root->data) {
        root->right = addnode(root->right, data); // Đệ quy bên phải [cite: 163]
    }
    return root;
}

void preorder(struct tnode* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(struct tnode* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int deltree(struct tnode* root) {
    if (root == NULL) return 0;
    
    // Đệ quy xóa hai nhánh và cộng dồn số lượng nút 
    int count = deltree(root->left) + deltree(root->right);
    
    free(root); // Xóa nút hiện tại sau khi đã xong các nút con
    return count + 1; 
}

int main() {
    struct tnode* root = NULL;
    int elements[] = {3, 1, 0, 2, 8, 6, 5, 9};
    int n = sizeof(elements) / sizeof(elements[0]);

    for (int i = 0; i < n; i++) {
        root = addnode(root, elements[i]);
    }

    printf("Pre-order traversal: ");
    preorder(root);
    printf("\n");

    printf("In-order traversal (sorted): ");
    inorder(root);
    printf("\n");

    int deleted = deltree(root);
    printf("Number of nodes deleted: %d\n", deleted);

    return 0;
}
