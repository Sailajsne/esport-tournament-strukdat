#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;


#define Nil NULL
struct Pemain {
    string id;
    string nickname;
    string role;
    int point;
};

struct Tim {
    string namaTim;
    string asalKampus;
    string pelatih;
};

typedef Pemain infotypeChild;
typedef Tim infotypeParent;

typedef struct elmChild *addressChild;
typedef struct elmParent *addressParent;

struct elmChild {
    infotypeChild info;
    addressChild next;
};

struct elmParent {
    infotypeParent info;
    addressChild firstChild;
    addressParent next;
};

struct ListParent {
    addressParent first;
};


void createListParent(ListParent &L);
bool isEmptyParent(ListParent L);
addressParent alokasiParent(infotypeParent x);
addressChild alokasiChild(infotypeChild x);
void dealokasiParent(addressParent &P);
void dealokasiChild(addressChild &C);
void insertLastParent(ListParent &L, addressParent P);
void insertFirstChild(addressParent P, addressChild C);
void deleteParent(ListParent &L, string namaTim, bool &berhasil);
void deleteChild(addressParent P, string idPemain, bool &berhasil);
void deleteChildFromAll(ListParent &L, string idPemain, bool &berhasil);
void deleteRelasi(addressParent P, string idPemain, addressChild &C);
void deleteAllChild(addressParent P);
addressParent findParent(ListParent L, string namaTim);
addressChild findChild(addressParent P, string idPemain);
addressChild findChildAll(ListParent L, string idPemain, addressParent &parentPemilik);
bool isRelated(ListParent L, string namaTim, string idPemain);
void showAllParentWithChild(ListParent L);
void showAllChildWithParent(ListParent L);
void showParent(addressParent P);
int countChild(addressParent P);
int countParentOfChild(ListParent L, string idPemain);
int countParent(ListParent L);
int totalPoinTim(addressParent P);
addressParent findTimPoinTertinggi(ListParent L);
void showKlasemenTim(ListParent L);
void tambahPoinPemain(ListParent L, string idPemain, int tambah,
                      int &poinLama, int &poinBaru, bool &berhasil);
void diskualifikasiTim(ListParent &L, string namaTim,
                       string daftarId[], int daftarPoin[], int &n,
                       bool &berhasil);
addressChild findMVPTim(addressParent P);
void transferPemain(ListParent &L, string idPemain, string timTujuan,
                    bool &berhasil);
void jadwalAcak(ListParent L);               
#endif