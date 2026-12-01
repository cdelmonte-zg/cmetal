// structs3.c - Linked list operations
//
// A singly linked list is made of nodes. Each node holds a
// value and a pointer to the next node.
//
// list_push_front adds a node at the front of a list.
// list_pop_front removes the front node. list_find looks for
// a value. list_free frees a whole list.
//
// Three tests fail.
//
// TODO: fix list_push_front and list_free.

#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
};

// list_push_front adds a node with the given value at the
// front of the list. It returns the new head. If the
// allocation fails, it returns head and the list is unchanged.
struct node *list_push_front(struct node *head, int value) {
    struct node *new_node = malloc(sizeof(struct node));
    if (!new_node) return head;
    new_node->value = value;
    new_node->next = NULL;
    return new_node;
}

// list_pop_front removes the front node and returns its
// value. It sets *head_ptr to the new head. It returns -1 if
// the list is empty.
int list_pop_front(struct node **head_ptr) {
    if (*head_ptr == NULL) return -1;
    struct node *old_head = *head_ptr;
    int value = old_head->value;
    *head_ptr = old_head->next;
    free(old_head);
    return value;
}

// list_find returns the first node with the given value. It
// returns NULL if no node has that value.
struct node *list_find(struct node *head, int value) {
    struct node *current = head;
    while (current != NULL) {
        if (current->value == value) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// list_free frees all the nodes of the list.
void list_free(struct node *head) {
    (void)head;
}

int main(void) {
    struct node *list = NULL;
    list = list_push_front(list, 10);
    list = list_push_front(list, 20);
    list = list_push_front(list, 30);

    struct node *cur = list;
    while (cur) {
        printf("%d -> ", cur->value);
        cur = cur->next;
    }
    printf("NULL\n");

    list_free(list);
    return 0;
}
