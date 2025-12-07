#include <bits/stdc++.h>
using namespace std;

// Couleurs
enum Color { RED, BLACK };

struct RBNode {
    int key;
    Color color;
    RBNode *left, *right, *parent;
    RBNode(int k = 0) : key(k), color(RED), left(nullptr), right(nullptr), parent(nullptr) {}
};

struct RBTree {
    RBNode *root;
    RBNode *nil; // sentinel

    RBTree() {
        nil = new RBNode();
        nil->color = BLACK;
        nil->left = nil->right = nil->parent = nil;
        root = nil;
    }

    ~RBTree() {
        // simple postorder delete (could be expensive for 2M nodes, but fine)
        destroy(root);
        delete nil;
    }

    void destroy(RBNode* x) {
        if (x == nil) return;
        destroy(x->left);
        destroy(x->right);
        delete x;
    }

    // utility: left rotate around x
    void leftRotate(RBNode* x) {
        RBNode* y = x->right;
        x->right = y->left;
        if (y->left != nil) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil) root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    // utility: right rotate around x
    void rightRotate(RBNode* x) {
        RBNode* y = x->left;
        x->left = y->right;
        if (y->right != nil) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == nil) root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    // Insert key (standard RB-INSERT)
    void insert(int key) {
        RBNode* z = new RBNode(key);
        z->left = z->right = z->parent = nil;
        RBNode* y = nil;
        RBNode* x = root;
        while (x != nil) {
            y = x;
            if (z->key < x->key) x = x->left;
            else x = x->right;
        }
        z->parent = y;
        if (y == nil) root = z;
        else if (z->key < y->key) y->left = z;
        else y->right = z;
        z->left = z->right = nil;
        z->color = RED;
        insertFixup(z);
    }

