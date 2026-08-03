

struct ll_node_t {
    // void* data;
    char* filename; // Let's just do it this way for simplicity's sake. 
    // Later we'll update this to be a void* data type so we can store any type of data in the linked list.
    struct ll_node_t* next;
};

struct linked_list_t {
    struct ll_node_t* head;
    struct ll_node_t* tail;
};


struct linked_list_t* ll_init();
int ll_top_insert(struct linked_list_t*, char*);
int ll_bottom_insert(struct linked_list_t*, char*);
int ll_count(struct linked_list_t*);
int ll_destroy(struct linked_list_t*);
void ll_print(struct linked_list_t*);