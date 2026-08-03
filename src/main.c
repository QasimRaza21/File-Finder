#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>


int main(int argc, char* argv[]) {
    // Step 1: Taking in command line arguments from the user
    // On no input, print usage message and exit
    if (argc < 3) {
        printf("Usage: %s <input_folder || input_file>, <search_text>\n", argv[0]);
        return 1;
    }
    // Now we can assume we've gotten input from the user.
    char* user_input = argv[1];
    // Step 2: Check if the input folder exists
    struct stat input_info;
    if ( stat(user_input, &input_info) != 0 ) {
        printf("This file or folder does not exist!");
        return 1;
    }

    // I want separate functionality for folders and files
    if ( S_ISDIR(input_info.st_mode) == 0 ) {
        // Block for files.
        printf("This is a file!\n");
        _off_t file_size = input_info.st_size; // File size in bytes
        time_t last_modified = input_info.st_mtime; // Last modified time


        return 0;
    }

    // Block for folders.
    // Phase 1: Searching just files in the folders.
    
    printf("This is a folder!\n");
    return 0;
}