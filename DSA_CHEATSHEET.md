# DSA CHEAT SHEET — C (Plug & Play)

---

## 1. SINGLY LINKED LIST

```c
struct Node { int data; struct Node* next; };

struct Node* createNode(int d) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = d; n->next = NULL; return n;
}

// INSERT
struct Node* insertBeg(struct Node* h, int d) {
    struct Node* n = createNode(d); n->next = h; return n;
}
struct Node* insertEnd(struct Node* h, int d) {
    struct Node* n = createNode(d);
    if (!h) return n;
    struct Node* t = h; while (t->next) t = t->next;
    t->next = n; return h;
}
struct Node* insertPos(struct Node* h, int d, int p) {
    if (p == 0) return insertBeg(h, d);
    struct Node* n = createNode(d); struct Node* t = h;
    for (int i = 0; i < p-1 && t; i++) t = t->next;
    if (!t) { free(n); return h; }
    n->next = t->next; t->next = n; return h;
}

// DELETE
struct Node* delBeg(struct Node* h) {
    if (!h) return NULL;
    struct Node* t = h; h = h->next; free(t); return h;
}
struct Node* delEnd(struct Node* h) {
    if (!h) return NULL;
    if (!h->next) { free(h); return NULL; }
    struct Node* t = h; while (t->next->next) t = t->next;
    free(t->next); t->next = NULL; return h;
}
struct Node* delVal(struct Node* h, int key) {
    if (!h) return NULL;
    if (h->data == key) { struct Node* t = h->next; free(h); return t; }
    struct Node* t = h;
    while (t->next && t->next->data != key) t = t->next;
    if (!t->next) return h;
    struct Node* d = t->next; t->next = d->next; free(d); return h;
}

// SEARCH — returns position or -1
int search(struct Node* h, int key) {
    int p = 0; while (h) { if (h->data == key) return p; h = h->next; p++; } return -1;
}

// LENGTH
int getLen(struct Node* h) { int c = 0; while (h) { c++; h = h->next; } return c; }

// MIDDLE (slow-fast)
int getMid(struct Node* h) {
    struct Node *s = h, *f = h;
    while (f && f->next) { s = s->next; f = f->next->next; }
    return s->data;
}

// REVERSE (iterative)
struct Node* reverse(struct Node* h) {
    struct Node *prev = NULL, *cur = h, *nxt;
    while (cur) { nxt = cur->next; cur->next = prev; prev = cur; cur = nxt; }
    return prev;
}

// CHECK CIRCULAR
int isCircular(struct Node* h) {
    if (!h) return 1;
    struct Node* t = h->next; while (t && t != h) t = t->next;
    return t == h;
}

// SORT (bubble)
void sortList(struct Node* h) {
    if (!h) return; int sw; struct Node *p, *last = NULL;
    do { sw = 0; p = h;
        while (p->next != last) {
            if (p->data > p->next->data) { int t = p->data; p->data = p->next->data; p->next->data = t; sw = 1; }
            p = p->next;
        } last = p;
    } while (sw);
}

// MERGE SORTED
struct Node* mergeSort(struct Node* a, struct Node* b) {
    if (!a) return b; if (!b) return a;
    if (a->data <= b->data) { a->next = mergeSort(a->next, b); return a; }
    else { b->next = mergeSort(a, b->next); return b; }
}

// REMOVE DUPLICATES (sorted)
void remDup(struct Node* h) {
    struct Node* c = h;
    while (c && c->next) {
        if (c->data == c->next->data) { struct Node* t = c->next; c->next = t->next; free(t); }
        else c = c->next;
    }
}

// PRINT
void printList(struct Node* h) { while (h) { printf("%d -> ", h->data); h = h->next; } printf("NULL\n"); }
```

---

## 2. DOUBLY LINKED LIST

