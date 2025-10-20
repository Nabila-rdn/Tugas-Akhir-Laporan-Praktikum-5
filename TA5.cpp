#include <iostream>
#include <string>
using namespace std;

struct Node {
    string nama;
    float nilai;
    Node* left;
    Node* right;

    Node(string n, float nl)
        : nama(n), nilai(nl), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, string nama, float nilai) {
    if (!root) return new Node(nama, nilai);
    if (nilai < root->nilai)
        root->left = insertNode(root->left, nama, nilai);
    else if (nilai > root->nilai)
        root->right = insertNode(root->right, nama, nilai);
    else
        cout << "Nilai sudah ada, data tidak dimasukkan ulang.\n";
    return root;
}

bool searchNode(Node* root, float nilai) {
    if (!root) return false;
    if (root->nilai == nilai) return true;
    if (nilai < root->nilai) return searchNode(root->left, nilai);
    return searchNode(root->right, nilai);
}

Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, float nilai) {
    if (!root) return nullptr;
    if (nilai < root->nilai)
        root->left = deleteNode(root->left, nilai);
    else if (nilai > root->nilai)
        root->right = deleteNode(root->right, nilai);
    else {
        if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = findMin(root->right);
        root->nama = temp->nama;
        root->nilai = temp->nilai;
        root->right = deleteNode(root->right, temp->nilai);
    }
    return root;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->nama << " - Nilai: " << root->nilai << "\n";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    int pilih;
    string nama;
    float nilai;

    do {
        cout << "\n=== SISTEM DATA NILAI MAHASISWA ===\n";
        cout << "1. Tambah Data\n";
        cout << "2. Cari Data\n";
        cout << "3. Hapus Data\n";
        cout << "4. Tampilkan (Inorder)\n";
        cout << "5. Keluar\n";
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            cout << "Masukkan Nama  : ";
            cin.ignore();
            getline(cin, nama);
            cout << "Masukkan Nilai : ";
            cin >> nilai;
            root = insertNode(root, nama, nilai);
        } 
        else if (pilih == 2) {
            cout << "Masukkan Nilai yang dicari: ";
            cin >> nilai;
            cout << (searchNode(root, nilai) ? "Data ditemukan.\n" : "Data tidak ditemukan.\n");
        } 
        else if (pilih == 3) {
            cout << "Masukkan Nilai yang akan dihapus: ";
            cin >> nilai;
            root = deleteNode(root, nilai);
        } 
        else if (pilih == 4) {
            cout << "\n--- Daftar Mahasiswa (Urut Berdasarkan Nilai) ---\n";
            inorder(root);
        } 
        else if (pilih == 5) {
            cout << "Program selesai. Data disimpan.\n";
        } 
        else {
            cout << "Pilihan tidak valid! Program akan keluar.\n";
            break; // keluar dari loop
        }
    } while (pilih != 5);
    return 0;
}
