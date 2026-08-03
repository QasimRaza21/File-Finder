#include <stdbool.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <malloc.h>
#include "linked_list.h"


/* -------------------- INIT TESTS -------------------- */
void test_init() {
    struct linked_list_t * ll = ll_init();
    assert(ll != NULL);
    assert(ll->head == NULL);
    assert(ll->tail == NULL);
    int result = ll_destroy(ll);
    assert(result == 1);
    printf("INIT TEST PASSED\n");
    
}
/* -------------------- DESTROY TESTS -------------------- */
void test_destroy_no_list() {
    // This should error out actually
    void* NULL_ITEM = NULL;
    int result = ll_destroy(NULL_ITEM);
    assert(result == 0);
    printf("test_destroy_no_list PASSED\n");
}

void test_destroy_empty_list() {
    struct linked_list_t * allocated_list = (struct linked_list_t*) malloc(sizeof(struct linked_list_t));
    allocated_list->head = NULL;
    allocated_list->tail = NULL;
    int result = ll_destroy(allocated_list);
    assert(result == 1);
    printf("test_destroy_empty_list PASSED\n");
}

void test_destroy_one_list() {
    struct linked_list_t * allocated_list = (struct linked_list_t*) malloc(sizeof(struct linked_list_t));
    struct ll_node_t * allocated_node = (struct ll_node_t*) malloc(sizeof(struct ll_node_t));
    allocated_node->filename = calloc(12,1);
    allocated_node ->filename = strdup("ELEM 1\0");
    allocated_node->next = NULL;
    allocated_list->head = allocated_node;
    allocated_list->tail = allocated_node;
    
    int result = ll_destroy(allocated_list);
    assert(result == 1);
    printf("test_destroy_one_list PASSED!\n");
}

void test_destroy_multi_list() {
    struct linked_list_t* allocated_list = (struct linked_list_t*) malloc(sizeof(struct linked_list_t));
    struct ll_node_t * head_node = (struct ll_node_t*) malloc(sizeof(struct ll_node_t));
    head_node->filename = strdup("0\n");
    if (head_node->filename == NULL) {
        printf("TESTER ERRORED OUT!\n");
        return;
    }
    head_node->next = NULL;
    allocated_list->head = head_node;
    allocated_list->tail = head_node;
    for (int i = 1; i < 10; i++) {
        struct ll_node_t* next_node = (struct ll_node_t*) malloc(sizeof(struct ll_node_t));
        next_node->filename = calloc(12, 1);
        next_node->next = NULL;
        int ret_val = snprintf(next_node->filename, 4,"%d\n",i );
        if (ret_val < 0) {
            printf("TESTER ERRORED OUT!\n");
            break;
        }
        allocated_list->tail->next = next_node;
        allocated_list->tail = next_node;
    }
    int result = ll_destroy(allocated_list);
    assert(result == 1);
    printf("test_destroy_multi_test PASSED!\n");
}

/* -------------------- TOP LEVEL INSERTION TESTS -------------------- */
void test_bad_top_insert() {
    void* bad_list = NULL;
    int result = ll_top_insert(bad_list, "test_file.txt");
    assert(result == 0);
    void* bad_filename = NULL;
    struct linked_list_t* ll = ll_init();
    result = ll_top_insert(ll, bad_filename);
    assert(result == 0);
    printf("test_bad_insert PASSED!\n");
}
void test_top_insert_one() {
    struct linked_list_t * ll = ll_init();
    char * test_filename = strdup("test_file.txt");
    int result = ll_top_insert(ll, test_filename);
    assert(result == 1);
    assert(ll->head != NULL);
    assert(strcmp(ll->head->filename, test_filename) == 0);
    assert(ll->tail != NULL);
    assert(strcmp(ll->tail->filename, test_filename) == 0);
    result = ll_destroy(ll);
    assert(result == 1);
    printf("test_top_insert_one PASSED!\n");
}

void test_top_insert_multi() {
    struct linked_list_t * ll = ll_init();
    char * test_filename = (char *) malloc(12 * sizeof(char));
    int result;
    for (int i = 0; i < 10; i++) {
        snprintf(test_filename, 11, "file_%d.txt", i);
        result = ll_top_insert(ll, test_filename);
        assert(result == 1);
        assert(ll->head != NULL);
        assert(strcmp(ll->head->filename, test_filename) == 0);
        assert(ll->tail != NULL);
        assert(strcmp(ll->tail->filename, "file_0.txt") == 0);
    }
    int count = ll_count(ll);
    assert(count == 10);
    free(test_filename);
    result = ll_destroy(ll);
    assert(result == 1);
    printf("test_top_insert_multi PASSED!\n");
    
}

void test_print_no_list() {
    struct linked_list_t * list = NULL;
    FILE* originial_stdout = stdout;
    FILE* temp_file = freopen("OUTPUT.txt", "w+", stdout);
    if (temp_file == NULL) {
        perror("Failed to redirect stdout");
    }
    ll_print(list);
    fflush(stdout);
    rewind(temp_file);

    char buffer[24];
    fgets(buffer, sizeof(buffer), temp_file);
    fflush(stdout);
    freopen("/dev/tty", "w", originial_stdout);
    printf("OUTPUT: %s", buffer);
    assert(strcmp(buffer, "List is NULL.\n") == 0);
    
}


int main(void) {
    test_destroy_no_list();
    test_destroy_empty_list();
    test_destroy_one_list();
    test_destroy_multi_list();
    /* Passing the destroy tests means we can utilize the function in the other tests. */
    test_init();
    /* Passing init, now we can test insertions. */
    test_bad_top_insert();
    test_top_insert_one();;
    test_top_insert_multi();
    test_print_no_list();
    return 0;
}