#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

// ============================================================================
// PROBLEM 1: FIND MOST FREQUENT ELEMENT
// ============================================================================
// Input: [1, 2, 2, 3, 3, 3, 4]
// Output: 3 (appears 3 times)
// Time Complexity: O(N)
// Space Complexity: O(N)

#define HASH_SIZE 10007

typedef struct {
    int key;
    int count;
    bool used;
} HashEntry;

typedef struct {
    HashEntry entries[HASH_SIZE];
    int size;
} HashTable;

/**
 * Hash function using modulo
 */
int hashFunction(int key) {
    return ((key % HASH_SIZE) + HASH_SIZE) % HASH_SIZE;
}

/**
 * Insert or update key-value pair in hash table
 */
void hashTableInsert(HashTable* ht, int key) {
    int index = hashFunction(key);
    int attempts = 0;
    
    // Linear probing for collision resolution
    while (attempts < HASH_SIZE) {
        if (!ht->entries[index].used) {
            ht->entries[index].key = key;
            ht->entries[index].count = 1;
            ht->entries[index].used = true;
            return;
        } else if (ht->entries[index].key == key) {
            ht->entries[index].count++;
            return;
        }
        index = (index + 1) % HASH_SIZE;
        attempts++;
    }
}

/**
 * Search for key in hash table
 */
int hashTableSearch(HashTable* ht, int key) {
    int index = hashFunction(key);
    int attempts = 0;
    
    while (attempts < HASH_SIZE) {
        if (!ht->entries[index].used) {
            return -1; // Not found
        } else if (ht->entries[index].key == key) {
            return ht->entries[index].count;
        }
        index = (index + 1) % HASH_SIZE;
        attempts++;
    }
    return -1;
}

/**
 * SOLUTION 1: Find most frequent element
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */
int findMostFrequent(int* arr, int n) {
    if (n == 0) return INT_MIN;
    
    HashTable ht;
    memset(&ht.entries, 0, sizeof(ht.entries));
    ht.size = 0;
    
    // Count frequency of each element
    for (int i = 0; i < n; i++) {
        hashTableInsert(&ht, arr[i]);
    }
    
    // Find element with maximum frequency
    int maxCount = 0;
    int mostFrequent = INT_MIN;
    
    for (int i = 0; i < HASH_SIZE; i++) {
        if (ht.entries[i].used && ht.entries[i].count > maxCount) {
            maxCount = ht.entries[i].count;
            mostFrequent = ht.entries[i].key;
        }
    }
    
    return mostFrequent;
}

// ============================================================================
// PROBLEM 2: COUNT PAIRS WITH DIFFERENCE EQUAL TO K
// ============================================================================
// Input: [1, 7, 5, 9, 2, 12, 3], k = 2
// Output: 4 (pairs: (1,3), (3,5), (5,7), (7,9))
// Time Complexity: O(N)
// Space Complexity: O(N)

typedef struct {
    int key;
    bool exists;
} NumberSet;

typedef struct {
    NumberSet entries[HASH_SIZE];
} HashSet;

/**
 * Insert element into hash set
 */
void hashSetInsert(HashSet* hs, int key) {
    int index = hashFunction(key);
    int attempts = 0;
    
    while (attempts < HASH_SIZE) {
        if (!hs->entries[index].exists) {
            hs->entries[index].key = key;
            hs->entries[index].exists = true;
            return;
        } else if (hs->entries[index].key == key) {
            return; // Already exists
        }
        index = (index + 1) % HASH_SIZE;
        attempts++;
    }
}

/**
 * Check if element exists in hash set
 */
bool hashSetContains(HashSet* hs, int key) {
    int index = hashFunction(key);
    int attempts = 0;
    
    while (attempts < HASH_SIZE) {
        if (!hs->entries[index].exists) {
            return false;
        } else if (hs->entries[index].key == key) {
            return true;
        }
        index = (index + 1) % HASH_SIZE;
        attempts++;
    }
    return false;
}

/**
 * SOLUTION 2: Count pairs with difference equal to k
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */
int countPairsWithDifference(int* arr, int n, int k) {
    if (n == 0 || k < 0) return 0;
    
    HashSet hs;
    memset(&hs.entries, 0, sizeof(hs.entries));
    
    // Insert all elements into hash set
    for (int i = 0; i < n; i++) {
        hashSetInsert(&hs, arr[i]);
    }
    
    int count = 0;
    HashSet visited;
    memset(&visited.entries, 0, sizeof(visited.entries));
    
    // For each element, check if (element + k) exists
    for (int i = 0; i < n; i++) {
        int current = arr[i];
        int complement = current + k;
        
        // Check if complement exists and we haven't counted this pair
        if (hashSetContains(&hs, complement) && !hashSetContains(&visited, current)) {
            count++;
            hashSetInsert(&visited, current);
            hashSetInsert(&visited, complement);
        }
    }
    
    return count;
}

