/*
 * ============================================
 *         HASHING - Lab Assignment
 * ============================================
 * 1. Double Hashing Demo (provided)
 * 2. Quadratic Probing - Division Method
 * 3. Quadratic Probing - Multiplication Method
 * 4. Collision Comparison
 *
 * Key Sequence: 63, 50, 25, 79, 67, 24, 89, 44, 75, 38
 * ============================================
 */
#include <stdio.h>
#include <stdlib.h>

#define print printf
#define elif else if
#define input scanf

#define NIL -1

/*
 * ============================================
 *  PART 1: DOUBLE HASHING (Demo from lab sheet)
 * ============================================
 *  Table size: m = 11
 *  h1(k) = k mod 11
 *  h2(k) = 1 + (k mod 7)
 *  h(k, i) = (h1(k) + i * h2(k)) mod m
 */

int doubleHashInsert(int *T, int m, int key) {
    int i = 0, q;
    int h1 = key % 11;
    int h2 = 1 + (key % 7);
    do {
        q = (h1 + i * h2) % m;
        if (i == 0)
            print("h(k,0) = %d\n", q);
        else
            print("Attempt %d: i = %d\nh(k,%d) = (%d + %d * %d) mod %d = %d\n",
                  i + 1, i, i, h1, i, h2, m, q);
        if (T[q] == NIL) {
            if (i == 0)
                print("Slot %d is empty. Place %d at index %d.\n", q, key, q);
            else
                print("Slot %d is empty. Success!\nPlace %d at index %d.\n", q, key, q);
            T[q] = key;
            return q;
        } else
            print("Slot %d is occupied by %d. Collision!\n", q, T[q]);
        i++;
    } while (i != m);
    return NIL;
}

int doubleHashSearch(int *T, int m, int key) {
    int i = 0, q;
    int h1 = key % 11;
    int h2 = 1 + (key % 7);
    do {
        q = (h1 + i * h2) % m;
        if (T[q] == key)
            return q;
        i = i + 1;
    } while (T[q] != NIL && i != m);
    return NIL;
}

void displayTable(int *T, int m) {
    for (int i = 0; i < m; i++) {
        if (T[i] == NIL)
            print("Slot %d: Empty\n", i);
        else
            print("Slot %d: %d\n", i, T[i]);
    }
}

/*
 * ============================================
 *  PART 2: QUADRATIC PROBING - DIVISION METHOD
 * ============================================
 *  Table size: m = 11
 *  h'(k) = k mod m
 *  h(k, i) = (h'(k) + i^2) mod m
 *  (C1 = 0, C2 = 1)
 */

int quadDivInsert(int *T, int m, int key, int *collisions) {
    int i = 0, q;
    int hk = key % m;  // h'(k) = k mod m
    do {
        q = (hk + i * i) % m;
        if (i == 0)
            print("h(k,0) = (%d + 0) mod %d = %d\n", hk, m, q);
        else
            print("Attempt %d: i = %d\nh(k,%d) = (%d + %d^2) mod %d = (%d + %d) mod %d = %d\n",
                  i + 1, i, i, hk, i, m, hk, i * i, m, q);
        if (T[q] == NIL) {
            if (i == 0)
                print("Slot %d is empty. Place %d at index %d.\n", q, key, q);
            else
                print("Slot %d is empty. Success!\nPlace %d at index %d.\n", q, key, q);
            T[q] = key;
            return q;
        } else {
            print("Slot %d is occupied by %d. Collision!\n", q, T[q]);
            (*collisions)++;
        }
        i++;
    } while (i != m);
    print("Hash table overflow! Cannot insert %d\n", key);
    return NIL;
}

int quadDivSearch(int *T, int m, int key) {
    int i = 0, q;
    int hk = key % m;
    do {
        q = (hk + i * i) % m;
        if (T[q] == key)
            return q;
        i++;
    } while (T[q] != NIL && i != m);
    return NIL;
}

