#include <iostream>
#include <string>
#include <cstdlib>
#include "mll.h"
#include "bst.h"
using namespace std;

const int MAKS_PEMAIN = 4; // batas pemain per tim

string inputTeks(const string &label) {
    string s;
    do {
        cout << label;
        if (!getline(cin, s)) exit(0);
    } while (s.empty());
    return s;
}

int inputAngka(const string &label) {
    while (true) {
        string s = inputTeks(label);
        try {
            size_t pos;
            int x = stoi(s, &pos);
            if (pos == s.size()) return x;
        } catch (...) {}
        cout << "Input harus angka." << endl;
    }
}

void tambahTim(ListParent &L) {
    Tim t;
    t.namaTim = inputTeks("Nama tim    : ");
    if (findParent(L, t.namaTim) != Nil) {
        cout << "Tim sudah ada." << endl;
        return;
    }
    t.asalKampus = inputTeks("Asal kampus : ");
    t.pelatih = inputTeks("Pelatih     : ");
    insertLastParent(L, alokasiParent(t));
    cout << "Tim ditambahkan." << endl;
}

void tambahPemain(ListParent &L, adrNode &root) {
    addressParent P = findParent(L, inputTeks("Nama tim : "));
    if (P == Nil) {
        cout << "Tim tidak ditemukan." << endl;
        return;
    }
    if (countChild(P) >= MAKS_PEMAIN) {
        cout << "Tim sudah penuh." << endl;
        return;
    }
    Pemain x;
    addressParent pemilik;
    x.id = inputTeks("ID       : ");
    if (findChildAll(L, x.id, pemilik) != Nil) {
        cout << "ID sudah dipakai." << endl;
        return;
    }
    x.nickname = inputTeks("Nickname : ");
    x.role = inputTeks("Role     : ");
    x.point = inputAngka("Poin     : ");
    if (x.point < 0) {
        cout << "Poin tidak boleh negatif." << endl;
        return;
    }
    insertFirstChild(P, alokasiChild(x));
    insertNode(root, {x.point, x.id, x.nickname, P->info.namaTim});
    cout << "Pemain ditambahkan." << endl;
}

void cariPemain(ListParent L) {
    addressParent P;
    addressChild C = findChildAll(L, inputTeks("ID pemain : "), P);
    if (C == Nil) {
        cout << "Pemain tidak ditemukan." << endl;
        return;
    }
    cout << C->info.nickname << " | " << C->info.role << " | "
         << C->info.point << " poin | Tim " << P->info.namaTim << endl;
}

void updatePoin(ListParent L, adrNode &root) {
    string id = inputTeks("ID pemain   : ");
    int tambah = inputAngka("Tambah poin : ");
    int lama, baru;
    bool ok;
    tambahPoinPemain(L, id, tambah, lama, baru, ok);
    if (!ok) {
        cout << "Gagal: pemain tidak ada atau poin jadi negatif." << endl;
        return;
    }
    updateNode(root, id, lama, baru, ok);
    cout << "Poin: " << lama << " -> " << baru << endl;
}

void transfer(ListParent &L, adrNode root) {
    string id = inputTeks("ID pemain  : ");
    string tujuan = inputTeks("Tim tujuan : ");
    addressParent T = findParent(L, tujuan);
    if (T != Nil && countChild(T) >= MAKS_PEMAIN) {
        cout << "Tim sudah penuh." << endl;
        return;
    }
    bool ok;
    transferPemain(L, id, tujuan, ok);
    if (!ok) {
        cout << "Gagal: cek ID pemain dan tim tujuan." << endl;
        return;
    }
    addressParent P;
    addressChild C = findChildAll(L, id, P);
    adrNode node = searchNode(root, C->info.point, id);
    if (node != Nil) node->info.namaTim = tujuan;
    cout << "Transfer berhasil." << endl;
}

void hapusPemain(ListParent &L, adrNode &root) {
    string id = inputTeks("ID pemain : ");
    addressParent P;
    addressChild C = findChildAll(L, id, P);
    if (C == Nil) {
        cout << "Pemain tidak ditemukan." << endl;
        return;
    }
    int poin = C->info.point;
    bool ok;
    deleteChild(P, id, ok);
    deleteNode(root, poin, id, ok);
    cout << "Pemain dihapus." << endl;
}

