#include <iostream>
using namespace std;

class HashTableEntry {
public:
    int key;
    int value;
    HashTableEntry* next;

    HashTableEntry(int k, int v) {
        key = k;
        value = v;
        next = NULL;
    }
};

class HashMapTable {
private:
    static const int INITIAL_TABLE_SIZE = 10;
    int TABLE_SIZE;
    HashTableEntry** table;
    int elementsCount;

public:
    HashMapTable() : TABLE_SIZE(INITIAL_TABLE_SIZE), elementsCount(0) {
        table = new HashTableEntry*[TABLE_SIZE]();
    }

    int HashFunc(int k) {
        return k % TABLE_SIZE;
    }

    double LoadFactor() const {
        return 1.0 * elementsCount / TABLE_SIZE;
    }

    void ResizeTable(int newSize) {
        HashTableEntry** newTable = new HashTableEntry*[newSize]();

        for (int i = 0; i < TABLE_SIZE; i++) {
            HashTableEntry* current = table[i];

            while (current != NULL) {
                int newHash = current->key % newSize;
                HashTableEntry* next = current->next;

                current->next = newTable[newHash];
                newTable[newHash] = current;

                current = next;
            }
        }

        delete[] table;
        table = newTable;
        TABLE_SIZE = newSize;
    }

    void Insert(int k, int v) {
        int hash = HashFunc(k);
        HashTableEntry* newEntry = new HashTableEntry(k, v);

        if (table[hash] == NULL) {
            table[hash] = newEntry;
        }
        else {
            HashTableEntry* current = table[hash];

            while (current->next != NULL) {
                current = current->next;
            }

            current->next = newEntry;
        }

        elementsCount++;

        if (LoadFactor() > 0.7) {
            int newSize = TABLE_SIZE * 2;
            ResizeTable(newSize);
        }
    }

    int SearchKey(int k) {
        int hash = HashFunc(k);

        HashTableEntry* current = table[hash];

        while (current != NULL) {
            if (current->key == k) {
                return current->value;
            }

            current = current->next;
        }

        return -1;
    }

    void Remove(int k) {
        int hash = HashFunc(k);

        HashTableEntry* current = table[hash];
        HashTableEntry* prev = NULL;

        while (current != NULL && current->key != k) {
            prev = current;
            current = current->next;
        }

        if (current != NULL) {
            if (prev != NULL) {
                prev->next = current->next;
            }
            else {
                table[hash] = current->next;
            }

            delete current;
            elementsCount--;
        }
    }

    void PrintTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";

            HashTableEntry* current = table[i];

            while (current != NULL) {
                cout << "Key=" << current->key << ", Value=" << current->value << " -> ";
                current = current->next;
            }

            cout << "Null" << endl;
        }
    }

    ~HashMapTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashTableEntry* current = table[i];

            while (current != NULL) {
                HashTableEntry* next = current->next;
                delete current;
                current = next;
            }

            table[i] = NULL;
        }

        delete[] table;
    }
};

int main() {
    HashMapTable hashTable;

    hashTable.Insert(0, 10);
    hashTable.Insert(10, 20);
    hashTable.Insert(20, 40);
    hashTable.Insert(29, 30);

    cout << "Hash Table After Insertions:" << endl;
    hashTable.PrintTable();

    int value = hashTable.SearchKey(20);

    if (value != -1) {
        cout << "Value for searched key is: " << value << endl;
    }
    else {
        cout << "Key not found." << endl;
    }

    return 0;
}
