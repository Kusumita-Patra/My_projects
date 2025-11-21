#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define A 0.5

typedef struct wtree {
    int data;
    int weight;
    struct wtree *left, *right;
} wbtree;


int rotation_happened = 0; // global flag to track rotations 

/*--------------------------------
   Utility Functions
--------------------------------*/

int weight(wbtree *root) { return root ? root->weight : 0; }

int getHeight(wbtree *root) {
    if (!root) return 0;
    int lh = getHeight(root->left);
    int rh = getHeight(root->right);
    return (lh > rh ? lh : rh) + 1;
}


/*--------------------------------
   Display Tree 
--------------------------------*/

void printLevel(wbtree *root, int level, int maxDepth, int space) {
    if (root == NULL) {
        int gap = (int)pow(2, maxDepth - level + 2) * space;
        for (int i = 0; i < gap; i++) printf(" ");
        return;
    }

    if (level == 1) {
        printf("%d(w=%d)", root->data, root->weight);
        int gap = (int)pow(2, maxDepth) * space;
        for (int i = 0; i < gap; i++) printf(" ");
    } 
    else if (level > 1) {
        printLevel(root->left, level - 1, maxDepth, space);
        printLevel(root->right, level - 1, maxDepth, space);
    }
}

void printTree(wbtree *root) {
    if (root == NULL) {
        printf("(empty tree)\n");
        return;
    }

    int h = getHeight(root);
    int space = 3;  // smaller = tighter layout; 

    for (int i = 1; i <= h; i++) {
        int leading = (int)pow(2, h - i) * space;
        for (int j = 0; j < leading; j++) printf(" ");
        printLevel(root, i, h - i, space);
        printf("\n\n");
    }
}


/*--------------------------------
   Rotations
--------------------------------*/

wbtree *rotate_left(wbtree *x) {
    printf("[Rotate LEFT at %d]\n", x->data);
    rotation_happened = 1; //  rotation occurred

    wbtree *y = x->right;
    x->right = y->left;
    y->left = x;
    
    x->weight = 1 + weight(x->left) + weight(x->right);
    y->weight = 1 + weight(y->left) + weight(y->right);

    return y;
}

wbtree *rotate_right(wbtree *y) {
    printf("[Rotate RIGHT at %d]\n", y->data);
    rotation_happened = 1; 

    wbtree *x = y->left;
    y->left = x->right;
    x->right = y;
    
    y->weight = 1 + weight(y->left) + weight(y->right);
    x->weight = 1 + weight(x->left) + weight(x->right);

    return x;
}

/*--------------------------------
   Balance
--------------------------------*/

wbtree *balance(wbtree *root) {
    if (!root) return NULL;

    rotation_happened = 0; // reset 

    if (weight(root->left) > A * weight(root->right) + 1) {
        if (root->left && weight(root->left->right) > weight(root->left->left))
        {
            root->left = rotate_left(root->left);
            printTree(root);
            printf("--------------------------------\n");
        }
        root = rotate_right(root);
        printTree(root);
        printf("--------------------------------\n");
    } 
    else if (weight(root->right) > A * weight(root->left) + 1) {
        if (root->right && weight(root->right->left) > weight(root->right->right))
        {
            root->right = rotate_right(root->right);
            printTree(root);
            printf("--------------------------------\n");
        }
        root = rotate_left(root);
        printTree(root);
        printf("--------------------------------\n");
    }

    root->weight = 1 + weight(root->left) + weight(root->right);
    return root;
}


/*--------------------------------
    Insert
--------------------------------*/



wbtree *create(int key) {
    wbtree *node = (wbtree *)malloc(sizeof(wbtree));
    node->data = key;
    node->left = node->right = NULL;
    node->weight = 1;
    return node;
}

wbtree *Insert(wbtree *root, int key) {
    if (!root)
        return create(key);

    if (key < root->data)
        root->left = Insert(root->left, key);
    else if (key > root->data)
        root->right = Insert(root->right, key);

    root->weight = 1 + weight(root->left) + weight(root->right);
    
    return root;
}

/*--------------------------------
   Balance & Delete (fixed)
--------------------------------*/
int minValue(wbtree *root)
{
    if(root->left == NULL)
        return root->data;
    return minValue(root->left);
}

