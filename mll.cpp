#include "mll.h"
#include <vector>
#include <algorithm>
#include <random>
#include <utility>
#include <cstdlib>

void createListParent(ListParent &L) {
    L.first = nullptr;
}

bool isEmptyParent(ListParent L) {
    return L.first == nullptr;
}

addressParent alokasiParent(infotypeParent x) {
    addressParent P = new elmParent;
    P->info = x;
    P->firstChild = nullptr;
    P->next = nullptr;
    return P;
}

addressChild alokasiChild(infotypeChild x) {
    addressChild C = new elmChild;
    C->info = x;
    C->next = nullptr;
    return C;
}

void dealokasiParent(addressParent &P) {
    if (P != nullptr) {
        deleteAllChild(P);
        delete P;
        P = nullptr;
    }
}

void dealokasiChild(addressChild &C) {
    if (C != nullptr) {
        delete C;
        C = nullptr;
    }
}

void insertLastParent(ListParent &L, addressParent P) {
    if (isEmptyParent(L)) {
        L.first = P;
    } else {
        addressParent last = L.first;
        while (last->next != nullptr) {
            last = last->next;
        }
        last->next = P;
    }
}

void insertFirstChild(addressParent P, addressChild C) {
    if (P != nullptr && C != nullptr) {
        C->next = P->firstChild;
        P->firstChild = C;
    }
}

void deleteParent(ListParent &L, string namaTim, bool &berhasil) {
    addressParent P = L.first;
    addressParent prev = nullptr;
    berhasil = false;

    while (P != nullptr && P->info.namaTim != namaTim) {
        prev = P;
        P = P->next;
    }

    if (P != nullptr) {
        if (prev == nullptr) {
            L.first = P->next;
        } else {
            prev->next = P->next;
        }
        dealokasiParent(P);
        berhasil = true;
    }
}

void deleteChild(addressParent P, string idPemain, bool &berhasil) {
    berhasil = false;
    if (P != nullptr) {
        addressChild C = P->firstChild;
        addressChild prev = nullptr;

        while (C != nullptr && C->info.id != idPemain) {
            prev = C;
            C = C->next;
        }

        if (C != nullptr) {
            if (prev == nullptr) {
                P->firstChild = C->next;
            } else {
                prev->next = C->next;
            }
            dealokasiChild(C);
            berhasil = true;
        }
    }
}

void deleteChildFromAll(ListParent &L, string idPemain, bool &berhasil) {
    addressParent P = L.first;
    berhasil = false;

    while (P != nullptr) {
        bool terhapus;
        deleteChild(P, idPemain, terhapus);
        berhasil = berhasil || terhapus;
        P = P->next;
    }
}

// Melepas pemain dari tim TANPA dealokasi; elemennya dikembalikan lewat C
void deleteRelasi(addressParent P, string idPemain, addressChild &C) {
    C = nullptr;
    if (P != nullptr) {
        addressChild current = P->firstChild;
        addressChild prev = nullptr;

        while (current != nullptr && current->info.id != idPemain) {
            prev = current;
            current = current->next;
        }

        if (current != nullptr) {
            if (prev == nullptr) {
                P->firstChild = current->next;
            } else {
                prev->next = current->next;
            }
            C = current;
            C->next = nullptr;
        }
    }
}

void deleteAllChild(addressParent P) {
    if (P != nullptr) {
        addressChild current = P->firstChild;
        while (current != nullptr) {
            addressChild temp = current;
            current = current->next;
            dealokasiChild(temp);
        }
        P->firstChild = nullptr;
    }
}

addressParent findParent(ListParent L, string namaTim) {
    addressParent P = L.first;
    while (P != nullptr && P->info.namaTim != namaTim) {
        P = P->next;
    }
    return P;
}
 
addressChild findChild(addressParent P, string idPemain) {
    if (P != nullptr) {
        addressChild C = P->firstChild;
        while (C != nullptr && C->info.id != idPemain) {
            C = C->next;
        }
        return C;
    }
    return nullptr;
}

addressChild findChildAll(ListParent L, string idPemain, addressParent &parentPemilik) {
    addressParent P = L.first;
    while (P != nullptr) {
        addressChild C = findChild(P, idPemain);
        if (C != nullptr) {
            parentPemilik = P;
            return C;
        }
        P = P->next;
    }
    parentPemilik = nullptr;
    return nullptr;
}

bool isRelated(ListParent L, string namaTim, string idPemain) {
    addressParent P = findParent(L, namaTim);
    if (P != nullptr) {
        addressChild C = findChild(P, idPemain);
        return C != nullptr;
    }
    return false;
}

void showAllParentWithChild(ListParent L) {
    addressParent P = L.first;
    while (P != nullptr) {
        cout << "Tim: " << P->info.namaTim << ", Asal: " << P->info.asalKampus << ", Pelatih: " << P->info.pelatih << endl;
        addressChild C = P->firstChild;
        while (C != nullptr) {
            cout << "  Pemain ID: " << C->info.id << ", Nickname: " << C->info.nickname << ", Role: " << C->info.role << ", Point: " << C->info.point << endl;
            C = C->next;
        }
        P = P->next;
    }
}

