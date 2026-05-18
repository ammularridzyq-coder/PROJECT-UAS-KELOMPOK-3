#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

struct Tiket {
    int id;
    string nama;
    string kategori;
    int harga;
    string status;
};

struct Node {
    Tiket data;
    Node* next;

    Node(Tiket t) {
        data = t;
        next = NULL;
    }
};

class LinkedList {
public:
    Node* head = NULL;
    int jumlah = 0;

    void tambah(Tiket t) {
        Node* baru = new Node(t);

        if (head == NULL) {
            head = baru;
        } else {
            Node* cur = head;

            while (cur->next != NULL) {
                cur = cur->next;
            }

            cur->next = baru;
        }

        jumlah++;
    }

    void tampil() {
        if (head == NULL) {
            cout << "\n========================================\n";
            cout << "           DATA MASIH KOSONG            \n";
            cout << "========================================\n";
            return;
        }

        cout << "\n";
        cout << "=====================================================================\n";
        cout << "                         DAFTAR TIKET KONSER                         \n";
        cout << "=====================================================================\n";

        cout << left
             << setw(5)  << "ID"
             << setw(22) << "NAMA"
             << setw(15) << "KATEGORI"
             << setw(12) << "HARGA"
             << setw(12) << "STATUS"
             << endl;

        cout << "=====================================================================\n";

        Node* cur = head;

        while (cur != NULL) {
            cout << left
                 << setw(5)  << cur->data.id
                 << setw(22) << cur->data.nama
                 << setw(15) << cur->data.kategori
                 << setw(12) << cur->data.harga
                 << setw(12) << cur->data.status
                 << endl;

            cur = cur->next;
        }

        cout << "=====================================================================\n";
    }

    bool hapus(int id) {
        if (head == NULL) return false;

        if (head->data.id == id) {
            Node* hapus = head;
            head = head->next;
            delete hapus;
            jumlah--;
            return true;
        }

        Node* cur = head;

        while (cur->next != NULL) {
            if (cur->next->data.id == id) {
                Node* hapus = cur->next;
                cur->next = hapus->next;
                delete hapus;
                jumlah--;
                return true;
            }

            cur = cur->next;
        }

        return false;
    }

    Node* cari(int id) {
        Node* cur = head;

        while (cur != NULL) {
            if (cur->data.id == id) {
                return cur;
            }

            cur = cur->next;
        }

        return NULL;
    }
};

// ======================================================
// QUEUE RIWAYAT FIFO
// ======================================================
class QueueRiwayat {
private:
    Tiket data[100];
    int front = 0;
    int rear = -1;

public:
    void enqueue(Tiket t) {
        data[++rear] = t;
    }

    void tampil() {
        if (front > rear) {
            cout << "\n========================================\n";
            cout << "         RIWAYAT MASIH KOSONG           \n";
            cout << "========================================\n";
            return;
        }

        cout << "\n========================================\n";
        cout << "           RIWAYAT FIFO                 \n";
        cout << "========================================\n";

        for (int i = front; i <= rear; i++) {
            cout << "[" << data[i].id << "] "
                 << data[i].nama
                 << " - "
                 << data[i].kategori
                 << endl;
        }

        cout << "========================================\n";
    }
};

// ======================================================
// QUEUE
// ======================================================
class Queue {
private:
    Tiket data[100];
    int front = 0;
    int rear = -1;

public:
    void enqueue(Tiket t) {
        data[++rear] = t;
    }

    bool dequeue(Tiket &t) {
        if (front > rear) return false;

        t = data[front++];
        return true;
    }

    bool kosong() {
        return front > rear;
    }

    void tampil() {
        if (kosong()) {
            cout << "\n========================================\n";
            cout << "            QUEUE MASIH KOSONG          \n";
            cout << "========================================\n";
            return;
        }

        cout << "\n========================================\n";
        cout << "            ANTRIAN PEMESANAN           \n";
        cout << "========================================\n";

        for (int i = front; i <= rear; i++) {
            cout << "[" << data[i].id << "] "
                 << data[i].nama
                 << " - "
                 << data[i].kategori
                 << endl;
        }

        cout << "========================================\n";
    }
};

