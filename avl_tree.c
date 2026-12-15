#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int get_height(Node *n) {
    return (n == NULL) ? 0 : n->height;
}

int get_balance(Node *n) {
    return (n == NULL) ? 0 : get_height(n->left) - get_height(n->right);
}

Node *create_node(int key) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node *right_rotate(Node *y) {
    Node *x = y->left;
    Node *t2 = x->right;

    x->right = y;
    y->left = t2;

    y->height = 1 + max_int(get_height(y->left), get_height(y->right));
    x->height = 1 + max_int(get_height(x->left), get_height(x->right));

    return x;
}

Node *left_rotate(Node *x) {
    Node *y = x->right;
    Node *t2 = y->left;

    y->left = x;
    x->right = t2;

    x->height = 1 + max_int(get_height(x->left), get_height(x->right));
    y->height = 1 + max_int(get_height(y->left), get_height(y->right));

    return y;
}

Node *insert_avl(Node *node, int key) {
    if (node == NULL) {
        return create_node(key);
    }

    if (key < node->key) {
        node->left = insert_avl(node->left, key);
    } else if (key > node->key) {
        node->right = insert_avl(node->right, key);
    } else {
        return node;
    }

    node->height = 1 + max_int(get_height(node->left), get_height(node->right));
    int bf = get_balance(node);

    /* Left-Left (LL) */
    if (bf > 1 && key < node->left->key) {
        return right_rotate(node);
    }

    /* Right-Right (RR) */
    if (bf < -1 && key > node->right->key) {
        return left_rotate(node);
    }

    /* Left-Right (LR) */
    if (bf > 1 && key > node->left->key) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }

    /* Right-Left (RL) */
    if (bf < -1 && key < node->right->key) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    return node;
}

void print_inorder(Node *root) {
    if (root != NULL) {
        print_inorder(root->left);
        printf("%d(h=%d, bf=%d) ", root->key, root->height, get_balance(root));
        print_inorder(root->right);
    }
}

void free_tree(Node *root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

int main(void) {
    int initial[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    int count = (int)(sizeof(initial) / sizeof(initial[0]));
    Node *root = NULL;

    for (int i = 0; i < count; i++) {
        root = insert_avl(root, initial[i]);
    }

    printf("Before inserting 44 (inorder):\n");
    print_inorder(root);
    printf("\n\n");

    root = insert_avl(root, 44);
    printf("After inserting 44 and rebalancing (inorder):\n");
    print_inorder(root);
    printf("\nNew root: %d\n", root->key);

    free_tree(root);
    return 0;
}
