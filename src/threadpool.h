#include <threads.h>

struct threadpool_t {
    int num_threads;
    thrd_t* threads_list;

};

struct threadpool_t* create_threadpool(int num_threads);