void showAllChildWithParent(ListParent L) {
    addressParent P = L.first;
    while (P != nullptr) {
        addressChild C = P->firstChild;
        while (C != nullptr) {
            cout << "Pemain ID: " << C->info.id << ", Nickname: " << C->info.nickname << ", Role: " << C->info.role << ", Point: " << C->info.point << ", Tim: " << P->info.namaTim << endl;
            C = C->next;
        }
        P = P->next;
    }
}

void showParent(addressParent P) {
    if (P != nullptr) {
        cout << "Tim: " << P->info.namaTim << ", Asal: " << P->info.asalKampus << ", Pelatih: " << P->info.pelatih << endl;
    }
}

int countChild(addressParent P) {
    int count = 0;
    if (P != nullptr) {
        addressChild C = P->firstChild;
        while (C != nullptr) {
            count++;
            C = C->next;
        }
    }
    return count;
}

int countParentOfChild(ListParent L, string idPemain) {
    int count = 0;
    addressParent P = L.first;
    while (P != nullptr) {
        if (findChild(P, idPemain) != nullptr) {
            count++;
        }
        P = P->next;
    }
    return count;
}

int countParent(ListParent L) {
    int count = 0;
    addressParent P = L.first;
    while (P != nullptr) {
        count++;
        P = P->next;
    }
    return count;
}

int totalPoinTim(addressParent P) {
    int total = 0;
    if (P != nullptr) {
        addressChild C = P->firstChild;
        while (C != nullptr) {
            total += C->info.point;
            C = C->next;
        }
    }
    return total;
}

addressParent findTimPoinTertinggi(ListParent L) {
    addressParent P = L.first;
    addressParent timTertinggi = nullptr;
    int poinTertinggi = -1;

    while (P != nullptr) {
        int totalPoin = totalPoinTim(P);
        if (totalPoin > poinTertinggi) {
            poinTertinggi = totalPoin;
            timTertinggi = P;
        }
        P = P->next;
    }
    return timTertinggi;
}

void showKlasemenTim(ListParent L) {
    addressParent P = L.first;
    vector<pair<string, int>> klasemen;

    while (P != nullptr) {
        int totalPoin = totalPoinTim(P);
        klasemen.push_back(make_pair(P->info.namaTim, totalPoin));
        P = P->next;
    }

    sort(klasemen.begin(), klasemen.end(), [](const pair<string, int> &a, const pair<string, int> &b) {
        return a.second > b.second; // Sort descending by points
    });

    cout << "Klasemen Tim:" << endl;
    for (const auto &entry : klasemen) {
        cout << "Tim: " << entry.first << ", Total Poin: " << entry.second << endl;
    }
}


void tambahPoinPemain(ListParent L, string idPemain, int tambah,
                      int &poinLama, int &poinBaru, bool &berhasil) {
    addressParent parentPemilik;
    addressChild C = findChildAll(L, idPemain, parentPemilik);
    berhasil = false;

    if (C != nullptr && C->info.point + tambah >= 0) {
        poinLama = C->info.point;
        C->info.point += tambah;
        poinBaru = C->info.point;
        berhasil = true;
    }
}

// daftarId dan daftarPoin diisi data pemain yang terhapus (untuk sinkron BST)
void diskualifikasiTim(ListParent &L, string namaTim,
                       string daftarId[], int daftarPoin[], int &n,
                       bool &berhasil) {
    addressParent P = findParent(L, namaTim);
    berhasil = false;
    n = 0;

    if (P != nullptr) {
        for (addressChild C = P->firstChild; C != nullptr; C = C->next) {
            daftarId[n] = C->info.id;
            daftarPoin[n] = C->info.point;
            n++;
        }
        deleteParent(L, namaTim, berhasil);
    }
}

void transferPemain(ListParent &L, string idPemain, string timTujuan,
                    bool &berhasil) {
    addressParent asal;
    addressChild C = findChildAll(L, idPemain, asal);
    addressParent tujuan = findParent(L, timTujuan);
    berhasil = false;

    if (C != nullptr && tujuan != nullptr && tujuan != asal) {
        deleteRelasi(asal, idPemain, C);
        insertFirstChild(tujuan, C);
        berhasil = true;
    }
}

addressChild findMVPTim(addressParent P) {
    if (P != nullptr) {
        addressChild C = P->firstChild;
        addressChild mvp = nullptr;
        int maxPoint = -1;

        while (C != nullptr) {
            if (C->info.point > maxPoint) {
                maxPoint = C->info.point;
                mvp = C;
            }
            C = C->next;
        }
        return mvp;
    }
    return nullptr;
}

void jadwalAcak(ListParent L) {
    vector<string> timList;
    addressParent P = L.first;

    while (P != nullptr) {
        timList.push_back(P->info.namaTim);
        P = P->next;
    }

    static mt19937 acak(random_device{}());
    shuffle(timList.begin(), timList.end(), acak);

    cout << "Jadwal Acak Pertandingan:" << endl;
    for (size_t i = 0; i < timList.size(); i += 2) {
        if (i + 1 < timList.size()) {
            cout << timList[i] << " vs " << timList[i + 1] << endl;
        } else {
            cout << timList[i] << " mendapat bye" << endl;
        }
    }
}