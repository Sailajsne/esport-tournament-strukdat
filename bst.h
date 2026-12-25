#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;
#define Nil NULL


struct InfoRank {
    int poin;
    string id;
    string nickname;
    string namaTim;
};

typedef struct Node *adrNode;

struct Node {
    InfoRank info;
    adrNode left;
    adrNode right;
};

void createTree(adrNode &root);
bool isEmpty(adrNode root);
adrNode createNode(InfoRank x);
void insertNode(adrNode &root, InfoRank x);
adrNode searchByPoin(adrNode root, int poin);
adrNode searchNode(adrNode root, int key, string idPemain);
void deleteNode(adrNode &root, int key, string idPemain, bool &berhasil);
void inOrder(adrNode root);
void preOrder(adrNode root);
void postOrder(adrNode root);
void reverseInOrder(adrNode root, int &rank);
adrNode findMax(adrNode root);
adrNode findMin(adrNode root);
int treeHeight(adrNode root);
int countNodes(adrNode root);
void updateNode(adrNode &root, string idPemain,int oldPoin, int newPoin, bool &berhasil);
void papanPeringkat(adrNode root);
void deleteNodesById(adrNode &root, string daftarId[], int daftarPoin[], int n);

#endif