```c
struct Node { int data; struct Node *prev, *next; };

struct Node* createNode(int d) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = d; n->prev = n->next = NULL; return n;
}

// INSERT
struct Node* insertBeg(struct Node* h, int d) {
    struct Node* n = createNode(d);
    if (h) { n->next = h; h->prev = n; } return n;
}
struct Node* insertEnd(struct Node* h, int d) {
    struct Node* n = createNode(d);
    if (!h) return n;
    struct Node* t = h; while (t->next) t = t->next;
    t->next = n; n->prev = t; return h;
}
struct Node* insertPos(struct Node* h, int d, int p) {
    if (p == 0) return insertBeg(h, d);
    struct Node* n = createNode(d); struct Node* t = h;
    for (int i = 0; i < p-1 && t; i++) t = t->next;
    if (!t) { free(n); return h; }
    n->next = t->next; n->prev = t;
    if (t->next) t->next->prev = n;
    t->next = n; return h;
}

// DELETE
struct Node* delBeg(struct Node* h) {
    if (!h) return NULL; struct Node* t = h; h = h->next;
    if (h) h->prev = NULL; free(t); return h;
}
struct Node* delEnd(struct Node* h) {
    if (!h) return NULL;
    if (!h->next) { free(h); return NULL; }
    struct Node* t = h; while (t->next) t = t->next;
    t->prev->next = NULL; free(t); return h;
}
struct Node* delVal(struct Node* h, int key) {
    if (!h) return NULL;
    struct Node* t = h; while (t && t->data != key) t = t->next;
    if (!t) return h;
    if (t->prev) t->prev->next = t->next; else h = t->next;
    if (t->next) t->next->prev = t->prev;
    free(t); return h;
}

// REVERSE
struct Node* reverse(struct Node* h) {
    struct Node *tmp = NULL, *cur = h;
    while (cur) { tmp = cur->prev; cur->prev = cur->next; cur->next = tmp; cur = cur->prev; }
    return tmp ? tmp->prev : h;
}

// PRINT
void printFwd(struct Node* h) { printf("Fwd: "); while (h) { printf("%d <-> ", h->data); h = h->next; } printf("NULL\n"); }
void printBwd(struct Node* h) {
    if (!h) return; struct Node* t = h; while (t->next) t = t->next;
    printf("Bwd: "); while (t) { printf("%d <-> ", t->data); t = t->prev; } printf("NULL\n");
}
```

---

## 3. CIRCULAR LINKED LIST

```c
// Uses 'last' pointer. last->next = first node.
struct Node { int data; struct Node* next; };

struct Node* insertBeg(struct Node* last, int d) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node)); n->data = d;
    if (!last) { n->next = n; return n; }
    n->next = last->next; last->next = n; return last;
}
struct Node* insertEnd(struct Node* last, int d) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node)); n->data = d;
    if (!last) { n->next = n; return n; }
    n->next = last->next; last->next = n; return n;  // n becomes new last
}
struct Node* delBeg(struct Node* last) {
    if (!last) return NULL;
    if (last->next == last) { free(last); return NULL; }
    struct Node* f = last->next; last->next = f->next; free(f); return last;
}
struct Node* delEnd(struct Node* last) {
    if (!last) return NULL;
    if (last->next == last) { free(last); return NULL; }
    struct Node* t = last->next; while (t->next != last) t = t->next;
    t->next = last->next; free(last); return t;
}
struct Node* delVal(struct Node* last, int key) {
    if (!last) return NULL;
    if (last->next == last && last->data == key) { free(last); return NULL; }
    if (last->next->data == key) { struct Node* t = last->next; last->next = t->next; free(t); return last; }
    struct Node* t = last->next;
    while (t->next != last->next) {
        if (t->next->data == key) {
            struct Node* d = t->next; if (d == last) last = t;
            t->next = d->next; free(d); return last;
        } t = t->next;
    } return last;
}
int getLen(struct Node* last) {
    if (!last) return 0; int c = 0; struct Node* t = last->next;
    do { c++; t = t->next; } while (t != last->next); return c;
}

// JOSEPHUS — every k-th eliminated, returns survivor
int josephus(struct Node* last, int k) {
    struct Node* t = last;
    while (t->next != t) {
        for (int i = 0; i < k-1; i++) t = t->next;
        struct Node* d = t->next; t->next = d->next; free(d);
    }
    int s = t->data; free(t); return s;
}

void printList(struct Node* last) {
    if (!last) { printf("Empty\n"); return; }
    struct Node* t = last->next;
    do { printf("%d -> ", t->data); t = t->next; } while (t != last->next);
    printf("(back to %d)\n", last->next->data);
}
```

---

## 4. BST (Binary Search Tree)