    // RB-INSERT-FIXUP
    void insertFixup(RBNode* z) {
        while (z->parent->color == RED) {
            if (z->parent == z->parent->parent->left) {
                RBNode* y = z->parent->parent->right;
                if (y->color == RED) {
                    // Case 1
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        // Case 2
                        z = z->parent;
                        leftRotate(z);
                    }
                    // Case 3
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    rightRotate(z->parent->parent);
                }
            } else {
                // mirror case
                RBNode* y = z->parent->parent->left;
                if (y->color == RED) {
                    // Case 1
                    z->parent->color = BLACK;
                    y->color = BLACK;
                    z->parent->parent->color = RED;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        // Case 2
                        z = z->parent;
                        rightRotate(z);
                    }
                    // Case 3
                    z->parent->color = BLACK;
                    z->parent->parent->color = RED;
                    leftRotate(z->parent->parent);
                }
            }
        }
        root->color = BLACK;
    }

    // Search (returns pointer or nil)
    RBNode* searchNode(int key) const {
        RBNode* x = root;
        while (x != nil && x->key != key) {
            if (key < x->key) x = x->left;
            else x = x->right;
        }
        return x;
    }

    bool contains(int key) const {
        return searchNode(key) != nil;
    }

    // Transplant u with v (RB-TRANSPLANT)
    void transplant(RBNode* u, RBNode* v) {
        if (u->parent == nil) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        v->parent = u->parent;
    }

    // Tree minimum starting at x
    RBNode* treeMinimum(RBNode* x) const {
        while (x->left != nil) x = x->left;
        return x;
    }

    // Delete key (if exists)
    bool remove(int key) {
        RBNode* z = searchNode(key);
        if (z == nil) return false;
        RBNode* y = z;
        Color yOriginalColor = y->color;
        RBNode* x;
        if (z->left == nil) {
            x = z->right;
            transplant(z, z->right);
        } else if (z->right == nil) {
            x = z->left;
            transplant(z, z->left);
        } else {
            y = treeMinimum(z->right);
            yOriginalColor = y->color;
            x = y->right;
            if (y->parent == z) {
                x->parent = y;
            } else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }
            transplant(z, y);
            y->left = z->left;
            y->left->parent = y;
            y->color = z->color;
        }
        delete z;
        if (yOriginalColor == BLACK) deleteFixup(x);
        return true;
    }

    // RB-DELETE-FIXUP
    void deleteFixup(RBNode* x) {
        while (x != root && x->color == BLACK) {
            if (x == x->parent->left) {
                RBNode* w = x->parent->right;
                if (w->color == RED) {
                    // case 1
                    w->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    w = x->parent->right;
                }
                if (w->left->color == BLACK && w->right->color == BLACK) {
                    // case 2
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->right->color == BLACK) {
                        // case 3
                        w->left->color = BLACK;
                        w->color = RED;
                        rightRotate(w);
                        w = x->parent->right;
                    }
                    // case 4
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->right->color = BLACK;
                    leftRotate(x->parent);
                    x = root;
                }
            } else {
                // mirror
                RBNode* w = x->parent->left;
                if (w->color == RED) {
                    // case 1
                    w->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    w = x->parent->left;
                }
                if (w->right->color == BLACK && w->left->color == BLACK) {
                    // case 2
                    w->color = RED;
                    x = x->parent;
                } else {
                    if (w->left->color == BLACK) {
                        // case 3
                        w->right->color = BLACK;
                        w->color = RED;
                        leftRotate(w);
                        w = x->parent->left;
                    }
                    // case 4
                    w->color = x->parent->color;
                    x->parent->color = BLACK;
                    w->left->color = BLACK;
                    rightRotate(x->parent);
                    x = root;
                }
            }
        }
        x->color = BLACK;
    }

    // Inorder traversal (optionally limited)
    void inorderPrint(size_t limit = 100) const {
        size_t printed = 0;
        inorderHelper(root, printed, limit);
        if (printed == 0) cout << "(arbre vide)\n";
        else cout << "\n";
    }

    void inorderHelper(RBNode* x, size_t &printed, size_t limit) const {
        if (x == nil || printed >= limit) return;
        inorderHelper(x->left, printed, limit);
        if (printed < limit) {
            cout << x->key << (x->color==RED ? "R " : "B ");
            printed++;
            if (printed % 20 == 0) cout << "\n";
        }
        inorderHelper(x->right, printed, limit);
    }

    // Print basic stats: height (approx), size
    size_t size() const {
        return countNodes(root);
    }

    size_t countNodes(RBNode* x) const {
        if (x == nil) return 0;
        return 1 + countNodes(x->left) + countNodes(x->right);
    }

    int blackHeight() const {
        int h = 0;
        RBNode* x = root;
        while (x != nil) { if (x->color==BLACK) h++; x = x->left; }
        return h;
    }
};

// ------------------- Exemple d'utilisation et cas d'equilibrage -------------------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    RBTree tree;



    const int N = 4000000;
    cout << "\nInsertion de " << N << " entiers (sequentiel). .\n";


    // remplacez la boucle par un vecteur m�lang�.
    for (int i = 1; i <= N; ++i) {
        tree.insert(i);
        // optionnel : afficher progression toutes les 500k
        if (i % 500000 == 0) {
            cout << "  inseres: " << i << "\n";
        }
    }

    cout << "Apres insertion massive: taille = " << tree.size() << ", blackHeight(approx) = " << tree.blackHeight() << "\n";

    // Affichage limit�
    cout << "Affichage des 50 premiers elements (cle + couleur):\n";
    tree.inorderPrint(50);

    // Exemple recherche hautes performances
    cout << "Recherche de quelques cles : 1, " << N/2 << ", " << N << "\n";
    cout << "Contains 1? " << (tree.contains(1) ? "oui\n" : "non\n");
    cout << "Contains " << (N/2) << "? " << (tree.contains(N/2) ? "oui\n" : "non\n");
    cout << "Contains " << N << "? " << (tree.contains(N) ? "oui\n" : "non\n");

    // Exemple suppression massif (facultatif) - supprimer quelques valeurs
    cout << "Suppression de 1, " << N/2 << ", " << N << "\n";
    tree.remove(1);
    tree.remove(N/2);
    tree.remove(N);
    cout << "Apres suppressions ponctuelles, taille = " << tree.size() << "\n";

    return 0;
}
