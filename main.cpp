#include <cstdlib>
#include <ctime>
#include "mll.h"
#include "bst.h"

string bacaString(string prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int bacaInt(string prompt) {
    int x = 0;
    cout << prompt;
    cin >> x;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus angka. " << prompt;
        cin >> x;
    }
    cin.ignore(1000, '\n');
    return x;
}

void tampilMenu() {
    cout << endl;
    cout << "============ TURNAMEN E-SPORT ============" << endl;
    cout << " 1. Tambah tim" << endl;
    cout << " 2. Tambah pemain ke tim" << endl;
    cout << " 3. Tambah poin pemain (update BST)" << endl;
    cout << " 4. Papan peringkat pemain (reverse in-order)" << endl;
    cout << " 5. Klasemen tim" << endl;
    cout << " 6. Diskualifikasi tim" << endl;
    cout << " 7. Hapus pemain" << endl;
    cout << " 8. Cari tim" << endl;
    cout << " 9. Cari pemain (via BST)" << endl;
    cout << "10. Cek relasi tim dan pemain" << endl;
    cout << "11. Tampil semua tim beserta pemain" << endl;
    cout << "12. Tampil semua pemain beserta tim" << endl;
    cout << "13. Jumlah pemain tim / jumlah tim pemain" << endl;
    cout << "14. Traversal BST (in/pre/post-order)" << endl;
    cout << "15. Info BST (min, max, tinggi, jumlah node)" << endl;
    cout << "16. Tim dengan total poin tertinggi" << endl;
    cout << "17. MVP tim" << endl;
    cout << "18. Transfer pemain" << endl;
    cout << "19. Jadwal pertandingan acak" << endl;
    cout << " 0. Keluar" << endl;
}

void menuTambahTim(ListParent &L) {
    Tim t;
    addressParent P;
    t.namaTim = bacaString("Nama tim      : ");
    if (findParent(L, t.namaTim) != Nil) {
        cout << "Tim sudah terdaftar." << endl;
    } else {
        t.asalKampus = bacaString("Asal kampus   : ");
        t.pelatih = bacaString("Pelatih       : ");
        P = alokasiParent(t);
        insertLastParent(L, P);
        cout << "Tim berhasil ditambahkan." << endl;
    }
}

void menuTambahPemain(ListParent &L, adrNode &root) {
    string namaTim = bacaString("Nama tim      : ");
    addressParent P = findParent(L, namaTim);
    addressParent pemilik;
    Pemain pm;
    InfoRank r;
    if (P == Nil) {
        cout << "Tim tidak ditemukan." << endl;
    } else {
        pm.id = bacaString("ID pemain     : ");
        if (findChildAll(L, pm.id, pemilik) != Nil) {
            cout << "ID pemain sudah dipakai." << endl;
        } else {
            pm.nickname = bacaString("Nickname      : ");
            pm.role = bacaString("Role          : ");
            pm.point = bacaInt("Poin awal     : ");
            insertFirstChild(P, alokasiChild(pm));
            r.poin = pm.point;
            r.id = pm.id;
            r.nickname = pm.nickname;
            r.namaTim = namaTim;
            insertNode(root, r);
            cout << "Pemain berhasil ditambahkan." << endl;
        }
    }
}

void menuTambahPoin(ListParent L, adrNode &root) {
    string id = bacaString("ID pemain     : ");
    int tambah = bacaInt("Tambah poin   : ");
    int lama, baru;
    bool ok, okBst;
    tambahPoinPemain(L, id, tambah, lama, baru, ok);
    if (ok) {
        updateNode(root, id, lama, baru, okBst);
        cout << "Poin " << id << ": " << lama << " -> " << baru << endl;
    } else {
        cout << "Pemain tidak ditemukan." << endl;
    }
}

void menuDiskualifikasi(ListParent &L, adrNode &root) {
    string namaTim = bacaString("Nama tim      : ");
    string ids[200];
    int poins[200];
    int n;
    bool ok;
    diskualifikasiTim(L, namaTim, ids, poins, n, ok);
    if (ok) {
        for (int i = 0; i < n; i++) {
            bool deleted;
            deleteNode(root, poins[i], ids[i], deleted);
        }
        cout << "Tim " << namaTim << " didiskualifikasi bersama " << n
             << " pemainnya." << endl;
    } else {
        cout << "Tim tidak ditemukan." << endl;
    }
}

