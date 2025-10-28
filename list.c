#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct List {
    Node* head;
    int size;
} List;

// Helper: create a new node
Node* createNode(int data) {
    Node* n = malloc(sizeof(Node));
    if (!n) return NULL;
    n->data = data;
    n->next = NULL;
    return n;
}

// Create a new empty list
List* listCreate() {
    List* l = malloc(sizeof(List));
    if (!l) return NULL;
    l->head = NULL;
    l->size = 0;
    return l;
}

// Add element at end
void listAdd(List* l, int data) {
    if (!l) return;
    Node* n = createNode(data);
    if (!l->head) {
        l->head = n;
    } else {
        Node* curr = l->head;
        while (curr->next)
            curr = curr->next;
        curr->next = n;
    }
    l->size++;
}

// Add element at index
int listAddAtIndex(List* l, int index, int data) {
    if (!l || index < 0 || index > l->size) return 0;

    Node* n = createNode(data);
    if (!n) return 0;

    if (index == 0) {
        n->next = l->head;
        l->head = n;
    } else {
        Node* curr = l->head;
        for (int i = 0; i < index - 1 && curr; i++)
            curr = curr->next;
        if (!curr) {
            free(n);
            return 0;
        }
        n->next = curr->next;
        curr->next = n;
    }

    l->size++;
    return 1;
}

// Get element at index
int listGetElemAt(List* l, int index) {
    if (!l || index < 0 || index >= l->size) return -1;

    Node* curr = l->head;
    for (int i = 0; i < index; i++)
        curr = curr->next;

    return curr->data;
}

// Get index of first element with matching data
int listGetIndexOf(List* l, int data) {
    if (!l) return -1;
    Node* curr = l->head;
    int index = 0;

    while (curr) {
        if (curr->data == data)
            return index;
        curr = curr->next;
        index++;
    }
    return -1; // not found
}

// Convert list to string for debugging
char* listToString(List* l) {
    if (!l) return strdup("NULL");
    if (l->size == 0) return strdup("[]");

    // estimate buffer
    int bufferSize = l->size * 12 + 2; // enough for numbers + commas
    char* str = malloc(bufferSize);
    if (!str) return NULL;

    str[0] = '[';
    int pos = 1;
    Node* curr = l->head;
    while (curr) {
        pos += snprintf(str + pos, bufferSize - pos, "%d", curr->data);
        if (curr->next)
            pos += snprintf(str + pos, bufferSize - pos, ", ");
        curr = curr->next;
    }
    snprintf(str + pos, bufferSize - pos, "]");

    return str;
}

// Free list
void listFree(List* l) {
    if (!l) return;
    Node* curr = l->head;
    while (curr) {
        Node* tmp = curr;
        curr = curr->next;
        free(tmp);
    }
    free(l);
}