// ======================================================
// BST
// ======================================================
struct BSTNode {
    Tiket data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(Tiket t) {
        data = t;
        left = NULL;
        right = NULL;
    }
};

class BST {
public:
    BSTNode* root = NULL;

    BSTNode* insert(BSTNode* node, Tiket t) {
        if (node == NULL) {
            return new BSTNode(t);
        }

        if (t.id < node->data.id) {
            node->left = insert(node->left, t);
        } else {
            node->right = insert(node->right, t);
        }

        return node;
    }

    void insert(Tiket t) {
        root = insert(root, t);
    }

    BSTNode* search(BSTNode* node, int id) {
        if (node == NULL || node->data.id == id) {
            return node;
        }

        if (id < node->data.id) {
            return search(node->left, id);
        }

        return search(node->right, id);
    }

    BSTNode* search(int id) {
        return search(root, id);
    }

    void inorder(BSTNode* node) {
        if (node != NULL) {
            inorder(node->left);

            cout << "[" << node->data.id << "] "
                 << node->data.nama
                 << " - "
                 << node->data.kategori
                 << endl;

            inorder(node->right);
        }
    }

    void tampil() {
        if (root == NULL) {
            cout << "\nBST kosong.\n";
            return;
        }

        cout << "\n========================================\n";
        cout << "              DATA BST                  \n";
        cout << "========================================\n";

        inorder(root);

        cout << "========================================\n";
    }
};

// ======================================================
// SORTING
// ======================================================
void bubbleSort(Tiket arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].harga > arr[j + 1].harga) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// ======================================================
// SISTEM TIKET
// ======================================================
class SistemTiket {
private:
    LinkedList list;
    QueueRiwayat riwayat;
    Queue queue;
    BST bst;

    int nextId = 1;

public:
    void tambah() {
        Tiket t;

        t.id = nextId++;
        t.status = "Aktif";

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\n========================================\n";
        cout << "          INPUT DATA TIKET              \n";
        cout << "========================================\n";

        while (true) {
            cout << "Nama Pemesan : ";
            getline(cin, t.nama);

            if (t.nama.empty()) {
                cout << "Nama tidak boleh kosong!\n";
            } else {
                break;
            }
        }

        cout << "\nKategori Tiket\n";
        cout << "1. Regular - Rp250000\n";
        cout << "2. VIP     - Rp500000\n";
        cout << "3. VVIP    - Rp750000\n";
        cout << "Pilih      : ";

        int pilih;

        while (true) {
            if (!(cin >> pilih)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Input harus angka! Pilih lagi: ";
            }
            else if (pilih < 1 || pilih > 3) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Pilihan tidak valid! Pilih lagi: ";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        if (pilih == 1) {
            t.kategori = "Regular";
            t.harga = 250000;
        }
        else if (pilih == 2) {
            t.kategori = "VIP";
            t.harga = 500000;
        }
        else {
            t.kategori = "VVIP";
            t.harga = 750000;
        }

        queue.enqueue(t);

        cout << "\n========================================\n";
        cout << "     TIKET BERHASIL MASUK QUEUE         \n";
        cout << "========================================\n";
    }

    void prosesQueue() {
        Tiket t;

        cout << "\n========================================\n";
        cout << "          PROSES ANTRIAN                \n";
        cout << "========================================\n";

        while (queue.dequeue(t)) {
            list.tambah(t);
            bst.insert(t);
            riwayat.enqueue(t);

            cout << ">> " << t.nama
                 << " berhasil diproses.\n";
        }

        cout << "========================================\n";
    }

    void tampil() {
        list.tampil();
    }

