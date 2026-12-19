#include <stdio.h>
#include <stdlib.h>

typedef struct Tree{
    int data;
    struct Tree *left;
    struct Tree *right;
} Tree;

Tree *create(int data){
    Tree *leaf = (Tree *)malloc(sizeof(Tree));
    leaf->data = data;
    leaf->left = NULL;
    leaf->right = NULL;

    return leaf;
}

Tree *find(Tree *root, int data){
    if(root == NULL){
        printf("bulunamadi.\n");
    }
    if(data > root->data){
        root = find(root->right, data);
    } else if(data < root->data){
        root = find(root->left, data);
    } else{
        return root;
    }
}

Tree *findMax(Tree *root){
    if (root != NULL && root->right != NULL){
        root = findMax(root->right);
    }
    return root;
}

Tree *insert(Tree *root, int data){
    if(root == NULL){
        root = create(data);
    }
    if(data < root->data){
        root->left = insert(root->left, data);
    } else if(data > root->data){
        root->right = insert(root->right, data);
    }
    return root;
}

Tree *deleteNode(Tree *root, int data){
    if(root == NULL){
        return NULL;
    }
    if(data < root->data){
        root->left = deleteNode(root->left, data);
    } else if( data > root->data){
        root->right = deleteNode(root->right, data);
    } else{
        if(root->left && root->right){
            Tree *temp = findMax(root->left);
            root->data = temp->data;
            root->left = deleteNode(root->left, temp->data);
        } else{
            if(root->left == NULL && root->right == NULL){
                free(root);
                return NULL;
            } else if(root->left != NULL){
                Tree *temp = root;
                root = root->left;
                free(temp);
            } else{
                Tree *temp = root;
                root = root->right;
                free(temp);
            }
        }
    }
    return root;
}

void print(Tree *root){
  if(root == NULL){
    return;
  }
  print(root->left);
  printf("%d ", root->data);
  print(root->right);
}

int main(){
    
    Tree *root = NULL; // Mutlaka NULL ile başlatılmalı

    root = insert(root, 5);
    root = insert(root, 3);
    root = insert(root, 7);
    root = insert(root, 1);
    root = insert(root, 4);

    printf("Agac (In-Order): ");
    print(root);
    printf("\n");

    root = deleteNode(root, 3);

    printf("3 silindikten sonra: ");
    print(root);
    printf("\n");

    return 0;
}