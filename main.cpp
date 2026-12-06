#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

class Node {
public:
    string key;
    string value;
    Node* next;
    Node(string k, string val) : key(k), value(val), next(NULL) {}
};

class HashTable {
    int size;
    Node** table; // Dynamic array of Node pointers

public:
    HashTable(int size) {
        this->size = size;
        table = new Node*[size];
        for (int i = 0; i < size; i++) {
            table[i] = NULL;
        }
    }

    // Key ====> HashFunction ====> index
    int hashFunction(string key) const {
        unsigned long int hashValue = 0;
        for (size_t i = 0; i < key.length(); i++) {
            hashValue = hashValue * 31 + key[i];
        }
        return hashValue % size;
    }

    void insert(string key, string value) {
        int index = hashFunction(key);

        Node* current = table[index];
        while (current != NULL) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next;
        }


        Node* newNode = new Node(key, value);
        newNode->next = table[index];
        table[index] = newNode;
    }

    string search(string key) {
        int index = hashFunction(key);
        Node* current = table[index];
        while (current != NULL) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        return "Key Not found";
    }

    // update - insert in dic
    string& operator[](const string& key) {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != NULL) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }

        Node* newNode = new Node(key, "");
        newNode->next = table[index];
        table[index] = newNode;
        return newNode->value;
    }

    // Read
    string operator[](const string& key) const {
        int index = hashFunction(key);
        Node* current = table[index];
        while (current != NULL) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
        throw out_of_range("Key not found: " + key);
    }

    void display() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            cout << "index " << i << " : ";
            while (current != NULL) {
                cout << current->key << ":" << current->value << "  ,  ";
                current = current->next;
            }
            cout << endl;
        }
    }

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

private:

    HashTable(const HashTable&);
    HashTable& operator=(const HashTable&);
};

int main() {
    HashTable dict(10);

    //hashfunc
    cout << "abc -> " << dict.hashFunction("nbc") << endl; // 4
    cout << "cab -> " << dict.hashFunction("cab") << endl; // 4
    cout << "bac -> " << dict.hashFunction("bac") << endl; // 4
    cout << "aaa -> " << dict.hashFunction("aaa") << endl; // 1

    //insert
    dict.insert("name", "ola");
    dict.insert("nbc", "selim");
    dict.insert("bac", "mmmm");
    dict.insert("age", "22");
    dict.display();

    //search
    cout << "\n\nname = " << dict.search("name") << endl;   // ola
    cout << "abc  = " << dict.search("abc") << endl;    // Key Not found
    cout << "bac  = " << dict.search("bac") << endl;    // mmmm
    cout << "xyz  = " << dict.search("xyz") << endl;    // Key Not found

    // update bel insert
    dict.insert("age", "60");
    cout << "\nage = " << dict.search("age") << endl;     // 60

    // (write w read)
    dict["city"] = "Cairo";
    dict["abc"] = "nour";
    cout << "city = " << dict["city"] << endl;          // Cairo
    cout << "abc  = " << dict["abc"] << endl;           // nour

    //read
    const HashTable& ref = dict;
    cout << "\n\nname = " << ref["name"] << endl;           // ola
    try {
        cout << ref["zzz"] << endl;
    } catch (const out_of_range& e) {
        cout << "Error: " << e.what() << endl;          // Key not found: zzz
    }

    //final display
    dict.display();

    return 0;
}
