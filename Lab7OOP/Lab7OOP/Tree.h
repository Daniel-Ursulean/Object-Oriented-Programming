#pragma once
#include <iostream>
#define csize 10

template <class T>
class Tree 
{
public:
    struct Node {
        T value;
        Node* child[csize] = { nullptr };
        int ccount;
        Node(T val) : value(val), ccount(0) {}
    };
    Node* root;

public:
    Tree() : root(nullptr) {}
    ~Tree() { delete_node(root); }

    T get_value(Node* node)
    {
        return node->value;
    }

    Node* add_node(Node* parent, T value) 
    {
        Node* newNode = new Node(value);
        if (!parent) {
            if (!root) 
                root = newNode;
        }
        else 
        {
            if (parent->ccount < csize)
                parent->child[parent->ccount++] = newNode;
        }
        return newNode;
    }

    Node* get_node(Node* parent, int index) 
    {
        if (parent == nullptr)
            return root;
        else
            return parent->child[index];
    }

    void insert(Node* parent, int index, T value) 
    {
        if (!parent) 
            return;
        Node* newNode = new Node(value);

        if (parent->ccount >= csize)
            return;
        for (int i = parent-> ccount - 1; i > index; --i) {
            parent->child[i] = parent->child[i - 1];
        }
        parent->child[index] = newNode;
    }

    void delete_node(Node* node) 
    {
        if (!node) 
            return;
        for (int i = 0; i < node->ccount; ++i) 
            delete_node(node->child[i]);
        delete node;
        if (node == root) 
            root = nullptr;
    }

    Node* find(Node* start, bool (*compare)(T, T), T target) {
        if (!start) 
            start = root;

        if (compare(start->value, target)) 
            return start;

        for (int i = 0; i < start->ccount; ++i)
        {
            Node* result = find(start->child[i], compare, target);
            if (result)
                return result;
        }
        return nullptr;
    }

    void sort(Node* node, bool (*callback)(T, T) = nullptr)
    {
        if (!node || node->ccount < 2)
            return;

        for (int i = 0; i < node->ccount - 1; ++i)
        {
            for (int j = i; j < node->ccount; ++j)
            {
                bool swap = false;
                if (callback)
                {
                    swap = callback(node->child[j]->value, node->child[i]->value);
                }
                else
                {
                    swap = node->child[j]->value < node->child[i]->value;
                }

                if (swap)
                {
                    Node* aux = node->child[j];
                    node->child[j] = node->child[i];
                    node->child[i] = aux;
                }
            }
        }
    }

    int count(Node* node) 
    {
        if (node == nullptr)
            return 0;
        int c = 1;
        for(int i=0; i < node->ccount; ++i)
            c = count(node->child[i]);
        return c;
    }   
};
