#ifndef _BST_H
#define _BST_H

typedef struct node {
  char key[40];                 // key, NUL-terminated C string
  unsigned long count;          // how many nodes in this subtree including self
  long left;                    // file position of left child; -1L if none
  long right;                   // file position of right child; -1L if none
} node;

#endif
