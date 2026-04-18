/*
 * ============================================
 *        BST - Plug & Play
 * ============================================
 * HOW TO USE:
 *   1. Copy the STRUCT section first
 *   2. Copy createNode()
 *   3. Copy any function you need
 *   4. Check REQUIRES tag for dependencies
 *   5. Initialize: struct Node* root = NULL;
 * ============================================
 */

/* =========== STRUCT (Copy this first) =========== */
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

/* =========== createNode =========== */
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

/* =========== insert (Iterative) =========== */
/* REQUIRES: createNode */
struct Node* insert(struct Node* root, int data) {
    struct Node* newNode = createNode(data);
    if (root == NULL) return newNode;
    struct Node* parent = NULL;
    struct Node* curr = root;
    while (curr != NULL) {
        parent = curr;
        if (data < curr->data) curr = curr->left;
        else if (data > curr->data) curr = curr->right;
        else { free(newNode); return root; }
    }
    if (data < parent->data) parent->left = newNode;
    else parent->right = newNode;
    return root;
}

/* =========== insertRecursive =========== */
/* REQUIRES: createNode */
struct Node* insertRecursive(struct Node* root, int data) {
    if (root == NULL) return createNode(data);
    if (data < root->data)
        root->left = insertRecursive(root->left, data);
    else if (data > root->data)
        root->right = insertRecursive(root->right, data);
    return root;
}

/* =========== search (Iterative) =========== */
struct Node* search(struct Node* root, int key) {
    while (root != NULL) {
        if (key == root->data) return root;
        else if (key < root->data) root = root->left;
        else root = root->right;
    }
    return NULL;
}

/* =========== searchRecursive =========== */
struct Node* searchRecursive(struct Node* root, int key) {
    if (root == NULL || root->data == key) return root;
    if (key < root->data) return searchRecursive(root->left, key);
    return searchRecursive(root->right, key);
}

/* =========== findMin =========== */
struct Node* findMin(struct Node* root) {
    if (root == NULL) return NULL;
    while (root->left != NULL) root = root->left;
    return root;
}

/* =========== findMax =========== */
struct Node* findMax(struct Node* root) {
    if (root == NULL) return NULL;
    while (root->right != NULL) root = root->right;
    return root;
}

/* =========== deleteNode =========== */
/* REQUIRES: findMin */
struct Node* deleteNode(struct Node* root, int key) {
    if (root == NULL) return NULL;
    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else {
        // Case 1: Leaf
        if (root->left == NULL && root->right == NULL) { free(root); return NULL; }
        // Case 2: One child
        if (root->left == NULL) { struct Node* t = root->right; free(root); return t; }
        if (root->right == NULL) { struct Node* t = root->left; free(root); return t; }
        // Case 3: Two children -> inorder successor
        struct Node* successor = findMin(root->right);
        root->data = successor->data;
        root->right = deleteNode(root->right, successor->data);
    }
    return root;
}

/* =========== inorder (Left, Root, Right) -> SORTED =========== */
void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