/*
 * ============================================
 *  PART 3: QUADRATIC PROBING - MULTIPLICATION METHOD
 * ============================================
 *  Table size: m = 16 (= 2^r, r = 4)
 *  w = 32
 *  A = 2654435769 (odd integer, 2^31 < A < 2^32)
 *
 *  h'(k) = (A * k mod 2^w) >> (w - r)
 *        = (A * k mod 2^32) >> 28
 *
 *  h(k, i) = (h'(k) + i^2) mod m
 */

int multHash(int key) {
    unsigned int A = 2654435769U;  // Knuth's constant
    unsigned int w = 32;
    unsigned int r = 4;            // m = 2^r = 16
    unsigned int product = A * (unsigned int)key;  // automatically mod 2^32
    return (int)(product >> (w - r));               // right-shift by 28
}

int quadMultInsert(int *T, int m, int key, int *collisions) {
    int i = 0, q;
    int hk = multHash(key);  // h'(k) using multiplication method
    do {
        q = (hk + i * i) % m;
        if (i == 0)
            print("h'(%d) = (A*%d mod 2^32) >> 28 = %d\n", key, key, hk);
        if (i == 0)
            print("h(k,0) = (%d + 0) mod %d = %d\n", hk, m, q);
        else
            print("Attempt %d: i = %d\nh(k,%d) = (%d + %d^2) mod %d = (%d + %d) mod %d = %d\n",
                  i + 1, i, i, hk, i, m, hk, i * i, m, q);
        if (T[q] == NIL) {
            if (i == 0)
                print("Slot %d is empty. Place %d at index %d.\n", q, key, q);
            else
                print("Slot %d is empty. Success!\nPlace %d at index %d.\n", q, key, q);
            T[q] = key;
            return q;
        } else {
            print("Slot %d is occupied by %d. Collision!\n", q, T[q]);
            (*collisions)++;
        }
        i++;
    } while (i != m);
    print("Hash table overflow! Cannot insert %d\n", key);
    return NIL;
}

int quadMultSearch(int *T, int m, int key) {
    int i = 0, q;
    int hk = multHash(key);
    do {
        q = (hk + i * i) % m;
        if (T[q] == key)
            return q;
        i++;
    } while (T[q] != NIL && i != m);
    return NIL;
}

/*
 * ============================================
 *              MAIN
 * ============================================
 */
