#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stddef.h>

#define CHUNK_SIZE 4096

// структура для хранения информации об ошибках
typedef struct Error {
    char *path;           // путь до файла или каталога, где произошла ошибка
    char *err_msg;        // сообщение об ошибке
} Error;

// функция вывода ошибок и освобождения памяти, занятой массивом структур ошибок
void print_errors(Error *errors, size_t err_ind){
    if (err_ind > 0)
        fprintf(stderr, "---------------------------- \n");
    for (size_t i = 0; i < err_ind; i++){
        fprintf(stderr, "\e[31m%s: %s\e[0m\n", errors[i].path, errors[i].err_msg);
        free(errors[i].path);
        free(errors[i].err_msg);
    }
    free(errors);
}

// функция поиска строки в файле: возвращает 1, если файл подходит, 0 в противном случае
int search_file(char *path, char *target, Error **errors, size_t *err_ind, size_t *err_size){

    // увеличение размера структуры для хранения ошибок (по необходимости)
    if (*err_ind >= *err_size - 1){
        *err_size *= 2;
        Error *tmp = realloc(*errors, *err_size*sizeof(Error));
        if (tmp == NULL){
            print_errors(*errors, *err_ind);
            fprintf(stderr, "Error memory allocated \n");
            exit(EXIT_FAILURE);
        }
        *errors = tmp;
    }
    
    // проверка определения переменной окружения
    char *debug = getenv("LAB1DEBUG");
    if (debug){
        fprintf(stderr, "Текущее место: %s", path);
    }
    
    // открытие файла
    int fd = open(path, O_RDONLY);
    if (fd < 0){
        if (debug){
            fprintf(stderr, ": ошибка при открытии файла: %s. \n", strerror(errno));
        }
        (*errors)[*err_ind].path = strdup(path);
        (*errors)[*err_ind].err_msg = strdup(strerror(errno));
        *err_ind += 1;
        return 0;
    }
    
    // получение информации о файле (нас интересует размер)
    struct stat st;
    fstat(fd, &st);
    
    // считаем, что искать строку нулевой длины нет смысла
    size_t target_len = strlen(target);
    if (target_len == 0){
        close(fd);
        return 0;
    }
    
    // читаем файл блоками по 4 Кб с "пересечениями"
    size_t offset = 0;                  // с какой позиции записываем содержимое файла в буфер
    size_t file_len = 0;                // сколько байтов реально прочитали в сумме
    size_t cur_len_file_content = 0;    // сколько байтов есть в буфере на данной итерации
    char *file_content = malloc(CHUNK_SIZE + target_len + 1);
    if (file_content == NULL){
        print_errors(*errors, *err_ind);
        fprintf(stderr, "Error memory allocated \n");
        exit(EXIT_FAILURE);
    }
    ssize_t bytes_read;     // сколько байт реально прочитано
    while ((bytes_read = read(fd, file_content + offset, CHUNK_SIZE)) > 0){
        cur_len_file_content = bytes_read + offset;
        // нулевой байт нужен для корректной работы функции strstr
        file_content[cur_len_file_content] = '\0';
        file_len += bytes_read;
        
        // поиск строки в текущем прочитанном участке файла
        char *pos = strstr(file_content, target);
        if (pos != NULL){
            if (debug){
                ptrdiff_t index = pos - file_content;
                fprintf(stderr, ": найдено '%s' на позиции %td \n", target, index);
            }
            printf("\e[32m%s \e[0m\n", path);
            free(file_content);
            close(fd);
            return 1;
        }
        
        if (cur_len_file_content >= target_len) {
            offset = target_len - 1;
            // Переносим последние байты текущего блока в начало
            memmove(file_content, file_content + cur_len_file_content - offset, offset);
        } else {
            // Если вдруг target_len больше CHUNK_SIZE
            offset = cur_len_file_content;
        }
    }
    
    if (file_len != (size_t)st.st_size){
         if (debug){
            fprintf(stderr, ": ошибка чтения файла: %s. \n", strerror(errno));
        }
        (*errors)[*err_ind].path = strdup(path);
        if ((*errors)[*err_ind].path == NULL){
            print_errors(*errors, *err_ind);
            fprintf(stderr, "Error memory allocated \n");
            close(fd);
            exit(EXIT_FAILURE);
        }
        (*errors)[*err_ind].err_msg = strdup(strerror(errno));
        if ((*errors)[*err_ind].err_msg == NULL){
            print_errors(*errors, *err_ind);
            fprintf(stderr, "Error memory allocated \n");
            close(fd);
            exit(EXIT_FAILURE);
        }
        *err_ind += 1;
    }
    
    close(fd);
    if (debug){
        fprintf(stderr, ": искомой подстроки в файле не найдено. \n");
    }
    free(file_content);
    return 0;
}