/* =========== preorder (Root, Left, Right) =========== */
void preorder(struct Node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

/* =========== postorder (Left, Right, Root) =========== */
void postorder(struct Node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

/* =========== levelOrder (BFS) =========== */
void levelOrder(struct Node* root) {
    if (root == NULL) return;
    struct Node* queue[1000];
    int front = 0, rear = 0;
    queue[rear++] = root;
    while (front < rear) {
        struct Node* curr = queue[front++];
        printf("%d ", curr->data);
        if (curr->left) queue[rear++] = curr->left;
        if (curr->right) queue[rear++] = curr->right;
    }
}

/* =========== dfs (Depth First Search - Recursive) =========== */
// Note: Same as preorder traversal
void dfs(struct Node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    dfs(root->left);
    dfs(root->right);
}

/* =========== dfsIterative (Depth First Search) =========== */
void dfsIterative(struct Node* root) {
    if (root == NULL) return;
    struct Node* stack[1000];
    int top = -1;
    stack[++top] = root;
    while (top >= 0) {
        struct Node* curr = stack[top--];
        printf("%d ", curr->data);
        // Push right first so left is processed first
        if (curr->right) stack[++top] = curr->right;
        if (curr->left) stack[++top] = curr->left;
    }
}

/* =========== height =========== */
int height(struct Node* root) {
    if (root == NULL) return -1;
    int lh = height(root->left);
    int rh = height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

/* =========== printCurrentLevel (Helper for Recursive BFS) =========== */
void printCurrentLevel(struct Node* root, int level) {
    if (root == NULL) return;
    if (level == 0) printf("%d ", root->data);
    else if (level > 0) {
        printCurrentLevel(root->left, level - 1);
        printCurrentLevel(root->right, level - 1);
    }
}

/* =========== levelOrderRecursive (Recursive BFS) =========== */
/* REQUIRES: height, printCurrentLevel */
void levelOrderRecursive(struct Node* root) {
    int h = height(root);
    for (int i = 0; i <= h; i++) {
        printCurrentLevel(root, i);
    }
}

/* =========== countNodes =========== */
int countNodes(struct Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

/* =========== countLeaves =========== */
int countLeaves(struct Node* root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

/* =========== countInternal =========== */
int countInternal(struct Node* root) {
    if (root == NULL || (root->left == NULL && root->right == NULL)) return 0;
    return 1 + countInternal(root->left) + countInternal(root->right);
}

/* =========== isBST (Validate) =========== */
/* Needs: #include <limits.h> */
int isBSTHelper(struct Node* root, int minVal, int maxVal) {
    if (root == NULL) return 1;
    if (root->data <= minVal || root->data >= maxVal) return 0;
    return isBSTHelper(root->left, minVal, root->data) &&
           isBSTHelper(root->right, root->data, maxVal);
}
int isBST(struct Node* root) {
    return isBSTHelper(root, INT_MIN, INT_MAX);
}

/* =========== inorderSuccessor =========== */
/* REQUIRES: findMin */
struct Node* inorderSuccessor(struct Node* root, struct Node* node) {
    if (node->right != NULL) return findMin(node->right);
    struct Node* successor = NULL;
    while (root != NULL) {
        if (node->data < root->data) { successor = root; root = root->left; }
        else if (node->data > root->data) root = root->right;
        else break;
    }
    return successor;
}

/* =========== inorderPredecessor =========== */
/* REQUIRES: findMax */
struct Node* inorderPredecessor(struct Node* root, struct Node* node) {
    if (node->left != NULL) return findMax(node->left);
    struct Node* predecessor = NULL;
    while (root != NULL) {
        if (node->data > root->data) { predecessor = root; root = root->right; }
        else if (node->data < root->data) root = root->left;
        else break;
    }
    return predecessor;
}

/* =========== lca (Lowest Common Ancestor) =========== */
struct Node* lca(struct Node* root, int n1, int n2) {
    if (root == NULL) return NULL;
    if (n1 < root->data && n2 < root->data) return lca(root->left, n1, n2);
    if (n1 > root->data && n2 > root->data) return lca(root->right, n1, n2);
    return root;
}

/* =========== isBalanced =========== */
/* REQUIRES: height */
int isBalanced(struct Node* root) {
    if (root == NULL) return 1;
    int lh = height(root->left);
    int rh = height(root->right);
    if (abs(lh - rh) > 1) return 0;
    return isBalanced(root->left) && isBalanced(root->right);
}

/* =========== mirror (Invert Tree) =========== */
struct Node* mirror(struct Node* root) {
    if (root == NULL) return NULL;
    struct Node* temp = root->left;
    root->left = mirror(root->right);
    root->right = mirror(temp);
    return root;
}

/* =========== areIdentical =========== */
int areIdentical(struct Node* a, struct Node* b) {
    if (a == NULL && b == NULL) return 1;
    if (a == NULL || b == NULL) return 0;
    return (a->data == b->data) &&
           areIdentical(a->left, b->left) &&
           areIdentical(a->right, b->right);
}

/* =========== diameter =========== */
/* REQUIRES: height */
int diameter(struct Node* root) {
    if (root == NULL) return 0;
    int lh = height(root->left);
    int rh = height(root->right);
    int ld = diameter(root->left);
    int rd = diameter(root->right);
    int throughRoot = lh + rh + 2;
    int maxChild = ld > rd ? ld : rd;
    return throughRoot > maxChild ? throughRoot : maxChild;
}

/* =========== printPath (root to node) =========== */
int printPath(struct Node* root, int key) {
    if (root == NULL) return 0;
    printf("%d ", root->data);
    if (root->data == key) return 1;
    if ((key < root->data && printPath(root->left, key)) ||
        (key > root->data && printPath(root->right, key)))
        return 1;
    return 0;
}

/* =========== kthSmallest =========== */
int kthSmallestHelper(struct Node* root, int* k) {
    if (root == NULL) return -1;
    int left = kthSmallestHelper(root->left, k);
    if (left != -1) return left;
    (*k)--;
    if (*k == 0) return root->data;
    return kthSmallestHelper(root->right, k);
}
int kthSmallest(struct Node* root, int k) {
    return kthSmallestHelper(root, &k);
}

/* =========== bstToArray (fills sorted array) =========== */
void bstToArray(struct Node* root, int arr[], int* index) {
    if (root == NULL) return;
    bstToArray(root->left, arr, index);
    arr[(*index)++] = root->data;
    bstToArray(root->right, arr, index);
}

/* =========== sortedArrayToBST =========== */
/* REQUIRES: createNode */
struct Node* sortedArrayToBST(int arr[], int start, int end) {
    if (start > end) return NULL;
    int mid = (start + end) / 2;
    struct Node* root = createNode(arr[mid]);
    root->left = sortedArrayToBST(arr, start, mid - 1);
    root->right = sortedArrayToBST(arr, mid + 1, end);
    return root;
}

/* =========== printTree (Visual, sideways) =========== */
void printTree(struct Node* root, int space) {
    if (root == NULL) return;
    space += 5;
    printTree(root->right, space);
    printf("\n");
    for (int i = 5; i < space; i++) printf(" ");
    printf("%d\n", root->data);
    printTree(root->left, space);
}

/* =========== freeTree =========== */
void freeTree(struct Node* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}
