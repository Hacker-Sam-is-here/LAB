/*
 * ============================================
 *     SINGLY LINKED LIST - Plug & Play
 * ============================================
 * HOW TO USE:
 *   1. Copy the STRUCT section first
 *   2. Copy createNode()
 *   3. Copy any function you need
 *   4. Check REQUIRES tag for dependencies
 * ============================================
 */

/* =========== STRUCT (Copy this first) =========== */
struct Node {
    int data;
    struct Node* next;
};

/* =========== createNode =========== */
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

/* =========== insertAtBeginning =========== */
/* REQUIRES: createNode */
struct Node* insertAtBeginning(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
    newNode->next = head;
    return newNode;
}

/* =========== insertAtEnd =========== */
/* REQUIRES: createNode */
struct Node* insertAtEnd(struct Node* head, int data) {
    struct Node* newNode = createNode(data);
    if (head == NULL) return newNode;
    struct Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    return head;
}

/* =========== insertAtPosition (0-indexed) =========== */
/* REQUIRES: createNode, insertAtBeginning */
struct Node* insertAtPosition(struct Node* head, int data, int pos) {
    if (pos == 0) return insertAtBeginning(head, data);
    struct Node* newNode = createNode(data);
    struct Node* temp = head;
    for (int i = 0; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;
    if (temp == NULL) { printf("Position out of range\n"); free(newNode); return head; }
    newNode->next = temp->next;
    temp->next = newNode;
    return head;
}

/* =========== deleteFromBeginning =========== */
struct Node* deleteFromBeginning(struct Node* head) {
    if (head == NULL) { printf("List is empty\n"); return NULL; }
    struct Node* temp = head;
    head = head->next;
    free(temp);
    return head;
}

/* =========== deleteFromEnd =========== */
struct Node* deleteFromEnd(struct Node* head) {
    if (head == NULL) { printf("List is empty\n"); return NULL; }
    if (head->next == NULL) { free(head); return NULL; }
    struct Node* temp = head;
    while (temp->next->next != NULL)
        temp = temp->next;
    free(temp->next);
    temp->next = NULL;
    return head;
}

/* =========== deleteByValue =========== */
struct Node* deleteByValue(struct Node* head, int key) {
    if (head == NULL) return NULL;
    if (head->data == key) {
        struct Node* temp = head->next;
        free(head);
        return temp;
    }
    struct Node* temp = head;
    while (temp->next != NULL && temp->next->data != key)
        temp = temp->next;
    if (temp->next == NULL) { printf("Value %d not found\n", key); return head; }
    struct Node* toDelete = temp->next;
    temp->next = toDelete->next;
    free(toDelete);
    return head;
}

/* =========== deleteAtPosition (0-indexed) =========== */
/* REQUIRES: deleteFromBeginning */
struct Node* deleteAtPosition(struct Node* head, int pos) {
    if (head == NULL) return NULL;
    if (pos == 0) return deleteFromBeginning(head);
    struct Node* temp = head;
    for (int i = 0; i < pos - 1 && temp->next != NULL; i++)
        temp = temp->next;
    if (temp->next == NULL) { printf("Position out of range\n"); return head; }
    struct Node* toDelete = temp->next;
    temp->next = toDelete->next;
    free(toDelete);
    return head;
}

/* =========== search =========== */
/* Returns position (0-indexed) or -1 if not found */
int search(struct Node* head, int key) {
    struct Node* temp = head;
    int pos = 0;
    while (temp != NULL) {
        if (temp->data == key) return pos;
        temp = temp->next;
        pos++;
    }
    return -1;
}

/* =========== getLength =========== */
int getLength(struct Node* head) {
    int count = 0;
    while (head != NULL) { count++; head = head->next; }
    return count;
}

/* =========== getNth (0-indexed) =========== */
int getNth(struct Node* head, int n) {
    for (int i = 0; i < n && head != NULL; i++)
        head = head->next;
    if (head == NULL) { printf("Index out of range\n"); return -1; }
    return head->data;
}

/* =========== getNthFromEnd =========== */
/* REQUIRES: getLength, getNth */
int getNthFromEnd(struct Node* head, int n) {
    int len = getLength(head);
    if (n > len) { printf("Index out of range\n"); return -1; }
    return getNth(head, len - n);
}

/* =========== getMiddle (slow-fast pointer) =========== */
int getMiddle(struct Node* head) {
    struct Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->data;
}

/* =========== reverse (Iterative) =========== */
struct Node* reverse(struct Node* head) {
    struct Node *prev = NULL, *curr = head, *next = NULL;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

/* =========== reverseRecursive =========== */
struct Node* reverseRecursive(struct Node* head) {
    if (head == NULL || head->next == NULL) return head;
    struct Node* rest = reverseRecursive(head->next);
    head->next->next = head;
    head->next = NULL;
    return rest;
}

/* =========== isCircular =========== */
int isCircular(struct Node* head) {
    if (head == NULL) return 1;
    struct Node* temp = head->next;
    while (temp != NULL && temp != head)
        temp = temp->next;
    return (temp == head);
}

/* =========== detectLoop (Floyd's Cycle Detection) =========== */
int detectLoop(struct Node* head) {
    struct Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return 1;
    }
    return 0;
}

/* =========== findLoopStart =========== */
struct Node* findLoopStart(struct Node* head) {
    struct Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            slow = head;
            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }
    return NULL;
}

