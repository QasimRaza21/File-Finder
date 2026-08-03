#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include "linked_list.h"
#include "folder_processor.h"

/* ---------- FOLDER METADATA STRUCTS ---------- */
struct directory_list_t {
    char* directory_name;
    struct linked_list_t* file_list;
    /* Let's store a threadpool here
    That way operations on the directory can be done in parallel */
    
};


/* ---------- FUNCTIONS ---------- */

/*
Loop through and gather files in filepath with subtext in the title
*/
struct directory_list_t find_files( char* filepath, char* filename ) {
    
}