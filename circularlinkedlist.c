/*
 * ============================================
 *    CIRCULAR LINKED LIST - Plug & Play
 * ============================================
 * NOTE: Uses 'last' pointer (points to last node)
 *       last->next = first node
 *       This gives O(1) insert at both front & end
 *
 * HOW TO USE:
 *   1. Initialize: struct Node* last = NULL;
 *   2. Copy any function you need
 *   3. Check REQUIRES tag for dependencies
 * ============================================
 */

/* =========== STRUCT (Copy this first) =========== */
struct Node {
    int data;
    struct Node* next;
};

/* =========== insertAtBeginning =========== */
/* Returns: updated last pointer */
struct Node* insertAtBeginning(struct Node* last, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    if (last == NULL) {
        newNode->next = newNode;
        return newNode;
    }
    newNode->next = last->next;
    last->next = newNode;
    return last;
}

/* =========== insertAtEnd =========== */
/* Returns: updated last pointer (new node becomes last) */
struct Node* insertAtEnd(struct Node* last, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    if (last == NULL) {
        newNode->next = newNode;
        return newNode;
    }
    newNode->next = last->next;
    last->next = newNode;
    return newNode; // new node IS the new last
}

/* =========== insertAfterValue =========== */
struct Node* insertAfterValue(struct Node* last, int afterVal, int data) {
    if (last == NULL) { printf("List is empty\n"); return NULL; }
    struct Node* temp = last->next;
    do {
        if (temp->data == afterVal) {
            struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
            newNode->data = data;
            newNode->next = temp->next;
            temp->next = newNode;
            if (temp == last) last = newNode;
            return last;
        }
        temp = temp->next;
    } while (temp != last->next);
    printf("Value %d not found\n", afterVal);
    return last;
}

/* =========== deleteFromBeginning =========== */
struct Node* deleteFromBeginning(struct Node* last) {
    if (last == NULL) { printf("List is empty\n"); return NULL; }
    if (last->next == last) { free(last); return NULL; }
    struct Node* first = last->next;
    last->next = first->next;
    free(first);
    return last;
}

/* =========== deleteFromEnd =========== */
struct Node* deleteFromEnd(struct Node* last) {
    if (last == NULL) { printf("List is empty\n"); return NULL; }
    if (last->next == last) { free(last); return NULL; }
    struct Node* temp = last->next;
    while (temp->next != last)
        temp = temp->next;
    temp->next = last->next;
    free(last);
    return temp; // second-to-last becomes new last
}

/* =========== deleteByValue =========== */
struct Node* deleteByValue(struct Node* last, int key) {
    if (last == NULL) { printf("List is empty\n"); return NULL; }
    if (last->next == last && last->data == key) { free(last); return NULL; }
    if (last->next->data == key) {
        struct Node* temp = last->next;
        last->next = temp->next;
        free(temp);
        return last;
    }
    struct Node* temp = last->next;
    while (temp->next != last->next) {
        if (temp->next->data == key) {
            struct Node* toDelete = temp->next;
            if (toDelete == last) last = temp;
            temp->next = toDelete->next;
            free(toDelete);
            return last;
        }
        temp = temp->next;
    }
    printf("Value %d not found\n", key);
    return last;
}

/* =========== search =========== */
int search(struct Node* last, int key) {
    if (last == NULL) return -1;
    struct Node* temp = last->next;
    int pos = 0;
    do {
        if (temp->data == key) return pos;
        temp = temp->next;
        pos++;
    } while (temp != last->next);
    return -1;
}

/* =========== getLength =========== */
int getLength(struct Node* last) {
    if (last == NULL) return 0;
    int count = 0;
    struct Node* temp = last->next;
    do {
        count++;
        temp = temp->next;
    } while (temp != last->next);
    return count;
}

/* =========== isCircular =========== */
/* Pass the HEAD (not last). Checks if any list is circular. */
int isCircular(struct Node* head) {
    if (head == NULL) return 1;
    struct Node* temp = head->next;
    while (temp != NULL && temp != head)
        temp = temp->next;
    return (temp == head);
}

/* =========== josephus (every k-th eliminated) =========== */
/* WARNING: Destroys the list. Returns survivor value. */
int josephus(struct Node* last, int k) {
    if (last == NULL) return -1;
    struct Node* temp = last;
    while (temp->next != temp) {
        for (int i = 0; i < k - 1; i++)
            temp = temp->next;
        struct Node* toDelete = temp->next;
        printf("Eliminated: %d\n", toDelete->data);
        temp->next = toDelete->next;
        free(toDelete);
    }
    int survivor = temp->data;
    free(temp);
    return survivor;
}

/* =========== sortList (Bubble Sort) =========== */
void sortList(struct Node* last) {
    if (last == NULL || last->next == last) return;
    int swapped;
    struct Node* boundary = last;
    do {
        swapped = 0;
        struct Node* ptr = last->next;
        while (ptr != boundary) {
            if (ptr->data > ptr->next->data) {
                int temp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = temp;
                swapped = 1;
            }
            ptr = ptr->next;
        }
        boundary = ptr;
    } while (swapped);
}

/* =========== printList =========== */
void printList(struct Node* last) {
    if (last == NULL) { printf("List is empty\n"); return; }
    struct Node* temp = last->next;
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != last->next);
    printf("(back to %d)\n", last->next->data);
}

/* =========== freeList =========== */
void freeList(struct Node* last) {
    if (last == NULL) return;
    struct Node* curr = last->next;
    struct Node* temp;
    last->next = NULL; // break the circle
    while (curr != NULL) {
        temp = curr;
        curr = curr->next;
        free(temp);
    }
}