// ============================================================================
// PROBLEM 3: TWO SUM - FIND INDICES OF TWO ELEMENTS THAT SUM TO TARGET
// ============================================================================
// Input: [2, 7, 11, 15], target = 9
// Output: [0, 1] (2 + 7 = 9)
// Time Complexity: O(N)
// Space Complexity: O(N)

typedef struct {
    int value;
    int index;
    bool exists;
} IndexedEntry;

typedef struct {
    IndexedEntry entries[HASH_SIZE];
} IndexHashTable;

/**
 * Insert value with index into hash table
 */
void indexHashTableInsert(IndexHashTable* iht, int value, int index) {
    int hashIdx = hashFunction(value);
    int attempts = 0;
    
    while (attempts < HASH_SIZE) {
        if (!iht->entries[hashIdx].exists) {
            iht->entries[hashIdx].value = value;
            iht->entries[hashIdx].index = index;
            iht->entries[hashIdx].exists = true;
            return;
        } else if (iht->entries[hashIdx].value == value) {
            iht->entries[hashIdx].index = index; // Update with latest index
            return;
        }
        hashIdx = (hashIdx + 1) % HASH_SIZE;
        attempts++;
    }
}

/**
 * Search for value in hash table and return its index
 */
int indexHashTableSearch(IndexHashTable* iht, int value) {
    int hashIdx = hashFunction(value);
    int attempts = 0;
    
    while (attempts < HASH_SIZE) {
        if (!iht->entries[hashIdx].exists) {
            return -1;
        } else if (iht->entries[hashIdx].value == value) {
            return iht->entries[hashIdx].index;
        }
        hashIdx = (hashIdx + 1) % HASH_SIZE;
        attempts++;
    }
    return -1;
}

/**
 * SOLUTION 3: Two Sum - Find indices
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */
void twoSum(int* arr, int n, int target, int* result) {
    result[0] = -1;
    result[1] = -1;
    
    IndexHashTable iht;
    memset(&iht.entries, 0, sizeof(iht.entries));
    
    // For each element, check if (target - element) exists
    for (int i = 0; i < n; i++) {
        int complement = target - arr[i];
        int complementIndex = indexHashTableSearch(&iht, complement);
        
        if (complementIndex != -1) {
            result[0] = complementIndex;
            result[1] = i;
            return;
        }
        
        // Add current element to hash table
        indexHashTableInsert(&iht, arr[i], i);
    }
}

// ============================================================================
// TEST MAIN
// ============================================================================

int main() {
    printf("=== PROBLEM 1: FIND MOST FREQUENT ELEMENT ===\n\n");
    {
        int arr[] = {1, 2, 2, 3, 3, 3, 4};
        int n = sizeof(arr) / sizeof(arr[0]);
        
        printf("Input: [");
        for (int i = 0; i < n; i++) {
            printf("%d", arr[i]);
            if (i < n - 1) printf(", ");
        }
        printf("]\n");
        
        int result = findMostFrequent(arr, n);
        printf("Output: %d\n", result);
        printf("Expected: 3\n\n");
        
        printf("Time Complexity: O(N) - single pass to count + single pass to find max\n");
        printf("Space Complexity: O(N) - hash table stores unique elements\n\n");
    }
    
    printf("=== PROBLEM 2: COUNT PAIRS WITH DIFFERENCE EQUAL TO K ===\n\n");
    {
        int arr[] = {1, 7, 5, 9, 2, 12, 3};
        int n = sizeof(arr) / sizeof(arr[0]);
        int k = 2;
        
        printf("Input: [");
        for (int i = 0; i < n; i++) {
            printf("%d", arr[i]);
            if (i < n - 1) printf(", ");
        }
        printf("], k = %d\n", k);
        
        int result = countPairsWithDifference(arr, n, k);
        printf("Output: %d\n", result);
        printf("Expected: 4\n");
        printf("Valid pairs: (1,3), (3,5), (5,7), (7,9)\n\n");
        
        printf("Time Complexity: O(N) - insert all elements + check each element\n");
        printf("Space Complexity: O(N) - hash set stores unique elements\n\n");
    }
    
    printf("=== PROBLEM 3: TWO SUM ===\n\n");
    {
        int arr[] = {2, 7, 11, 15};
        int n = sizeof(arr) / sizeof(arr[0]);
        int target = 9;
        
        printf("Input: [");
        for (int i = 0; i < n; i++) {
            printf("%d", arr[i]);
            if (i < n - 1) printf(", ");
        }
        printf("], target = %d\n", target);
        
        int result[2];
        twoSum(arr, n, target, result);
        printf("Output: [%d, %d]\n", result[0], result[1]);
        printf("Expected: [0, 1]\n");
        printf("Explanation: arr[0] + arr[1] = %d + %d = %d\n\n", 
               arr[result[0]], arr[result[1]], arr[result[0]] + arr[result[1]]);
        
        printf("Time Complexity: O(N) - single pass through array\n");
        printf("Space Complexity: O(N) - hash table stores elements with indices\n\n");
    }
    
    return 0;
}