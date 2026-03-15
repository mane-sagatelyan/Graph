#ifndef DISJOINTSET_H
#define DISJOINTSET_H
#include "Graph.h"

template <typename T>
class DisjointSet {
public:
    static Node<T>* makeSet(Node<T>* node) {
        node->parent = node;
        node->rank = 0;
        return node;
    }

    static Node<T>* findSet(Node<T>* node) {
        if (node->parent != node) {
            node->parent = findSet(node->parent);
        }
        return node->parent;
    }

    static void unionSet(Node<T>* n1, Node<T>* n2) {
        Node<T>* root1 = findSet(n1);
        Node<T>* root2 = findSet(n2);

        if (root1->rank < root2->rank) {
            root1->parent = root2;
        } else if (root1->rank > root2->rank) {
            root2->parent = root1;
        } else {
            root2->parent = root1;
            root1->rank++;
        }
    }

    static void link_by_rank(Node<T>* n1, Node<T>* n2) {
        Node<T>* n1_parent = findSet(n1);
        Node<T>* n2_parent = findSet(n2);

        n2_parent->parent = n1_parent;
    }
};
#endif //DISJOINTSET_H
