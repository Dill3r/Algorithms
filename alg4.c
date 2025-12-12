#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
    int height;
    int size;
} Node;

int max(int a, int b) { return a > b ? a : b; }

int height(Node* n) { return n ? n->height : 0; }

int size(Node* n) { return n ? n->size : 0; }

void update(Node* n) {
    if (!n) return;
    n->height = 1 + max(height(n->left), height(n->right));
    n->size = 1 + size(n->left) + size(n->right);
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T = x->right;

    x->right = y;
    y->left = T;

    update(y);
    update(x);

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T = y->left;

    y->left = x;
    x->right = T;

    update(x);
    update(y);

    return y;
}

int getBalance(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}
Node* createNode(int key) {
    Node* n = malloc(sizeof(Node));
    n->key = key;
    n->left = n->right = NULL;
    n->height = 1;
    n->size = 1;
    return n;
}


Node* insert(Node* node, int key) {
    if (!node) return createNode(key);

    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;

    update(node);

    int balance = getBalance(node);

    
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void printTree(Node* root, int level) {
    if (!root) return;

    printTree(root->right, level + 1);

    for (int i = 0; i < level; i++)
        printf("    ");

    if (level > 0)
        printf("└── %d\n", root->key);
    else
        printf("%d\n", root->key);

    printTree(root->left, level + 1);
}


int countSpecial(Node* n) {
    if (!n) return 0;

    int hl = height(n->left);
    int hr = height(n->right);

    int sl = size(n->left);
    int sr = size(n->right);

    int ok = (hl == hr) || (sl == sr);

    return ok + countSpecial(n->left) + countSpecial(n->right);
}

void deleteTree(Node* n) {
    if (!n) return;
    deleteTree(n->left);
    deleteTree(n->right);
    free(n);
}

int main() {
    Node* root = NULL;

    int choice;
    printf("Выберите способ ввода:\n");
    printf("1 — Чтение из lab.txt\n");
    printf("2 — Рандомная генерация\n");
    printf("Ваш выбор: ");
    scanf("%d", &choice);

    if (choice == 1) {
        FILE* f = fopen("lab.txt", "r");
        if (!f) {
            printf("Ошибка: файл lab.txt не найден!\n");
            return 1;
        }
        int x;
        while (fscanf(f, "%d", &x) == 1)
            root = insert(root, x);
        fclose(f);

    } else {
        int n;
        printf("Введите количество элементов: ");
        scanf("%d", &n);

        srand(time(NULL));
        for (int i = 0; i < n; i++) {
            int x = rand() % 100;
            root = insert(root, x);
        }
    }

    printf("\n=== Дерево АВЛ ===\n\n");
    printTree(root, 0);

    printf("\n=== Подсчёт по условию варианта ===\n");
    int res = countSpecial(root);
    printf("Количество вершин: %d\n", res);

    deleteTree(root);
    return 0;
}