wbtree *deleteNode(wbtree *root, int key)
{
    if(root == NULL)
        return NULL;
    
    if(key < root->data) {
        root->left = deleteNode(root->left, key);
    }
    else if(key > root->data) {
        root->right = deleteNode(root->right, key);
    }
    else
    {
        // node found
        if(root->left == NULL)
        {
            wbtree *temp = root->right;
            free(root);
            return temp; // child's weight is already correct
        }
        
        if(root->right ==  NULL)
        {
            wbtree *temp = root->left;
            free(root);
            return temp;
        }

        // two children: replace with inorder successor (min of right)
        int min_larger = minValue(root->right);
        root->data = min_larger;
        root->right = deleteNode(root->right, min_larger);
    }

    //update weight before balancing
    root->weight = 1 + weight(root->left) + weight(root->right);
    return balance(root);
}

/*--------------------------------
  Search
--------------------------------*/

int Search(int num, wbtree* root)
{
    if(root == NULL)
        return 0;

    if(root->data == num)
    {
        printf("Element found\n");
        if(root->left == NULL && root->right == NULL)
            printf("It is a leaf node\n");
        else if(root->left == NULL)
            printf("It has a right child with a value %d\n", root->right->data);
        else if(root->right == NULL)
            printf("It has a left child with a value %d\n", root->left->data);
        else
            printf("It has %d as left and %d as right child\n",root->left->data, root->right->data);

        return 1 ;
    }
    if(Search(num, root->left))
        return 1;
    if(Search(num, root->right))
        return 1;
    return 0;
    
}
/*--------------------------------
   Traversal
--------------------------------*/
void in_order(wbtree *root)
{
    if(root == NULL)
        return;
    in_order(root->left);
    printf("%d(w=%d)  ",root->data, root->weight);
    in_order(root->right);

}
void pre_order(wbtree *root)
{
    if(root == NULL)
        return;
    printf("%d(w=%d)  ",root->data, root->weight);
    in_order(root->left);
    pre_order(root->right);

}
void post_order(wbtree *root)
{
    if(root == NULL)
        return;
    post_order(root->left);
    post_order(root->right);
    printf("%d(w=%d)  ",root->data, root->weight);

}
/*--------------------------------
   Main
--------------------------------*/

int main() {
    wbtree *root = NULL;
    int n, ele;

    int a, f=0,s;
    do
    {
        printf("Enter\n1(Insert)\n2(Delete)\n3(Search)\n4(Traversal)\n5(exit): ");
        if (scanf("%d",&a) != 1) break;
        switch(a)
        {
            case 1:
                printf("Enter number of elements: ");
                scanf("%d", &n);

                    int *arr = (int *)malloc(n * sizeof(int));
                    printf("Enter the elements: ");
                    for (int i = 0; i < n; i++)
                        scanf("%d", &arr[i]);
                
                    for (int i = 0; i < n; i++) {
                        printf("\nAfter inserting %d (before balancing):\n", arr[i]);
                        root = Insert(root, arr[i]);
                        printTree(root);

                        //balance
                        root = balance(root);

                        if (rotation_happened) {
                            printf("After balancing (rotation occurred):\n");
                            printTree(root);
                        } else {
                            printf("Tree already balanced (no rotation).\n");
                        }

                        printf("================================\n");
                    } 
                
                    free(arr);
                
                break;

            case 2:
                if(root == NULL)
                    printf("No element is present\n");
                else
                {
                    printf("Enter the element to be deleted: ");
                    scanf("%d",&ele);

                    printf("The tree after deletion of %d:\n",ele);
                    root = deleteNode(root, ele);
                    printTree(root);
                    printf("================================\n");

                }
                break;
            case 3:

                if(root == NULL)
                {
                    printf("Tree is empty\n");
                    break;
                }
                
                printf("Enter the element to be searched:");
                scanf("%d",&ele);
                s= Search(ele,root);
                if(s==0)
                printf("Element not present in the tree\n");
                break;

            case 4:
            
                if(root == NULL)
                {
                    printf("Tree is empty\n");
                    break;
                }

                printf("The in_order sequence is : ");
                in_order(root);
                printf("\n");

                printf("The pre_order sequence is : ");
                pre_order(root);
                printf("\n");

                printf("The post_order sequence is : ");
                post_order(root);
                printf("\n");

                break;
            case 5:
                f=1;
                printf("Exiting.....\n");
                break;

            default:
                printf("Wrong number entered. Try again !!\n");
                break;
        }
    } while (f!=1);
    
    return 0;
}
