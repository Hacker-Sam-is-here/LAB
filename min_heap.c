/*
 * ============================================
 *         MIN HEAP - Plug & Play
 * ============================================
 * Min Heap: Parent <= Children (Array-based)
 *
 * Parent of i    : (i - 1) / 2
 * Left child of i : 2*i + 1
 * Right child of i: 2*i + 2
 *
 * HOW TO USE:
 *   1. Copy STRUCT + swap + index helpers
 *   2. Copy heapifyUp and heapifyDown
 *   3. Copy any function you need
 *   4. Initialize: struct MinHeap heap; initHeap(&heap);
 * ============================================
 */

/* =========== STRUCT (Copy this first) =========== */
#define MAX_SIZE 1000

struct MinHeap {
    int arr[MAX_SIZE];
    int size;
};

/* =========== UTILITIES (Copy with struct) =========== */
void initHeap(struct MinHeap* heap) { heap->size = 0; }
void swap(int* a, int* b) { int t = *a; *a = *b; *b = t; }
int parent(int i) { return (i - 1) / 2; }
int leftChild(int i) { return 2 * i + 1; }
int rightChild(int i) { return 2 * i + 2; }

/* =========== heapifyUp (used by insert) =========== */
void heapifyUp(struct MinHeap* heap, int i) {
    while (i > 0 && heap->arr[parent(i)] > heap->arr[i]) {
        swap(&heap->arr[parent(i)], &heap->arr[i]);
        i = parent(i);
    }
}

/* =========== heapifyDown (used by extractMin, buildHeap) =========== */
void heapifyDown(struct MinHeap* heap, int i) {
    int smallest = i;
    int left = leftChild(i);
    int right = rightChild(i);
    if (left < heap->size && heap->arr[left] < heap->arr[smallest])
        smallest = left;
    if (right < heap->size && heap->arr[right] < heap->arr[smallest])
        smallest = right;
    if (smallest != i) {
        swap(&heap->arr[i], &heap->arr[smallest]);
        heapifyDown(heap, smallest);
    }
}

/* =========== insert =========== */
/* REQUIRES: heapifyUp */
void insert(struct MinHeap* heap, int data) {
    if (heap->size >= MAX_SIZE) { printf("Heap full\n"); return; }
    heap->arr[heap->size] = data;
    heapifyUp(heap, heap->size);
    heap->size++;
}

/* =========== getMin (Peek) =========== */
int getMin(struct MinHeap* heap) {
    if (heap->size == 0) { printf("Heap empty\n"); return INT_MAX; }
    return heap->arr[0];
}

/* =========== extractMin (Remove root) =========== */
/* REQUIRES: heapifyDown */
int extractMin(struct MinHeap* heap) {
    if (heap->size == 0) { printf("Heap empty\n"); return INT_MAX; }
    int minVal = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;
    heapifyDown(heap, 0);
    return minVal;
}

/* =========== decreaseKey =========== */
/* REQUIRES: heapifyUp */
void decreaseKey(struct MinHeap* heap, int i, int newVal) {
    if (newVal > heap->arr[i]) { printf("New value is greater\n"); return; }
    heap->arr[i] = newVal;
    heapifyUp(heap, i);
}

/* =========== deleteAt (Delete by index) =========== */
/* REQUIRES: decreaseKey, extractMin */
/* Needs: #include <limits.h> */
void deleteAt(struct MinHeap* heap, int i) {
    decreaseKey(heap, i, INT_MIN);
    extractMin(heap);
}

/* =========== deleteByValue =========== */
/* REQUIRES: deleteAt */
void deleteByValue(struct MinHeap* heap, int val) {
    int i;
    for (i = 0; i < heap->size; i++)
        if (heap->arr[i] == val) break;
    if (i == heap->size) { printf("Value %d not found\n", val); return; }
    deleteAt(heap, i);
}

/* =========== search =========== */
int search(struct MinHeap* heap, int key) {
    for (int i = 0; i < heap->size; i++)
        if (heap->arr[i] == key) return i;
    return -1;
}

/* =========== buildHeap (from array) =========== */
/* REQUIRES: heapifyDown */
void buildHeap(struct MinHeap* heap, int arr[], int n) {
    for (int i = 0; i < n && i < MAX_SIZE; i++)
        heap->arr[i] = arr[i];
    heap->size = n;
    for (int i = (n / 2) - 1; i >= 0; i--)
        heapifyDown(heap, i);
}

/* =========== isMinHeap (Check array) =========== */
int isMinHeap(int arr[], int n) {
    for (int i = 0; i <= (n - 2) / 2; i++) {
        if (2 * i + 1 < n && arr[i] > arr[2 * i + 1]) return 0;
        if (2 * i + 2 < n && arr[i] > arr[2 * i + 2]) return 0;
    }
    return 1;
}

/* =========== heapSort (Ascending) =========== */
/* REQUIRES: buildHeap, extractMin */
void heapSort(int arr[], int n) {
    struct MinHeap heap;
    buildHeap(&heap, arr, n);
    for (int i = 0; i < n; i++)
        arr[i] = extractMin(&heap);
}

/* =========== kthSmallest =========== */
/* REQUIRES: buildHeap, extractMin */
int kthSmallest(int arr[], int n, int k) {
    struct MinHeap heap;
    buildHeap(&heap, arr, n);
    int result = -1;
    for (int i = 0; i < k; i++)
        result = extractMin(&heap);
    return result;
}

/* =========== mergeHeaps =========== */
/* REQUIRES: heapifyDown */
void mergeHeaps(struct MinHeap* result, struct MinHeap* h1, struct MinHeap* h2) {
    initHeap(result);
    for (int i = 0; i < h1->size; i++) result->arr[result->size++] = h1->arr[i];
    for (int i = 0; i < h2->size; i++) result->arr[result->size++] = h2->arr[i];
    for (int i = (result->size / 2) - 1; i >= 0; i--)
        heapifyDown(result, i);
}

/* =========== printHeap =========== */
void printHeap(struct MinHeap* heap) {
    printf("Heap: ");
    for (int i = 0; i < heap->size; i++) printf("%d ", heap->arr[i]);
    printf("\n");
}

/* =========== printHeapTree =========== */
void printHeapTree(struct MinHeap* heap) {
    if (heap->size == 0) { printf("Empty\n"); return; }
    int count = 0, levelSize = 1;
    for (int i = 0; i < heap->size; i++) {
        printf("%d  ", heap->arr[i]);
        count++;
        if (count == levelSize) { printf("\n"); levelSize *= 2; count = 0; }
    }
    if (count > 0) printf("\n");
}
