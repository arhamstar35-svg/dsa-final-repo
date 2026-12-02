#include <iostream>
using namespace std;

class HashTableEntry {
public:
    int key;
    int value;

    HashTableEntry(int k, int v) {
        key = k;
        value = v;
    }
};

class HashMapTable {
private:
    static const int TABLE_SIZE = 10;
    HashTableEntry** table;

public:
    HashMapTable() {
        table = new HashTableEntry*[TABLE_SIZE]();
    }

    int HashFunc(int k) {
        return k % TABLE_SIZE;
    }

    void Insert(int k, int v) {
        int hash = HashFunc(k);

        while (table[hash] != NULL && table[hash]->key != k) {
            hash = (hash + 1) % TABLE_SIZE;
        }

        if (table[hash] != NULL) {
            delete table[hash];
        }

        table[hash] = new HashTableEntry(k, v);
    }

    int SearchKey(int k) {
        int hash = HashFunc(k);

        while (table[hash] != NULL && table[hash]->key != k) {
            hash = (hash + 1) % TABLE_SIZE;
        }

        if (table[hash] == NULL) {
            return -1;
        }
        else {
            return table[hash]->value;
        }
    }

    void Remove(int k) {
        int hash = HashFunc(k);

        while (table[hash] != NULL) {
            if (table[hash]->key == k) {
                delete table[hash];
                table[hash] = NULL;
                return;
            }

            hash = (hash + 1) % TABLE_SIZE;
        }
    }

    void PrintTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i] != NULL) {
                cout << "Index " << i << ": Key=" << table[i]->key
                     << ", Value=" << table[i]->value << endl;
            }
            else {
                cout << "Index " << i << ": Empty" << endl;
            }
        }
    }

    ~HashMapTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (table[i] != NULL) {
                delete table[i];
            }
        }

        delete[] table;
    }
};

int main() {
    HashMapTable hashTable;

    hashTable.Insert(0, 10);
    hashTable.Insert(2, 20);
    hashTable.Insert(11, 30);

    cout << "Hash Table After Insertions:" << endl;
    hashTable.PrintTable();

    int value = hashTable.SearchKey(2);

    if (value != -1) {
        cout << "Value for key 2: " << value << endl;
    }
    else {
        cout << "Key 2 not found." << endl;
    }

    hashTable.Remove(2);

    cout << "Hash Table After Removal:" << endl;
    hashTable.PrintTable();

    return 0;
}