    void hapus() {
        int id;

        cout << "\nMasukkan ID yang dihapus : ";

        while (true) {
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Input harus angka! Masukkan lagi: ";
            }
            else if (id <= 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "ID tidak valid! Masukkan lagi: ";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        if (list.hapus(id)) {
            cout << "\n========================================\n";
            cout << "        DATA BERHASIL DIHAPUS           \n";
            cout << "========================================\n";
        } else {
            cout << "\nID tidak ditemukan.\n";
        }
    }

    void searching() {
        int id;

        cout << "\nMasukkan ID yang dicari : ";

        while (true) {
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Input harus angka! Masukkan lagi: ";
            }
            else if (id <= 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "ID tidak valid! Masukkan lagi: ";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        BSTNode* hasil = bst.search(id);

        if (hasil != NULL) {
            cout << "\n========================================\n";
            cout << "            DATA DITEMUKAN              \n";
            cout << "========================================\n";

            cout << "ID        : " << hasil->data.id << endl;
            cout << "Nama      : " << hasil->data.nama << endl;
            cout << "Kategori  : " << hasil->data.kategori << endl;
            cout << "Harga     : " << hasil->data.harga << endl;
            cout << "Status    : " << hasil->data.status << endl;

            cout << "========================================\n";
        } else {
            cout << "\nData tidak ditemukan.\n";
        }
    }

    void sorting() {
        if (list.jumlah == 0) {
            cout << "\nData kosong.\n";
            return;
        }

        Tiket arr[100];

        Node* cur = list.head;

        int i = 0;

        while (cur != NULL) {
            arr[i++] = cur->data;
            cur = cur->next;
        }

        bubbleSort(arr, list.jumlah);

        cout << "\n========================================\n";
        cout << "      SORTING HARGA TERMURAH            \n";
        cout << "========================================\n";

        for (int j = 0; j < list.jumlah; j++) {
            cout << "[" << arr[j].id << "] "
                 << arr[j].nama
                 << " - Rp"
                 << arr[j].harga
                 << endl;
        }

        cout << "========================================\n";
    }

    void statistik() {
        int total = 0;

        Node* cur = list.head;

        while (cur != NULL) {
            total += cur->data.harga;
            cur = cur->next;
        }

        cout << "\n========================================\n";
        cout << "             STATISTIK                  \n";
        cout << "========================================\n";

        cout << "Jumlah Tiket : " << list.jumlah << endl;
        cout << "Pendapatan   : Rp" << total << endl;

        cout << "========================================\n";
    }

    void tampilBST() {
        bst.tampil();
    }

    void tampilQueue() {
        queue.tampil();
    }

    void tampilStack() {
        riwayat.tampil();
    }
};

// ======================================================
// MAIN
// ======================================================
int main() {
    SistemTiket s;

    int pilih;

    do {
        cout << "\n";
        cout << "================================================\n";
        cout << "          SISTEM PEMESANAN TIKET KONSER         \n";
        cout << "================================================\n";
        cout << " 1. Tambah Tiket                                \n";
        cout << " 2. Proses Antrian Tiket                        \n";
        cout << " 3. Tampil Tiket                                \n";
        cout << " 4. Hapus Tiket                                 \n";
        cout << " 5. Searching                                   \n";
        cout << " 6. Sorting                                     \n";
        cout << " 7. Statistik                                   \n";
        cout << " 8. Tampil BST                                  \n";
        cout << " 9. Tampilkan Antrian                           \n";
        cout << "10. Tampilkan Stack                             \n";
        cout << " 0. Keluar                                      \n";
        cout << "================================================\n";
        cout << "Pilih Menu : ";

        while (true) {
            if (!(cin >> pilih)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Input harus angka! Masukkan lagi: ";
            }
            else if (pilih < 0 || pilih > 10) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Menu tidak valid! Masukkan lagi: ";
            }
            else {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                break;
            }
        }

        switch (pilih) {
            case 1:
                s.tambah();
                break;

            case 2:
                s.prosesQueue();
                break;

            case 3:
                s.tampil();
                break;

            case 4:
                s.hapus();
                break;

            case 5:
                s.searching();
                break;

            case 6:
                s.sorting();
                break;

            case 7:
                s.statistik();
                break;

            case 8:
                s.tampilBST();
                break;

            case 9:
                s.tampilQueue();
                break;

            case 10:
                s.tampilStack();
                break;

            case 0:
                cout << "\nTerima kasih telah menggunakan program.\n";
                break;

            default:
                cout << "\nMenu tidak valid.\n";
        }

    } while (pilih != 0);

    return 0;
}