int main() {
    int keys[] = {63, 50, 25, 79, 67, 24, 89, 44, 75, 38};
    int n = 10;
    int result, key;

    // ====================================================
    //  PART 1: DOUBLE HASHING DEMO
    // ====================================================
    print("============================================================\n");
    print("  PART 1: DOUBLE HASHING\n");
    print("  m = 11, h1(k) = k mod 11, h2(k) = 1 + (k mod 7)\n");
    print("  h(k,i) = (h1(k) + i * h2(k)) mod 11\n");
    print("============================================================\n\n");

    int T1[11];
    for (int i = 0; i < 11; i++) T1[i] = NIL;

    for (int i = 0; i < n; i++) {
        print("Key %d: %d\n", i + 1, keys[i]);
        print("Insert key %d\n", keys[i]);
        result = doubleHashInsert(T1, 11, keys[i]);
        if (result == NIL) {
            print("Hash table overflow! Cannot insert %d\n", keys[i]);
            break;
        }
        print("\n");
    }

    print("Hash Table:\n");
    displayTable(T1, 11);

    print("\nEnter key to search: ");
    input("%d", &key);
    result = doubleHashSearch(T1, 11, key);
    if (result == NIL)
        print("Key %d not found\n", key);
    else
        print("Key %d: found at slot %d\n", key, result);

    // ====================================================
    //  PART 2: QUADRATIC PROBING - DIVISION METHOD
    // ====================================================
    print("\n\n============================================================\n");
    print("  PART 2: QUADRATIC PROBING - DIVISION METHOD\n");
    print("  m = 11, h'(k) = k mod 11\n");
    print("  h(k,i) = (h'(k) + i^2) mod 11\n");
    print("============================================================\n\n");

    int T2[11];
    for (int i = 0; i < 11; i++) T2[i] = NIL;
    int divCollisions[10] = {0}; // collisions per key

    for (int i = 0; i < n; i++) {
        print("Key %d: %d\n", i + 1, keys[i]);
        print("Insert key %d\n", keys[i]);
        divCollisions[i] = 0;
        result = quadDivInsert(T2, 11, keys[i], &divCollisions[i]);
        if (result == NIL) {
            print("Hash table overflow! Cannot insert %d\n", keys[i]);
            break;
        }
        print("\n");
    }

    print("Hash Table:\n");
    displayTable(T2, 11);

    print("\nEnter key to search: ");
    input("%d", &key);
    result = quadDivSearch(T2, 11, key);
    if (result == NIL)
        print("Key %d not found\n", key);
    else
        print("Key %d: found at slot %d\n", key, result);

    // ====================================================
    //  PART 3: QUADRATIC PROBING - MULTIPLICATION METHOD
    // ====================================================
    print("\n\n============================================================\n");
    print("  PART 3: QUADRATIC PROBING - MULTIPLICATION METHOD\n");
    print("  m = 16, w = 32, A = 2654435769\n");
    print("  h'(k) = (A*k mod 2^32) >> 28\n");
    print("  h(k,i) = (h'(k) + i^2) mod 16\n");
    print("============================================================\n\n");

    int T3[16];
    for (int i = 0; i < 16; i++) T3[i] = NIL;
    int multCollisions[10] = {0}; // collisions per key

    for (int i = 0; i < n; i++) {
        print("Key %d: %d\n", i + 1, keys[i]);
        print("Insert key %d\n", keys[i]);
        multCollisions[i] = 0;
        result = quadMultInsert(T3, 16, keys[i], &multCollisions[i]);
        if (result == NIL) {
            print("Hash table overflow! Cannot insert %d\n", keys[i]);
            break;
        }
        print("\n");
    }

    print("Hash Table:\n");
    displayTable(T3, 16);

    print("\nEnter key to search: ");
    input("%d", &key);
    result = quadMultSearch(T3, 16, key);
    if (result == NIL)
        print("Key %d not found\n", key);
    else
        print("Key %d: found at slot %d\n", key, result);

    // ====================================================
    //  PART 4: COLLISION COMPARISON TABLE
    // ====================================================
    print("\n\n============================================================\n");
    print("  COLLISION COMPARISON TABLE\n");
    print("============================================================\n\n");

    int totalDiv = 0, totalMult = 0;

    print("+--------+-----------+---------------------------+-------------------------------+\n");
    print("|  Key   | h'(k) Div | Collisions (Division)     | Collisions (Multiplication)   |\n");
    print("+--------+-----------+---------------------------+-------------------------------+\n");
    for (int i = 0; i < n; i++) {
        int hDiv = keys[i] % 11;
        int hMult = multHash(keys[i]);
        print("| %5d  |    %2d     |           %d               |              %d                |\n",
              keys[i], hDiv, divCollisions[i], multCollisions[i]);
        totalDiv += divCollisions[i];
        totalMult += multCollisions[i];
    }
    print("+--------+-----------+---------------------------+-------------------------------+\n");
    print("| TOTAL  |           |           %d               |              %d                |\n",
          totalDiv, totalMult);
    print("+--------+-----------+---------------------------+-------------------------------+\n");

    // ---- Conclusion ----
    print("\n--- CONCLUSION ---\n");
    print("Division Method:       Total Collisions = %d\n", totalDiv);
    print("Multiplication Method: Total Collisions = %d\n", totalMult);
    if (totalMult < totalDiv)
        print("\nThe MULTIPLICATION method is better for this key set.\n"
              "It distributes keys more uniformly because the multiplication hash\n"
              "function uses all bits of the key (via A*k and bit-shifting),\n"
              "whereas division method only uses the remainder, making it\n"
              "sensitive to patterns in key values (e.g., keys with same mod).\n");
    elif (totalDiv < totalMult)
        print("\nThe DIVISION method is better for this key set.\n"
              "Fewer collisions occurred, likely due to the key distribution\n"
              "being well-suited for modular arithmetic with m=11 (a prime).\n");
    else
        print("\nBoth methods produced equal collisions for this key set.\n");

    return 0;
}
