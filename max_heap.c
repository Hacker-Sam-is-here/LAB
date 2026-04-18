/*
 * ============================================
 *         MAX HEAP - Plug & Play
 * ============================================
 * Max Heap: Parent >= Children (Array-based)
 *
 * Parent of i    : (i - 1) / 2
 * Left child of i : 2*i + 1
 * Right child of i: 2*i + 2
 *
 * HOW TO USE:
 *   1. Copy STRUCT + swap + index helpers
 *   2. Copy heapifyUp and heapifyDown
 *   3. Copy any function you need
 *   4. Initialize: struct MaxHeap heap; initHeap(&heap);
 * ============================================
 */

/* =========== STRUCT (Copy this first) =========== */
#define MAX_SIZE 1000

struct MaxHeap {
    int arr[MAX_SIZE];
    int size;
};

/* =========== UTILITIES (Copy with struct) =========== */
void initHeap(struct MaxHeap* heap) { heap->size = 0; }
void swap(int* a, int* b) { int t = *a; *a = *b; *b = t; }
int parent(int i) { return (i - 1) / 2; }
int leftChild(int i) { return 2 * i + 1; }
int rightChild(int i) { return 2 * i + 2; }

/* =========== heapifyUp (used by insert) =========== */
void heapifyUp(struct MaxHeap* heap, int i) {
    while (i > 0 && heap->arr[parent(i)] < heap->arr[i]) {
        swap(&heap->arr[parent(i)], &heap->arr[i]);
        i = parent(i);
    }
}

/* =========== heapifyDown (used by extractMax, buildHeap) =========== */
void heapifyDown(struct MaxHeap* heap, int i) {
    int largest = i;
    int left = leftChild(i);
    int right = rightChild(i);
    if (left < heap->size && heap->arr[left] > heap->arr[largest])
        largest = left;
    if (right < heap->size && heap->arr[right] > heap->arr[largest])
        largest = right;
    if (largest != i) {
        swap(&heap->arr[i], &heap->arr[largest]);
        heapifyDown(heap, largest);
    }
}

/* =========== insert =========== */
/* REQUIRES: heapifyUp */
void insert(struct MaxHeap* heap, int data) {
    if (heap->size >= MAX_SIZE) { printf("Heap full\n"); return; }
    heap->arr[heap->size] = data;
    heapifyUp(heap, heap->size);
    heap->size++;
}

/* =========== getMax (Peek) =========== */
int getMax(struct MaxHeap* heap) {
    if (heap->size == 0) { printf("Heap empty\n"); return INT_MIN; }
    return heap->arr[0];
}

/* =========== extractMax (Remove root) =========== */
/* REQUIRES: heapifyDown */
int extractMax(struct MaxHeap* heap) {
    if (heap->size == 0) { printf("Heap empty\n"); return INT_MIN; }
    int maxVal = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;
    heapifyDown(heap, 0);
    return maxVal;
}

/* =========== increaseKey =========== */
/* REQUIRES: heapifyUp */
void increaseKey(struct MaxHeap* heap, int i, int newVal) {
    if (newVal < heap->arr[i]) { printf("New value is smaller\n"); return; }
    heap->arr[i] = newVal;
    heapifyUp(heap, i);
}

/* =========== deleteAt (Delete by index) =========== */
/* REQUIRES: increaseKey, extractMax */
/* Needs: #include <limits.h> */
void deleteAt(struct MaxHeap* heap, int i) {
    increaseKey(heap, i, INT_MAX);
    extractMax(heap);
}

/* =========== deleteByValue =========== */
/* REQUIRES: deleteAt */
void deleteByValue(struct MaxHeap* heap, int val) {
    int i;
    for (i = 0; i < heap->size; i++)
        if (heap->arr[i] == val) break;
    if (i == heap->size) { printf("Value %d not found\n", val); return; }
    deleteAt(heap, i);
}

/* =========== search =========== */
int search(struct MaxHeap* heap, int key) {
    for (int i = 0; i < heap->size; i++)
        if (heap->arr[i] == key) return i;
    return -1;
}

/* =========== buildHeap (from array) =========== */
/* REQUIRES: heapifyDown */
void buildHeap(struct MaxHeap* heap, int arr[], int n) {
    for (int i = 0; i < n && i < MAX_SIZE; i++)
        heap->arr[i] = arr[i];
    heap->size = n;
    for (int i = (n / 2) - 1; i >= 0; i--)
        heapifyDown(heap, i);
}

/* =========== isMaxHeap (Check array) =========== */
int isMaxHeap(int arr[], int n) {
    for (int i = 0; i <= (n - 2) / 2; i++) {
        if (2 * i + 1 < n && arr[i] < arr[2 * i + 1]) return 0;
        if (2 * i + 2 < n && arr[i] < arr[2 * i + 2]) return 0;
    }
    return 1;
}

/* =========== heapSortAscending (In-place) =========== */
/* REQUIRES: buildHeap, heapifyDown */
void heapSortAscending(int arr[], int n) {
    struct MaxHeap heap;
    heap.size = n;
    for (int i = 0; i < n; i++) heap.arr[i] = arr[i];
    for (int i = n / 2 - 1; i >= 0; i--) heapifyDown(&heap, i);
    for (int i = n - 1; i > 0; i--) {
        swap(&heap.arr[0], &heap.arr[i]);
        heap.size--;
        heapifyDown(&heap, 0);
    }
    for (int i = 0; i < n; i++) arr[i] = heap.arr[i];
}

/* =========== heapSortDescending =========== */
/* REQUIRES: buildHeap, extractMax */
void heapSortDescending(int arr[], int n) {
    struct MaxHeap heap;
    buildHeap(&heap, arr, n);
    for (int i = 0; i < n; i++)
        arr[i] = extractMax(&heap);
}

/* =========== kthLargest =========== */
/* REQUIRES: buildHeap, extractMax */
int kthLargest(int arr[], int n, int k) {
    struct MaxHeap heap;
    buildHeap(&heap, arr, n);
    int result = -1;
    for (int i = 0; i < k; i++) result = extractMax(&heap);
    return result;
}

/* =========== mergeHeaps =========== */
/* REQUIRES: heapifyDown */
void mergeHeaps(struct MaxHeap* result, struct MaxHeap* h1, struct MaxHeap* h2) {
    initHeap(result);
    for (int i = 0; i < h1->size; i++) result->arr[result->size++] = h1->arr[i];
    for (int i = 0; i < h2->size; i++) result->arr[result->size++] = h2->arr[i];
    for (int i = (result->size / 2) - 1; i >= 0; i--)
        heapifyDown(result, i);
}

/* =========== printHeap =========== */
void printHeap(struct MaxHeap* heap) {
    printf("Heap: ");
    for (int i = 0; i < heap->size; i++) printf("%d ", heap->arr[i]);
    printf("\n");
}

/* =========== printHeapTree =========== */
void printHeapTree(struct MaxHeap* heap) {
    if (heap->size == 0) { printf("Empty\n"); return; }
    int count = 0, levelSize = 1;
    for (int i = 0; i < heap->size; i++) {
        printf("%d  ", heap->arr[i]);
        count++;
        if (count == levelSize) { printf("\n"); levelSize *= 2; count = 0; }
    }
    if (count > 0) printf("\n");
}