/* =========== removeLoop =========== */
void removeLoop(struct Node* head) {
    struct Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            slow = head;
            if (slow == fast) {
                while (fast->next != slow) fast = fast->next;
            } else {
                while (slow->next != fast->next) {
                    slow = slow->next;
                    fast = fast->next;
                }
            }
            fast->next = NULL;
            return;
        }
    }
}

/* =========== isPalindrome =========== */
int isPalindrome(struct Node* head) {
    struct Node *slow = head, *fast = head;
    struct Node *prev = NULL, *temp;
    while (fast != NULL && fast->next != NULL) {
        fast = fast->next->next;
        temp = slow->next;
        slow->next = prev;
        prev = slow;
        slow = temp;
    }
    if (fast != NULL) slow = slow->next; // odd length
    while (prev != NULL && slow != NULL) {
        if (prev->data != slow->data) return 0;
        prev = prev->next;
        slow = slow->next;
    }
    return 1;
}

/* =========== removeDuplicatesSorted =========== */
void removeDuplicatesSorted(struct Node* head) {
    struct Node* curr = head;
    while (curr != NULL && curr->next != NULL) {
        if (curr->data == curr->next->data) {
            struct Node* temp = curr->next;
            curr->next = curr->next->next;
            free(temp);
        } else {
            curr = curr->next;
        }
    }
}

/* =========== sortList (Bubble Sort) =========== */
void sortList(struct Node* head) {
    if (head == NULL) return;
    int swapped;
    struct Node* ptr;
    struct Node* last = NULL;
    do {
        swapped = 0;
        ptr = head;
        while (ptr->next != last) {
            if (ptr->data > ptr->next->data) {
                int temp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = temp;
                swapped = 1;
            }
            ptr = ptr->next;
        }
        last = ptr;
    } while (swapped);
}

/* =========== mergeSorted (Recursive) =========== */
struct Node* mergeSorted(struct Node* a, struct Node* b) {
    if (a == NULL) return b;
    if (b == NULL) return a;
    struct Node* result;
    if (a->data <= b->data) {
        result = a;
        result->next = mergeSorted(a->next, b);
    } else {
        result = b;
        result->next = mergeSorted(a, b->next);
    }
    return result;
}

/* =========== findIntersection =========== */
/* REQUIRES: getLength */
struct Node* findIntersection(struct Node* head1, struct Node* head2) {
    int len1 = getLength(head1), len2 = getLength(head2);
    int diff = abs(len1 - len2);
    struct Node *longer = (len1 > len2) ? head1 : head2;
    struct Node *shorter = (len1 > len2) ? head2 : head1;
    for (int i = 0; i < diff; i++) longer = longer->next;
    while (longer != NULL && shorter != NULL) {
        if (longer == shorter) return longer;
        longer = longer->next;
        shorter = shorter->next;
    }
    return NULL;
}

/* =========== printList =========== */
void printList(struct Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

/* =========== freeList =========== */
void freeList(struct Node* head) {
    struct Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}