void menuHapusPemain(ListParent &L, adrNode &root) {
    string id = bacaString("ID pemain     : ");
    addressParent pemilik;
    addressChild C = findChildAll(L, id, pemilik);
    int poin;
    bool ok;
    if (C == Nil) {
        cout << "Pemain tidak ditemukan." << endl;
    } else {
        poin = C->info.point;
        deleteChild(pemilik, id, ok);
        deleteNode(root, poin, id, ok);
        cout << "Pemain berhasil dihapus." << endl;
    }
}

void menuCariTim(ListParent L) {
    string namaTim = bacaString("Nama tim      : ");
    addressParent P = findParent(L, namaTim);
    if (P == Nil) {
        cout << "Tim tidak ditemukan." << endl;
    } else {
        showParent(P);
    }
}

void menuCariPemain(ListParent L, adrNode root) {
    string id = bacaString("ID pemain     : ");
    addressParent pemilik;
    addressChild C = findChildAll(L, id, pemilik);
    adrNode N;
    if (C == Nil) {
        cout << "Pemain tidak ditemukan." << endl;
    } else {
        N = searchNode(root, C->info.point, id);
        cout << "Nickname : " << C->info.nickname << endl;
        cout << "Role     : " << C->info.role << endl;
        cout << "Poin     : " << C->info.point << endl;
        cout << "Tim      : " << pemilik->info.namaTim << endl;
        if (N != Nil) {
            cout << "Ditemukan di BST dengan key poin " << N->info.poin << endl;
        }
    }
}

void menuCekRelasi(ListParent L) {
    string namaTim = bacaString("Nama tim      : ");
    string id = bacaString("ID pemain     : ");
    if (isRelated(L, namaTim, id)) {
        cout << "Pemain " << id << " adalah anggota tim " << namaTim << "." << endl;
    } else {
        cout << "Pemain " << id << " bukan anggota tim " << namaTim << "." << endl;
    }
}

void menuJumlah(ListParent L) {
    int pilih = bacaInt("1) pemain di sebuah tim, 2) tim dari sebuah pemain : ");
    string namaTim, id;
    addressParent P;
    if (pilih == 1) {
        namaTim = bacaString("Nama tim      : ");
        P = findParent(L, namaTim);
        if (P == Nil) {
            cout << "Tim tidak ditemukan." << endl;
        } else {
            cout << "Jumlah pemain: " << countChild(P) << endl;
        }
    } else {
        id = bacaString("ID pemain     : ");
        cout << "Jumlah tim dari pemain: " << countParentOfChild(L, id) << endl;
    }
}

void menuTraversal(adrNode root) {
    cout << "--- In-order ---" << endl;
    inOrder(root);
    cout << "--- Pre-order ---" << endl;
    preOrder(root);
    cout << "--- Post-order ---" << endl;
    postOrder(root);
}

void menuInfoBst(adrNode root) {
    adrNode mn = findMin(root);
    adrNode mx = findMax(root);
    if (root == Nil) {
        cout << "BST kosong." << endl;
    } else {
        cout << "Poin minimum : " << mn->info.poin << " (" << mn->info.nickname << ")" << endl;
        cout << "Poin maksimum: " << mx->info.poin << " (" << mx->info.nickname << ")" << endl;
        cout << "Tinggi pohon : " << treeHeight(root) << endl;
        cout << "Jumlah node  : " << countNodes(root) << endl;
    }
}

void tampilPeringkatReverse(adrNode root, int &rank) {
    if (root != Nil) {
        tampilPeringkatReverse(root->right, rank);
        cout << rank << ". " << root->info.nickname
             << " (" << root->info.poin << " poin) - "
             << root->info.namaTim << " [" << root->info.id << "]" << endl;
        rank++;
        tampilPeringkatReverse(root->left, rank);
    }
}

void showPapanPeringkat(adrNode root) {
    if (root == Nil) {
        cout << "Belum ada pemain." << endl;
    } else {
        int rank = 1;
        cout << "=========== PAPAN PERINGKAT ==========" << endl;
        tampilPeringkatReverse(root, rank);
    }
}

