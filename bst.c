#include <stdio.h>
#include <stdlib.h>
struct Node
{
    struct Node *left;
    struct Node *parent;
    int data;
    struct Node *right;
};
struct Node *create_node(struct Node *left, struct Node *parent, int data, struct Node *right)
{
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL)
    {
        printf("THE MEMORY IS NOT CREATED YET\n");
        exit(0);
    }
    node->left = left;
    node->parent = parent;
    node->data = data;
    node->right = right;
    return node;
}
void addingLeft(struct Node *parent, struct Node *child)
{
    if (parent != NULL)
    {
        parent->left = child;
    }
    if (child != NULL)
    {
        child->parent = parent;
    }
}
void addingRight(struct Node *parent, struct Node *child)
{
    if (parent != NULL)
    {
        parent->right = child;
    }
    if (child != NULL)
    {
        child->parent = parent;
    }
}
struct Node *insert(struct Node *root, int data)
{
    struct Node *child=create_node(NULL,NULL,data,NULL);
    if(root==NULL){
        return child;
    }
    struct Node *current_node = root;
    struct Node *parent_node = NULL;
    while (current_node != NULL)
    {
        parent_node = current_node;
        if (current_node->data < child->data)
        {
            current_node = current_node->right;
        }
        else if (current_node->data > child->data)
        {
            current_node = current_node->left;
        }else{
            return root;//TO PREVENT THE DUPLICATION 
        }
    }
    if (parent_node->data < child->data)
    {
        addingRight(parent_node, child);
    }
    else if (parent_node->data > child->data)
    {
        addingLeft(parent_node, child);
    }
    return root;
}
void inOrderTraversing(struct Node *root)
{
    if (root == NULL)
    {
        return;
    }
    inOrderTraversing(root->left);
    printf("NODE:%d\t\t", root->data);
    inOrderTraversing(root->right);
}
struct Node *minimum(struct Node *root)
{
    if(root==NULL) return root;
    struct Node *target_node = root;
    while (target_node->left != NULL)
    {
        target_node = target_node->left;
    }
    return target_node;
}
void free_memory(struct Node *root)
{
    if (root == NULL)
    {
        return;
    }
    free_memory(root->left);
    free_memory(root->right);
    free(root);
}
struct Node *search(struct Node *root, int data)
{
    struct Node *target_node = root;
    while (target_node != NULL)
    {
        if (target_node->data == data)
        {
            break;
        }
        if (target_node->data < data)
        {
            target_node = target_node->right;
        }
        else if (target_node->data > data)
        {
            target_node = target_node->left;
        }
    }
    return target_node;
}
struct Node *delete_bst(struct Node *head, struct Node *node)
{
    if (head == NULL || node == NULL)
    {
        return head;
    }
    struct Node *child_node = node->left != NULL ? node->left : node->right;
    if (node->left == NULL || node->right == NULL)
    {
        if (node->parent != NULL)
        {
            if (node == node->parent->left)
            {
                node->parent->left = child_node;
            }
            else if (node == node->parent->right)
            {
                node->parent->right = child_node;
            }
            if (child_node != NULL)
            {
                child_node->parent = node->parent;
            }
            free(node);
            return head;
        }
        else if (node == head)
        {
            if (child_node != NULL)
            {
                child_node->parent = NULL;
            }
            free(node);
            return child_node;
        }
    }
    struct Node *successor_node = minimum(node->right);
    if(successor_node!=NULL){
        node->data = successor_node->data;
    }
    struct Node *temp = delete_bst(head, successor_node);
    return temp;
}
int main()
{
    struct Node *root = NULL;
    root=insert(root,5);
    root=insert(root,17);
    root=insert(root,3);
    root=insert(root,7);
    root=insert(root,12);
    root=insert(root,19);
    root=insert(root,1);
    root=insert(root,4);
    root=delete_bst(root,search(root,1));
    root=delete_bst(root,search(root,5));
    root=delete_bst(root,search(root,10));
    inOrderTraversing(root);
    printf("\n");
    free_memory(root);
    return 0;
}