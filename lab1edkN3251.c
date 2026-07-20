#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <getopt.h>

#include "lab1edkN3251.h"

// функция рекурсивного обхода каталогов
void walk_dir_impl(char *dir, char *target, Error **errors, size_t *err_ind, size_t *err_size, int *total) {
    struct dirent **namelist = NULL, **pdlist = NULL;
    
    int nread = scandir(dir, &namelist, NULL, alphasort);
   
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
    
    // если scandir не смогла получить доступ к директории, сохраняем сообщение об ошибке
    if (nread < 0) {
        (*errors)[*err_ind].path = strdup(dir);
        (*errors)[*err_ind].err_msg = strdup(strerror(errno));
        *err_ind += 1;
    }
    if (nread > 0 && namelist) {
        pdlist = namelist;
        
        // проходим по всем "файлам" в директории
        for (int i = 0; i < nread; i++) {
            struct dirent *pd = *pdlist;
            if (strcmp(pd->d_name, ".") && strcmp(pd->d_name, "..")) {
            
                // включаем новый файл или директорию в относительный путь
                size_t dir_len = strlen(dir);
                size_t name_len = strlen(pd->d_name);
                char *file_name = malloc(dir_len + name_len + 2);
                if (!file_name){
                    print_errors(*errors, *err_ind);
                    fprintf(stderr, "Error memory allocated \n");
                    exit(EXIT_FAILURE);
                }
                if (!strcmp(dir, "/")){
                    sprintf(file_name, "%s%s", dir, pd->d_name);
                } else {
                    sprintf(file_name, "%s/%s", dir, pd->d_name);
                }
                
                // если встретился обычный файл, то вызываем функцию для поиска строки
                if (pd->d_type == DT_REG){
                    int k = search_file(file_name, target, errors, err_ind, err_size);
                    *total += k;
                }
                
                // если встретилась директория, то рекурсивно заходим в неё
                if (pd->d_type == DT_DIR) {
                    walk_dir_impl(file_name, target, errors, err_ind, err_size, total);
                }
                free(file_name);
            }
            // pd is allocated by scandir() via malloc(), so we should free() it
            free(pd);
            pdlist++;
        }
        // namelist is allocated by scandir() via malloc(), so we should free() it
        free(namelist);
    }
}


int main(int argc, char *argv[]) {

    // проверка определения переменной окружения
    if(getenv("LAB1DEBUG")){
        fprintf(stderr, "LAB1DEBUG: включен вывод отладочных сообщений \n");
    }
    
    // проверка опций с помощью getopt_long
    int c;
    static struct option long_options[] = {
        {"help", no_argument, 0, 'h'},
        {"version", no_argument, 0, 'v'},
        {0, 0, 0, 0}
    };

    while (1) {
        int option_index = 0;
        c = getopt_long(argc, argv, "hv", long_options, &option_index);

        if (c == -1)
            break;

        switch (c) {
            case 'h':
                printf("Доступны опции: \n");
                printf("--version: версия программы и информация о владельце \n");
                printf("--help: справка по доступным опциям \n");
                break;

            case 'v':
                printf("Версия программы 1.0 \n");
                printf("Владелец: Круглова Елизавета, группа N3251 \n");
                printf("Вариант лабораторной работы: 8 (функция scandir), поиск строки в utf-8 \n");
                break;
            
            // если встретилась неизвестная опция
            case '?':
                exit(EXIT_FAILURE);

            default:
                exit(EXIT_FAILURE);
        }
    }
    
    // если были опции, то программа должна завершиться
    if (optind > 1){
        return EXIT_SUCCESS;
    }
    
    // должно быть ещё 2 обязательных аргумента
    if (optind != argc - 2) {
        fprintf(stderr, "Usage: %s [options] <dir> <target>\n\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *dir = argv[optind];
    char *target = argv[optind + 1];

     // Проверка на '/' в конце
    if (strlen(dir) > 1 && dir[strlen(dir) - 1] == '/') {
        fprintf(stderr, "Error: expected directory name without '/' at the end\n");
        exit(EXIT_FAILURE);
     }
    
    int total = 0;              // количество найденных файлов
    size_t err_ind = 0;         // количество найденных ошибок
    size_t err_size = 100;      // размера массива структур ошибок
    Error *errors = calloc(err_size, sizeof(Error));
    if (!errors){
        fprintf(stderr, "Error memory allocated \n");
        exit(EXIT_FAILURE);
    }
    
    walk_dir_impl(dir, target, &errors, &err_ind, &err_size, &total);
    if (total == 0){
        printf("Подходящие файлы не найдены \n");
    }
    
    // вывод ошибок и освобождение памяти, занятой массивом структур ошибок
    print_errors(errors, err_ind);

    return EXIT_SUCCESS;
}