void menuTimTertinggi(ListParent L) {
    addressParent P = findTimPoinTertinggi(L);
    if (P == Nil) {
        cout << "Belum ada tim." << endl;
    } else {
        cout << "Tim poin tertinggi: " << P->info.namaTim << " dengan total "
             << totalPoinTim(P) << " poin" << endl;
    }
}

void menuMVP(ListParent L) {
    string namaTim = bacaString("Nama tim      : ");
    addressParent P = findParent(L, namaTim);
    addressChild C;
    if (P == Nil) {
        cout << "Tim tidak ditemukan." << endl;
    } else {
        C = findMVPTim(P);
        if (C == Nil) {
            cout << "Tim belum punya pemain." << endl;
        } else {
            cout << "MVP " << namaTim << ": " << C->info.nickname << " ("
                 << C->info.point << " poin)" << endl;
        }
    }
}

void menuTransfer(ListParent &L, adrNode root) {
    string id = bacaString("ID pemain     : ");
    string tujuan = bacaString("Tim tujuan    : ");
    addressParent asal;
    addressChild C = findChildAll(L, id, asal);
    adrNode N = Nil;
    bool ok;
    if (C != Nil) {
        N = searchNode(root, C->info.point, id);
    }
    transferPemain(L, id, tujuan, ok);
    if (ok) {
        if (N != Nil) {
            N->info.namaTim = tujuan;
        }
        cout << "Pemain berhasil ditransfer ke " << tujuan << "." << endl;
    } else {
        cout << "Transfer gagal (pemain atau tim tujuan tidak ditemukan)." << endl;
    }
}

void menuJadwalAcak(ListParent L) {
    int n = countParent(L);
    int i, j, k;
    addressParent P = L.first;
    addressParent temp;
    addressParent *arr;
    if (n < 2) {
        cout << "Minimal 2 tim untuk membuat jadwal." << endl;
    } else {
        arr = new addressParent[n];
        i = 0;
        while (P != Nil) {
            arr[i] = P;
            i++;
            P = P->next;
        }
        for (i = n - 1; i > 0; i--) {
            j = rand() % (i + 1);
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
        cout << "=========== JADWAL PERTANDINGAN ===========" << endl;
        k = 1;
        for (i = 0; i + 1 < n; i = i + 2) {
            cout << "Match " << k << ": " << arr[i]->info.namaTim << " vs "
                 << arr[i + 1]->info.namaTim << endl;
            k++;
        }
        if (n % 2 == 1) {
            cout << arr[n - 1]->info.namaTim << " mendapat bye." << endl;
        }
        delete[] arr;
    }
}

int main() {
    ListParent L;
    adrNode root;
    int pilih = -1;
    int rank;

    srand((unsigned) time(NULL));
    createListParent(L);
    createTree(root);

    while (pilih != 0) {
        tampilMenu();
        pilih = bacaInt("Pilih menu: ");
        if (pilih == 1) {
            menuTambahTim(L);
        } else if (pilih == 2) {
            menuTambahPemain(L, root);
        } else if (pilih == 3) {
            menuTambahPoin(L, root);
        } else if (pilih == 4) {
            showPapanPeringkat(root);
        } else if (pilih == 5) {
            showKlasemenTim(L);
        } else if (pilih == 6) {
            menuDiskualifikasi(L, root);
        } else if (pilih == 7) {
            menuHapusPemain(L, root);
        } else if (pilih == 8) {
            menuCariTim(L);
        } else if (pilih == 9) {
            menuCariPemain(L, root);
        } else if (pilih == 10) {
            menuCekRelasi(L);
        } else if (pilih == 11) {
            showAllParentWithChild(L);
        } else if (pilih == 12) {
            showAllChildWithParent(L);
        } else if (pilih == 13) {
            menuJumlah(L);
        } else if (pilih == 14) {
            menuTraversal(root);
        } else if (pilih == 15) {
            menuInfoBst(root);
        } else if (pilih == 16) {
            menuTimTertinggi(L);
        } else if (pilih == 17) {
            menuMVP(L);
        } else if (pilih == 18) {
            menuTransfer(L, root);
        } else if (pilih == 19) {
            menuJadwalAcak(L);
        } else if (pilih == 0) {
            cout << "Terima kasih." << endl;
        } else {
            cout << "Menu tidak valid." << endl;
        }
    }
    rank = 0;
    return rank;
}