```c
struct Node { int data; struct Node *left, *right; };

struct Node* createNode(int d) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->data = d; n->left = n->right = NULL; return n;
}

// INSERT (recursive)
struct Node* insert(struct Node* r, int d) {
    if (!r) return createNode(d);
    if (d < r->data) r->left = insert(r->left, d);
    else if (d > r->data) r->right = insert(r->right, d);
    return r;
}

// SEARCH
struct Node* search(struct Node* r, int k) {
    if (!r || r->data == k) return r;
    return k < r->data ? search(r->left, k) : search(r->right, k);
}

// MIN / MAX
struct Node* findMin(struct Node* r) { while (r && r->left) r = r->left; return r; }
struct Node* findMax(struct Node* r) { while (r && r->right) r = r->right; return r; }

// DELETE
struct Node* deleteNode(struct Node* r, int k) {
    if (!r) return NULL;
    if (k < r->data) r->left = deleteNode(r->left, k);
    else if (k > r->data) r->right = deleteNode(r->right, k);
    else {
        if (!r->left && !r->right) { free(r); return NULL; }
        if (!r->left) { struct Node* t = r->right; free(r); return t; }
        if (!r->right) { struct Node* t = r->left; free(r); return t; }
        struct Node* s = findMin(r->right);  // inorder successor
        r->data = s->data;
        r->right = deleteNode(r->right, s->data);
    }
    return r;
}

// TRAVERSALS
void inorder(struct Node* r)   { if (!r) return; inorder(r->left); printf("%d ", r->data); inorder(r->right); }
void preorder(struct Node* r)  { if (!r) return; printf("%d ", r->data); preorder(r->left); preorder(r->right); }
void postorder(struct Node* r) { if (!r) return; postorder(r->left); postorder(r->right); printf("%d ", r->data); }

// LEVEL ORDER (BFS)
void levelOrder(struct Node* r) {
    if (!r) return;
    struct Node* q[1000]; int f = 0, re = 0;
    q[re++] = r;
    while (f < re) { struct Node* c = q[f++]; printf("%d ", c->data); if (c->left) q[re++] = c->left; if (c->right) q[re++] = c->right; }
}

// HEIGHT
int height(struct Node* r) {
    if (!r) return -1;
    int l = height(r->left), ri = height(r->right);
    return 1 + (l > ri ? l : ri);
}

// COUNT
int countNodes(struct Node* r)    { return r ? 1 + countNodes(r->left) + countNodes(r->right) : 0; }
int countLeaves(struct Node* r)   { if (!r) return 0; if (!r->left && !r->right) return 1; return countLeaves(r->left) + countLeaves(r->right); }

// SUCCESSOR / PREDECESSOR
struct Node* successor(struct Node* root, struct Node* n) {
    if (n->right) return findMin(n->right);
    struct Node* s = NULL;
    while (root) { if (n->data < root->data) { s = root; root = root->left; } else if (n->data > root->data) root = root->right; else break; }
    return s;
}
struct Node* predecessor(struct Node* root, struct Node* n) {
    if (n->left) return findMax(n->left);
    struct Node* p = NULL;
    while (root) { if (n->data > root->data) { p = root; root = root->right; } else if (n->data < root->data) root = root->left; else break; }
    return p;
}

// IS BALANCED
int isBalanced(struct Node* r) {
    if (!r) return 1;
    int d = height(r->left) - height(r->right);
    if (d > 1 || d < -1) return 0;
    return isBalanced(r->left) && isBalanced(r->right);
}

// SORTED ARRAY -> BST
struct Node* arrToBST(int a[], int lo, int hi) {
    if (lo > hi) return NULL;
    int m = (lo+hi)/2; struct Node* r = createNode(a[m]);
    r->left = arrToBST(a, lo, m-1); r->right = arrToBST(a, m+1, hi); return r;
}

// PRINT TREE (sideways)
void printTree(struct Node* r, int sp) {
    if (!r) return; sp += 5;
    printTree(r->right, sp); printf("\n");
    for (int i = 5; i < sp; i++) printf(" "); printf("%d\n", r->data);
    printTree(r->left, sp);
}
```



## 6. MIN HEAP

