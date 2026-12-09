#include<stdio.h>
#include<stdlib.h>

struct binarytree{
    int data;
    struct binarytree *left;
    struct binarytree *right;
};

typedef struct binarytree *node;
node root = NULL;
void create(int x){
    root->data = x;
    node *left = NULL;
    node *right = NULL;
} 

void insert(node root,int x){
    if(root==NULL){
        return create(x);
    }
    if(x>root->data){
        root->right=insert(root->right,x);
    }
    root->left = insert(root->left,x);
}
void search(node root,int a){
    
}