#include <iostream>
using namespace std;

struct Node {
    int nilai;
    Node* left;
    Node* right;
    Node(int n) : nilai(n), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int nilai) {
    if (!root) return new Node(nilai);
    if (nilai < root->nilai)
        root->left = insertNode(root->left, nilai);
    else if (nilai > root->nilai)
        root->right = insertNode(root->right, nilai);
    return root;
}

bool searchNode(Node* root, int nilai) {
    if (!root) return false;
    if (root->nilai == nilai) return true;
    else if (nilai < root->nilai)
        return searchNode(root->left, nilai);
    else
        return searchNode(root->right, nilai);
}

Node* findMin(Node* root) {
    while (root && root->left)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int nilai) {
    if (!root) return root;
    if (nilai < root->nilai)
        root->left = deleteNode(root->left, nilai);
    else if (nilai > root->nilai)
        root->right = deleteNode(root->right, nilai);
    else {
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        }
        else if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = findMin(root->right);
        root->nilai = temp->nilai;
        root->right = deleteNode(root->right, temp->nilai);
    }
    return root;
}

void inorderTraversal(Node* root) {
    if (!root) return;
    inorderTraversal(root->left);
    cout << root->nilai << " ";
    inorderTraversal(root->right);
}

int main() {
    Node* root = nullptr;
    int pilihan, nilai;

    do {
        cout << "\n=== SISTEM DATA NILAI MAHASISWA ===\n";
        cout << "1. Tambah Nilai\n";
        cout << "2. Hapus Nilai\n";
        cout << "3. Cari Nilai\n";
        cout << "4. Tampilkan Semua Nilai (Urut)\n";
        cout << "5. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                cout << "Masukkan nilai mahasiswa: ";
                cin >> nilai;
                root = insertNode(root, nilai);
                cout << "Nilai berhasil ditambahkan!\n";
                break;
            case 2:
                cout << "Masukkan nilai yang ingin dihapus: ";
                cin >> nilai;
                root = deleteNode(root, nilai);
                cout << "Nilai berhasil dihapus (jika ada)!\n";
                break;
            case 3:
                cout << "Masukkan nilai yang ingin dicari: ";
                cin >> nilai;
                if (searchNode(root, nilai))
                    cout << "Nilai " << nilai << " ditemukan!\n";
                else
                    cout << "Nilai " << nilai << " tidak ditemukan.\n";
                break;
            case 4:
                cout << "Daftar nilai mahasiswa (urutan kecil-ke-besar): ";
                inorderTraversal(root);
                cout << endl;
                break;
            case 5:
                cout << "Terima kasih!\n";
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 5);

    return 0;
}