void diskualifikasi(ListParent &L, adrNode &root) {
    string nama = inputTeks("Nama tim : ");
    string daftarId[MAKS_PEMAIN];
    int daftarPoin[MAKS_PEMAIN];
    int n;
    bool ok;
    diskualifikasiTim(L, nama, daftarId, daftarPoin, n, ok);
    if (!ok) {
        cout << "Tim tidak ditemukan." << endl;
        return;
    }
    deleteNodesById(root, daftarId, daftarPoin, n);
    cout << "Tim didiskualifikasi, " << n << " pemain dihapus." << endl;
}

void infoTim(ListParent L) {
    addressParent P = findParent(L, inputTeks("Nama tim : "));
    if (P == Nil) {
        cout << "Tim tidak ditemukan." << endl;
        return;
    }
    showParent(P);
    cout << "Jumlah pemain: " << countChild(P) << endl;
    cout << "Total poin   : " << totalPoinTim(P) << endl;
    addressChild mvp = findMVPTim(P);
    if (mvp != Nil) {
        cout << "MVP          : " << mvp->info.nickname << " (" << mvp->info.point << ")" << endl;
    }
}

void statistik(ListParent L, adrNode root) {
    cout << "Jumlah tim    : " << countParent(L) << endl;
    cout << "Jumlah pemain : " << countNodes(root) << endl;
    cout << "Tinggi BST    : " << treeHeight(root) << endl;
    if (!isEmpty(root)) {
        adrNode maks = findMax(root), mins = findMin(root);
        cout << "Poin tertinggi: " << maks->info.nickname << " (" << maks->info.poin << ")" << endl;
        cout << "Poin terendah : " << mins->info.nickname << " (" << mins->info.poin << ")" << endl;
    }
    addressParent T = findTimPoinTertinggi(L);
    if (T != Nil) {
        cout << "Tim teratas   : " << T->info.namaTim << " (" << totalPoinTim(T) << ")" << endl;
    }
}

void traversal(adrNode root) {
    cout << "-- InOrder --" << endl;
    inOrder(root);
    cout << "-- PreOrder --" << endl;
    preOrder(root);
    cout << "-- PostOrder --" << endl;
    postOrder(root);
}

int main() {
    ListParent L;
    adrNode root;
    createListParent(L);
    createTree(root);

    int pilih;
    do {
        cout << "\n===== MENU TURNAMEN =====\n"
             << " 1. Tambah tim\n"
             << " 2. Tambah pemain\n"
             << " 3. Tampilkan tim & pemain\n"
             << " 4. Tampilkan pemain & tim\n"
             << " 5. Cari pemain\n"
             << " 6. Info tim\n"
             << " 7. Tambah poin pemain\n"
             << " 8. Transfer pemain\n"
             << " 9. Hapus pemain\n"
             << "10. Diskualifikasi tim\n"
             << "11. Papan peringkat\n"
             << "12. Klasemen tim\n"
             << "13. Statistik\n"
             << "14. Traversal BST\n"
             << "15. Jadwal acak\n"
             << " 0. Keluar\n";
        pilih = inputAngka("Pilih : ");

        switch (pilih) {
            case 1: tambahTim(L); break;
            case 2: tambahPemain(L, root); break;
            case 3: showAllParentWithChild(L); break;
            case 4: showAllChildWithParent(L); break;
            case 5: cariPemain(L); break;
            case 6: infoTim(L); break;
            case 7: updatePoin(L, root); break;
            case 8: transfer(L, root); break;
            case 9: hapusPemain(L, root); break;
            case 10: diskualifikasi(L, root); break;
            case 11: papanPeringkat(root); break;
            case 12: showKlasemenTim(L); break;
            case 13: statistik(L, root); break;
            case 14: traversal(root); break;
            case 15: jadwalAcak(L); break;
            case 0: cout << "Selesai." << endl; break;
            default: cout << "Menu tidak ada." << endl;
        }
    } while (pilih != 0);

    // bersihkan memori
    while (!isEmptyParent(L)) {
        bool ok;
        deleteParent(L, L.first->info.namaTim, ok);
    }
    while (!isEmpty(root)) {
        bool ok;
        deleteNode(root, root->info.poin, root->info.id, ok);
    }
    return 0;
}