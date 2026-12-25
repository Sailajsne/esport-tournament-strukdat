#include "bst.h"

static bool lebihKecil(int poin, const string &id, adrNode p) {
    return poin < p->info.poin || (poin == p->info.poin && id < p->info.id);
}

void createTree(adrNode &root) {
    root = Nil;
}

bool isEmpty(adrNode root) {
    return root == Nil;
}

void insertNode(adrNode &root, InfoRank x) {
    if (root == Nil) {
        root = createNode(x);
    } else if (x.poin < root->info.poin ||
               (x.poin == root->info.poin && x.id < root->info.id)) {
        insertNode(root->left, x);
    } else {
        insertNode(root->right, x);
    }
}

adrNode searchNode(adrNode root, int key, string idPemain) {
    if (root == Nil) return Nil;
    if (key == root->info.poin && idPemain == root->info.id) return root;
    if (key < root->info.poin ||
        (key == root->info.poin && idPemain < root->info.id))
        return searchNode(root->left, key, idPemain);
    return searchNode(root->right, key, idPemain);
}

void deleteNode(adrNode &root, int key, string idPemain, bool &berhasil) {
    if (root == Nil) {
        berhasil = false;
    } else if (key == root->info.poin && idPemain == root->info.id) {
        if (root->left == Nil || root->right == Nil) {
            adrNode hapus = root;
            root = (root->left != Nil) ? root->left : root->right;
            delete hapus;
        } else {
            adrNode s = findMin(root->right);
            root->info = s->info;
            deleteNode(root->right, s->info.poin, s->info.id, berhasil);
        }
        berhasil = true;
    } else if (key < root->info.poin ||
               (key == root->info.poin && idPemain < root->info.id)) {
        deleteNode(root->left, key, idPemain, berhasil);
    } else {
        deleteNode(root->right, key, idPemain, berhasil);
    }
}

void updateNode(adrNode &root, string idPemain, int oldPoin, int newPoin, bool &berhasil) {
    adrNode p = searchNode(root, oldPoin, idPemain);
    berhasil = false;
    if (p != Nil) {
        InfoRank x = p->info;
        deleteNode(root, oldPoin, idPemain, berhasil);
        x.poin = newPoin;
        insertNode(root, x);
    }
}

void reverseInOrder(adrNode root, int &rank) {
    if (root != Nil) {
        reverseInOrder(root->right, rank);
        rank++;
        cout << rank << ". " << root->info.nickname << " (" << root->info.namaTim
             << ") - " << root->info.poin << endl;
        reverseInOrder(root->left, rank);
    }
}

static void cetakNode(adrNode p) {
    cout << p->info.id << " | " << p->info.nickname << " | "
         << p->info.namaTim << " | " << p->info.poin << endl;
}

void inOrder(adrNode root) {
    if (root != Nil) {
        inOrder(root->left);
        cetakNode(root);
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    if (root != Nil) {
        cetakNode(root);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    if (root != Nil) {
        postOrder(root->left);
        postOrder(root->right);
        cetakNode(root);
    }
}

void reverseInOrder(adrNode root, int &rank) {
    if (root != Nil) {
        reverseInOrder(root->right, rank);
        rank++;
        cout << rank << ". ";
        cetakNode(root);
        reverseInOrder(root->left, rank);
    }
}

adrNode findMax(adrNode root) {
    if (root == Nil || root->right == Nil) {
        return root;
    }
    return findMax(root->right);
}

adrNode findMin(adrNode root) {
    if (root == Nil || root->left == Nil) {
        return root;
    }
    return findMin(root->left);
}

int treeHeight(adrNode root) {
    if (root == Nil) {
        return -1;
    }
    int kiri = treeHeight(root->left);
    int kanan = treeHeight(root->right);
    return 1 + (kiri > kanan ? kiri : kanan);
}

int countNodes(adrNode root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void updateNode(adrNode &root, string idPemain, int oldPoin, int newPoin, bool &berhasil) {
    adrNode p = searchNode(root, oldPoin, idPemain);
    berhasil = false;
    if (p != Nil) {
        InfoRank x = p->info;
        deleteNode(root, oldPoin, idPemain, berhasil);
        x.poin = newPoin;
        insertNode(root, x);
    }
}

void papanPeringkat(adrNode root) {
    if (isEmpty(root)) {
        cout << "Belum ada pemain." << endl;
    } else {
        int rank = 0;
        cout << "=== PAPAN PERINGKAT ===" << endl;
        reverseInOrder(root, rank);
    }
}

void deleteNodesById(adrNode &root, string daftarId[], int daftarPoin[], int n) {
    bool berhasil;
    for (int i = 0; i < n; i++) {
        deleteNode(root, daftarPoin[i], daftarId[i], berhasil);
    }
}