```c
#define MAX_SIZE 1000
struct MinHeap { int arr[MAX_SIZE]; int size; };

void initH(struct MinHeap* h) { h->size = 0; }
void swap(int* a, int* b) { int t = *a; *a = *b; *b = t; }
// Parent: (i-1)/2  |  Left: 2i+1  |  Right: 2i+2

void heapUp(struct MinHeap* h, int i) {
    while (i > 0 && h->arr[(i-1)/2] > h->arr[i]) { swap(&h->arr[(i-1)/2], &h->arr[i]); i = (i-1)/2; }
}
void heapDown(struct MinHeap* h, int i) {
    int sm = i, l = 2*i+1, r = 2*i+2;
    if (l < h->size && h->arr[l] < h->arr[sm]) sm = l;
    if (r < h->size && h->arr[r] < h->arr[sm]) sm = r;
    if (sm != i) { swap(&h->arr[i], &h->arr[sm]); heapDown(h, sm); }
}

void insert(struct MinHeap* h, int d) { h->arr[h->size] = d; heapUp(h, h->size); h->size++; }
int getMin(struct MinHeap* h) { return h->arr[0]; }
int extractMin(struct MinHeap* h) {
    int mn = h->arr[0]; h->arr[0] = h->arr[--h->size]; heapDown(h, 0); return mn;
}
void decreaseKey(struct MinHeap* h, int i, int v) { h->arr[i] = v; heapUp(h, i); }
void deleteAt(struct MinHeap* h, int i) { decreaseKey(h, i, INT_MIN); extractMin(h); }  // needs limits.h

void buildHeap(struct MinHeap* h, int a[], int n) {
    for (int i = 0; i < n; i++) h->arr[i] = a[i]; h->size = n;
    for (int i = n/2-1; i >= 0; i--) heapDown(h, i);
}

void heapSort(int a[], int n) {
    struct MinHeap h; buildHeap(&h, a, n);
    for (int i = 0; i < n; i++) a[i] = extractMin(&h);
}

void printHeap(struct MinHeap* h) { for (int i = 0; i < h->size; i++) printf("%d ", h->arr[i]); printf("\n"); }
```

---

## 7. MAX HEAP

```c
#define MAX_SIZE 1000
struct MaxHeap { int arr[MAX_SIZE]; int size; };

void initH(struct MaxHeap* h) { h->size = 0; }
void swap(int* a, int* b) { int t = *a; *a = *b; *b = t; }

void heapUp(struct MaxHeap* h, int i) {
    while (i > 0 && h->arr[(i-1)/2] < h->arr[i]) { swap(&h->arr[(i-1)/2], &h->arr[i]); i = (i-1)/2; }
}
void heapDown(struct MaxHeap* h, int i) {
    int lg = i, l = 2*i+1, r = 2*i+2;
    if (l < h->size && h->arr[l] > h->arr[lg]) lg = l;
    if (r < h->size && h->arr[r] > h->arr[lg]) lg = r;
    if (lg != i) { swap(&h->arr[i], &h->arr[lg]); heapDown(h, lg); }
}

void insert(struct MaxHeap* h, int d) { h->arr[h->size] = d; heapUp(h, h->size); h->size++; }
int getMax(struct MaxHeap* h) { return h->arr[0]; }
int extractMax(struct MaxHeap* h) {
    int mx = h->arr[0]; h->arr[0] = h->arr[--h->size]; heapDown(h, 0); return mx;
}
void increaseKey(struct MaxHeap* h, int i, int v) { h->arr[i] = v; heapUp(h, i); }
void deleteAt(struct MaxHeap* h, int i) { increaseKey(h, i, INT_MAX); extractMax(h); }

void buildHeap(struct MaxHeap* h, int a[], int n) {
    for (int i = 0; i < n; i++) h->arr[i] = a[i]; h->size = n;
    for (int i = n/2-1; i >= 0; i--) heapDown(h, i);
}

// HEAP SORT (ascending)
void heapSortAsc(int a[], int n) {
    struct MaxHeap h; h.size = n;
    for (int i = 0; i < n; i++) h.arr[i] = a[i];
    for (int i = n/2-1; i >= 0; i--) heapDown(&h, i);
    for (int i = n-1; i > 0; i--) { swap(&h.arr[0], &h.arr[i]); h.size--; heapDown(&h, 0); }
    for (int i = 0; i < n; i++) a[i] = h.arr[i];
}
```