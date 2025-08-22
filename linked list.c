#include <stdio.h>
#include <stdlib.h>

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Node {
    u32 data;
    struct Node* next;
} Node;

Node* Head = NULL;
Node* Current = NULL;

int isEmpty() {
    return Head == NULL;
}

Node* new_node_with_calloc(u8 data_) {
    Node* newNode = (Node*)calloc(1, sizeof(Node)); 
    newNode->data = data_;
    return newNode;
}

void insert_at_begin(Node* new_node) {
    if (isEmpty()) {
        new_node->next = NULL;
        Head = new_node;
        Current = new_node;
    } else {
        new_node->next = Head;
        Head = new_node;
    }
}

void insert_at_end(Node* new_node) {
    if (isEmpty()) {
        new_node->next = NULL;
        Head = new_node;
        Current = new_node;
    } else {
        Current->next = new_node;
        Current = new_node;
        new_node->next = NULL;
    }
}

void print_list(void) {
    Node* temp = Head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

Node* search(u32 value) {
    Node* temp = Head;
    while (temp != NULL) {
        if (temp->data == value)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

void modify(u32 old, u32 new) {
    Node* temp = Head;
    while (temp != NULL) {
        if (temp->data == old) {
            temp->data = new;
            return;
        }
        temp = temp->next;
    }
}

u32 count(void) {
    u32 counter = 0;
    Node* temp = Head;
    while (temp != NULL) {
        counter++;
        temp = temp->next;
    }
    return counter;
}

void delete_node_one_pointer(u32 value) {
    Node** pp = &Head;

    while (*pp != NULL) {
        if ((*pp)->data == value) {
            Node* temp = *pp;
            *pp = (*pp)->next;

            if (temp == Current) {
                Current = NULL;
            }

            free(temp);
            return;
        }
        pp = &(*pp)->next;
    }

    printf("Value %d not found.\n", value);
}

int main(void) {
    Node* n1 = new_node_with_calloc(2);
    Node* n2 = new_node_with_calloc(4);
    Node* n3 = new_node_with_calloc(6);

    insert_at_end(n1);
    insert_at_end(n2);
    insert_at_end(n3);

    print_list(); // 2 4 6

    delete_node_one_pointer(4);

    print_list(); // 2 6

    return 0;
}
