#ifndef RECCHECK
//if you want to add any #includes like <iostream> you must do them here (before the next endif)
#include <algorithm>
#include <iostream>
#endif

#include "equal-paths.h"
using namespace std;


// You may add any prototypes of helper functions here
static int sub_tree(Node* root);

bool equalPaths(Node * root)
{
    // Add your code below
    if(!root) return true; //empty
    return sub_tree(root) != -1;
}

//helper function: check the sub-tree height
static int sub_tree(Node* root){
  if(!root) return 0;

  int L = sub_tree(root->left);
  if (L == -1) return -1;
  int R = sub_tree(root->right);
  if (R == -1) return -1;

  //if both children exist but L != R 
  if (root->left && root->right && L != R) return -1;
  return 1 + max(L, R); //pick the higher H add 1 for the root
}
