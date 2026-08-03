#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include "linked_list.h"

/*
Initializes a linked list and returns a pointer to it.
*/
struct linked_list_t* ll_init() {
    struct linked_list_t* list = (struct linked_list_t*) malloc(sizeof(struct linked_list_t));
    if (list == NULL) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    return list;
}

/*
Insert into the top of a linked list. Return 1 on success, 0 on failure.
*/
int ll_top_insert(struct linked_list_t* list, char* filename) {
    if (list == NULL || filename == NULL) {
        return 0;
    }

    struct ll_node_t* new_node = (struct ll_node_t*) malloc(sizeof(struct ll_node_t));
    if (new_node == NULL) {
        printf("Memory allocation failed for new node.\n");
        return 0;
    }

    new_node->filename = strdup(filename);
    if (new_node->filename == NULL) {
        free(new_node);
        return 0;
    }

    new_node->next = list->head;
    list->head = new_node;
    if (list->tail == NULL) {
        // For the first insertion, we need to set the tail as well.
        list->tail = new_node;
    }

    return 1;
}

/*
Insert into the bottom of a linked list. Return 1 on success, 0 on failure.
*/
int ll_bottom_insert(struct linked_list_t* list, char* filename) {
    if (list == NULL || filename == NULL) {
        return 0;
    }

    struct ll_node_t* new_node = (struct ll_node_t*) malloc(sizeof(struct ll_node_t));
    if (new_node == NULL) {
        printf("Memory allocation failed for new node.\n");
        return 0;
    }

    new_node->filename = strdup(filename);
    if (new_node->filename == NULL) {
        free(new_node);
        return 0;
    }

    new_node->next = NULL;
    if (list->tail == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }

    return 1;
}

/*
Count the number of nodes in a linked list. Return the count.
*/
int ll_count(struct linked_list_t* list) {
    int count = 0;
    if (list == NULL || (list->head == NULL && list->tail == NULL)) {
        return count;
    }

    struct ll_node_t* current;
    for (current = list->head; current != NULL; ) {
        count++;
        current = current->next;
    }

    return count;
}
/*
Print the contents of a linked list. 
*/
void ll_print(struct linked_list_t* list) {
    if (list == NULL) {
        printf("List is NULL.\n");
        return;
    }
    if (list->head == NULL) {
        printf("List is empty.\n");
        return;
    }
    
    struct ll_node_t * current;
    for (current = list->head; current != NULL;) {
        printf("%s -> ", current->filename);
        current = current->next;
    }
    printf("NULL\n");
}
/*
Destroy a linked list and free all memory associated with it.
Return 1 on success, 0 on failure. 
*/
int ll_destroy(struct linked_list_t* list) {
    if (list == NULL) {
        return 0;
    }

    struct ll_node_t* current = list->head;
    struct ll_node_t* next;
    while (current != NULL) {
        next = current->next;
        free(current->filename);
        free(current);
        current = next;
    }

    free(list);
    return 1;
}