#ifndef AVLBST_H
#define AVLBST_H

#include <iostream>
#include <exception>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include "bst.h"

struct KeyError { };

/**
* A special kind of node for an AVL tree, which adds the balance as a data member, plus
* other additional helper functions. You do NOT need to implement any functionality or
* add additional data members or helper functions.
*/
template <typename Key, typename Value>
class AVLNode : public Node<Key, Value>
{
public:
    // Constructor/destructor.
    AVLNode(const Key& key, const Value& value, AVLNode<Key, Value>* parent);
    virtual ~AVLNode();

    // Getter/setter for the node's height.
    int8_t getBalance () const;
    void setBalance (int8_t balance);
    void updateBalance(int8_t diff);

    // Getters for parent, left, and right. These need to be redefined since they
    // return pointers to AVLNodes - not plain Nodes. See the Node class in bst.h
    // for more information.
    virtual AVLNode<Key, Value>* getParent() const override;
    virtual AVLNode<Key, Value>* getLeft() const override;
    virtual AVLNode<Key, Value>* getRight() const override;

protected:
    int8_t balance_;    // effectively a signed char


};

/*
  -------------------------------------------------
  Begin implementations for the AVLNode class.
  -------------------------------------------------
*/

/**
* An explicit constructor to initialize the elements by calling the base class constructor
*/
template<class Key, class Value>
AVLNode<Key, Value>::AVLNode(const Key& key, const Value& value, AVLNode<Key, Value> *parent) :
    Node<Key, Value>(key, value, parent), balance_(0)
{

}

/**
* A destructor which does nothing.
*/
template<class Key, class Value>
AVLNode<Key, Value>::~AVLNode()
{

}

/**
* A getter for the balance of a AVLNode.
*/
template<class Key, class Value>
int8_t AVLNode<Key, Value>::getBalance() const
{
    return balance_;
}

/**
* A setter for the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::setBalance(int8_t balance)
{
    balance_ = balance;
}

/**
* Adds diff to the balance of a AVLNode.
*/
template<class Key, class Value>
void AVLNode<Key, Value>::updateBalance(int8_t diff)
{
    balance_ += diff;
}

/**
* An overridden function for getting the parent since a static_cast is necessary to make sure
* that our node is a AVLNode.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getParent() const
{
    return static_cast<AVLNode<Key, Value>*>(this->parent_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getLeft() const
{
    return static_cast<AVLNode<Key, Value>*>(this->left_);
}

/**
* Overridden for the same reasons as above.
*/
template<class Key, class Value>
AVLNode<Key, Value> *AVLNode<Key, Value>::getRight() const
{
    return static_cast<AVLNode<Key, Value>*>(this->right_);
}


/*
  -----------------------------------------------
  End implementations for the AVLNode class.
  -----------------------------------------------
*/


template <class Key, class Value>
class AVLTree : public BinarySearchTree<Key, Value>
{
public:
    virtual void insert (const std::pair<const Key, Value> &new_item); // TODO
    virtual void remove(const Key& key);  // TODO
protected:
    virtual void nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2);

    // Add helper functions here
    using BST = BinarySearchTree<Key, Value>;
    static AVLNode<Key, Value>* asAVL(Node<Key, Value>* n);
    static const AVLNode<Key, Value>* asAVL(const Node<Key, Value>* n);

    //rotate left & right
    void rotate_left(AVLNode<Key, Value>* n);
    void rotate_right(AVLNode<Key, Value>* n);

    //rebalance 
    AVLNode<Key, Value>* rebalance(AVLNode<Key, Value>* n);

    //height
    static int height(Node<Key, Value>* n);
    static int balance_of(Node<Key, Value>* n);
};

template<class Key, class Value>
int AVLTree<Key, Value>::height(Node<Key, Value>* n){
  if(n == nullptr) return 0;

  int lh = height(n->getLeft());
  int rh = height(n->getRight());
  int mx = lh;

  if(rh > mx) mx = rh;
  return 1 + mx;
}

template<class Key, class Value>
int AVLTree<Key, Value>::balance_of(Node<Key, Value>* n){
  return height(n->getLeft()) - height(n->getRight());
}

template<class Key, class Value>
AVLNode<Key, Value>* AVLTree<Key, Value>::asAVL(Node<Key, Value>* n){
  return static_cast<AVLNode<Key, Value>*>(n);
}

template<class Key, class Value>
const AVLNode<Key, Value>* AVLTree<Key, Value>::asAVL(const Node<Key, Value>* n){
  return static_cast<const AVLNode<Key, Value>*>(n);
}

