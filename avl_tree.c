#include <stdio.h>
#include <stdlib.h>

// Represents a single node in the AVL tree
typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
    int height; 
} Node;

// Returns the greater of two integers
int max_int(int a, int b) {
    return (a > b) ? a : b;
}


int get_height(Node *n) {
    return (n == NULL) ? 0 : n->height;
}

// Allocates and initializes a new AVL node
Node *create_node(int key) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1; 
    return node;
}

// Calculates the balance factor: left height minus right height

int get_balance(Node *n) {
    if (n == NULL) {
        return 0;
    }
    return get_height(n->left) - get_height(n->right);
}


Node *rotate_right(Node *y) {
    Node *x = y->left;
    Node *t2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = t2;

    // Update heights bottom-up 
    y->height = max_int(get_height(y->left), get_height(y->right)) + 1;
    x->height = max_int(get_height(x->left), get_height(x->right)) + 1;

    return x; 
}


Node *rotate_left(Node *x) {
    Node *y = x->right;
    Node *t2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = t2;

    // Update heights bottom-up
    x->height = max_int(get_height(x->left), get_height(x->right)) + 1;
    y->height = max_int(get_height(y->left), get_height(y->right)) + 1;

    return y; 
}

// Inserts a key into the AVL tree and rebalances if needed
Node *insert_node(Node *node, int key) {
    
    if (node == NULL) {
        return create_node(key);
    }

    if (key < node->key) {
        node->left = insert_node(node->left, key);
    } else if (key > node->key) {
        node->right = insert_node(node->right, key);
    } else {
        // Duplicate keys are ignored in this implementation
        return node;
    }

    node->height = max_int(get_height(node->left), get_height(node->right)) + 1;

  
    int balance = get_balance(node);

    // Case 1: Left-Left (LL) -> single right rotation
    if (balance > 1 && key < node->left->key) {
        return rotate_right(node);
    }

    // Case 2: Right-Right (RR) -> single left rotation
    if (balance < -1 && key > node->right->key) {
        return rotate_left(node);
    }

    // Case 3: Left-Right (LR) -> left rotate child, then right rotate node
    if (balance > 1 && key > node->left->key) {
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }

    // Case 4: Right-Left (RL) -> right rotate child, then left rotate node
    if (balance < -1 && key < node->right->key) {
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    // Node is already balanced
    return node;
}

// Prints keys in ascending order (Left -> Root -> Right)
void print_inorder(Node *root) {
    if (root == NULL) {
        return;
    }
    print_inorder(root->left);
    printf("%d ", root->key);
    print_inorder(root->right);
}

// Frees all allocated nodes to avoid memory leaks
void free_tree(Node *root) {
    if (root == NULL) {
        return;
    }
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;

    // Initial sequence from the assignment
    int initial_keys[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    size_t n = sizeof(initial_keys) / sizeof(initial_keys[0]);

    for (size_t i = 0; i < n; i++) {
        root = insert_node(root, initial_keys[i]);
    }

    printf("Inorder after initial sequence: ");
    print_inorder(root);
    printf("\nRoot key: %d\n", root->key);

    root = insert_node(root, 44);

    printf("Inorder after inserting 44: ");
    print_inorder(root);
    printf("\nRoot key: %d\n", root->key);

    free_tree(root);
    return 0;
}
