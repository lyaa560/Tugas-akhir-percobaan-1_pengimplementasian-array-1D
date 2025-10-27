#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10; 

enum SlotState { EMPTY, OCCUPIED, DELETED };

struct Mahasiswa {
    int nim;
    string nama;
    SlotState state;
};

int hashFunction(int nim) {
    return (nim % SIZE + SIZE) % SIZE;
}

void initTable(Mahasiswa table[]) {
    for (int i = 0; i < SIZE; ++i) {
        table[i].state = EMPTY;
    }
}

bool insert(Mahasiswa table[], int nim, string nama) {
    int idx = hashFunction(nim);
    int firstDeleted = -1;

    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;

        if (table[i].state == OCCUPIED && table[i].nim == nim) {
            table[i].nama = nama;
            cout << "Data mahasiswa dengan NIM " << nim << " diperbarui menjadi " << nama << endl;
            return true;
        }

        if (table[i].state == DELETED && firstDeleted == -1) {
            firstDeleted = i;
        }

        if (table[i].state == EMPTY) {
            if (firstDeleted != -1) i = firstDeleted;
            table[i].nim = nim;
            table[i].nama = nama;
            table[i].state = OCCUPIED;
            cout << "Data mahasiswa " << nama << " (NIM: " << nim << ") disimpan di indeks " << i << endl;
            return true;
        }
    }

    if (firstDeleted != -1) {
        table[firstDeleted].nim = nim;
        table[firstDeleted].nama = nama;
        table[firstDeleted].state = OCCUPIED;
        return true;
    }

    cout << "Tabel penuh! Tidak dapat menambahkan data mahasiswa baru.\n";
    return false;
}

Mahasiswa* search(Mahasiswa table[], int nim) {
    int idx = hashFunction(nim);

    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;

        if (table[i].state == EMPTY) return nullptr;
        if (table[i].state == OCCUPIED && table[i].nim == nim)
            return &table[i];
    }
    return nullptr;
}

bool removeMahasiswa(Mahasiswa table[], int nim) {
    Mahasiswa* m = search(table, nim);
    if (!m) {
        cout << "Data mahasiswa dengan NIM " << nim << " tidak ditemukan.\n";
        return false;
    }
    m->state = DELETED;
    cout << "Data mahasiswa dengan NIM " << nim << " berhasil dihapus.\n";
    return true;
}

void display(Mahasiswa table[]) {
    cout << "\nIsi Hash Table Data Mahasiswa (Open Addressing, Linear Probing):\n";
    for (int i = 0; i < SIZE; ++i) {
        cout << i << ": ";
        if (table[i].state == EMPTY) cout << "EMPTY\n";
        else if (table[i].state == DELETED) cout << "DELETED\n";
        else cout << "(" << table[i].nim << ", " << table[i].nama << ")\n";
    }
}

int main() {
    Mahasiswa table[SIZE];
    initTable(table);

    insert(table, 2315061076, "Alyaa Zahra");
    insert(table, 2315061016, "Nabila Putri");
    insert(table, 2315061056, "Erlin Sari");
    insert(table, 2315061036, "Tri Septiani");
    insert(table, 2315061077, "Zahra Aulia");

    display(table);

    cout << endl;
    Mahasiswa* hasil = search(table, 2315061016);
    if (hasil)
        cout << "Mahasiswa ditemukan: " << hasil->nama << " (NIM: " << hasil->nim << ")\n";
    else
        cout << "Mahasiswa dengan NIM 2315061016 tidak ditemukan.\n";

    cout << endl;
    removeMahasiswa(table, 2315061016);

    cout << "\nSetelah penghapusan:\n";
    display(table);

    return 0;
}