//rotate left
template<class Key, class Value> 
void AVLTree<Key, Value>::rotate_left(AVLNode<Key, Value>* n){

  if(!n) return;
  AVLNode<Key, Value>* y = n->getRight();
  if(!y) return;

  AVLNode<Key, Value>* P = n->getParent();
  AVLNode<Key, Value>* B = y->getLeft();

  //move B to n's spot
  n->setRight(B);
  if(B) B->setParent(n);

  //y takes n's place
  y->setParent(P);
  if(!P){
    this->root_ = y;

  }else if(n == P->getLeft()){
    P->setLeft(y);

  }else{
    P->setRight(y);
  }

  y->setLeft(n);
  n->setParent(y);

}

//rotate right
template<class Key, class Value> 
void AVLTree<Key, Value>::rotate_right(AVLNode<Key, Value>* n){ //rewrite / fix it 

  if(!n) return;
  AVLNode<Key, Value>* y = n->getLeft();
  if(!y) return;

  AVLNode<Key, Value>* P = n->getParent();
  AVLNode<Key, Value>* B = y->getRight();

  //move B to n's spot
  n->setLeft(B);
  if(B) B->setParent(n);

  //y takes n's place
  y->setParent(P);
  if(!P){
    this->root_ = y;

  }else if(n == P->getRight()){
    P->setRight(y);

  }else{
    P->setLeft(y);
  }
  
  y->setRight(n);
  n->setParent(y);

}

//rebalance
template<class Key, class Value>
AVLNode<Key, Value>* AVLTree<Key, Value>::rebalance(AVLNode<Key, Value>* n){
  if(!n) return n;

  int bf = balance_of(n);

  //left heavy
  if(bf > 1){
    if(balance_of(n->getLeft()) < 0)
      rotate_left(n->getLeft());
    rotate_right(n);
    return asAVL(n->getParent());
  }

  //right heavy
  if(bf < -1){
    if(balance_of(n->getRight()) > 0)
      rotate_right(n->getRight());
    rotate_left(n);
    return asAVL(n->getParent());
  }
  return n;
}


/*
 * Recall: If key is already in the tree, you should 
 * overwrite the current value with the updated value.
 */
template<class Key, class Value>
void AVLTree<Key, Value>::insert (const std::pair<const Key, Value> &new_item)
{
    // TODO X
  
  //empty case
  if(this->root_ == nullptr){
    this->root_ = new AVLNode<Key, Value>(new_item.first, new_item.second, nullptr);
    return;
  }

  //if key already in tree overwrite 
  Node<Key, Value>* current = this->root_;
  Node<Key, Value>* parent = nullptr;

  while(current){
    parent = current;
    if(new_item.first < current->getKey()) current = current->getLeft();
    else if(new_item.first > current->getKey()) current = current->getRight();
    else{
      current->setValue(new_item.second);
      return;
    }
  }

  //add key to tree
  AVLNode<Key, Value>* node = new AVLNode<Key, Value>(new_item.first, new_item.second, asAVL(parent));
  if(new_item.first < parent->getKey()) parent->setLeft(node);
  else  parent->setRight(node);
  
  //rebalance
  for(AVLNode<Key, Value>* p = node->getParent(); p != nullptr;){
    AVLNode<Key, Value>* top = rebalance(p);
    p = asAVL(top->getParent());
  }
}

/*
 * Recall: The writeup specifies that if a node has 2 children you
 * should swap with the predecessor and then remove.
 */
template<class Key, class Value>
void AVLTree<Key, Value>:: remove(const Key& key)
{
    // TODO

    //target
    AVLNode<Key, Value>* target = asAVL(this->internalFind(key));
  
    //empty
    if(!target) return;

    //if 2 children swap with predecessor
    if(target->getLeft() && target->getRight()){
      AVLNode<Key, Value>* pred = asAVL(BST::predecessor(target));
      this->nodeSwap(target, pred);
    }  

    //0 or 1 child
    AVLNode<Key, Value>* child = target->getLeft();
    if(child == nullptr) child = target->getRight();

    AVLNode<Key, Value>* parent = target->getParent();

  if(child) child->setParent(parent);

  if(!parent){
    this->root_ = child;
  }else if(target == parent->getLeft()){
    parent->setLeft(child);
  }else{
    parent->setRight(child);
  }

  delete target;

  //rebalance
  for(AVLNode<Key, Value>* p = parent; p != nullptr;){
    AVLNode<Key, Value>* top = rebalance(p);
    p = top ? asAVL(top->getParent()) : nullptr;
  }
}

template<class Key, class Value>
void AVLTree<Key, Value>::nodeSwap( AVLNode<Key,Value>* n1, AVLNode<Key,Value>* n2)
{
    BinarySearchTree<Key, Value>::nodeSwap(n1, n2);
    int8_t tempB = n1->getBalance();
    n1->setBalance(n2->getBalance());
    n2->setBalance(tempB);
}


#endif
