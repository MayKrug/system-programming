
typedef struct Error {
    char *path;
    char *err_msg;
} Error;

int search_file(char *path, char *target, Error **errors, size_t *err_ind,  size_t *err_size);
void print_errors(Error *errors, size_t err_ind);

