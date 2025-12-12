#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Создание нового узла
Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// Добавление узла в конец списка
void append(Node** head, int value) {
    Node* newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
}

// Вывод списка
void printList(Node* head) {
    Node* temp = head;
    printf("Список: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// Поиск узла по значению
Node* findNode(Node* head, int value) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->data == value)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

// Вставка после узла q
void insertAfter(Node* q, int x) {
    if (q == NULL) return;
    Node* newNode = createNode(x);
    newNode->next = q->next;
    q->next = newNode;
}

// Вставка перед узлом q
void insertBefore(Node** head, Node* q, int x) {
    if (q == NULL) return;
    Node* newNode = createNode(x);

    // если вставляем перед первым элементом
    if (*head == q) {
        newNode->next = *head;
        *head = newNode;
        return;
    }

    Node* temp = *head;
    while (temp != NULL && temp->next != q)
        temp = temp->next;

    if (temp != NULL) {
        newNode->next = q;
        temp->next = newNode;
    }
}

// Удаление списка (освобождение памяти)
void deleteList(Node** head) {
    Node* current = *head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

int main() {
    Node* head = NULL;
    int n, value;

    printf("Введите количество элементов списка: ");
    scanf("%d", &n);

    printf("Введите элементы:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &value);
        append(&head, value);
    }

    printList(head);

    int key, x, choice;
    printf("Введите значение элемента, относительно которого будет вставка: ");
    scanf("%d", &key);

    Node* q = findNode(head, key);
    if (q == NULL) {
        printf("Элемент %d не найден.\n", key);
        deleteList(&head);
        return 0;
    }

    printf("Введите значение нового элемента: ");
    scanf("%d", &x);

    printf("1 - вставить после\n2 - вставить перед\n");
    scanf("%d", &choice);

    if (choice == 1)
        insertAfter(q, x);
    else if (choice == 2)
        insertBefore(&head, q, x);
    else
        printf("Неверный выбор.\n");

    printList(head);

    deleteList(&head);
    return 0;
}

