#include "my_tar.h"

struct s_posix_header;

void create_tar_file(int argc, char** argv, int checker){
    if(argc == 3+checker)
        my_putstr("my_tar: Cowardly refusing to create an empty archive\nTry 'tar --help' or 'tar --usage' for more information.\n", 2);

    if(open(argv[2+checker], O_RDONLY) < 0)
        unlink(argv[2+checker]);

    creat(argv[2+checker], 0000644);

    int fd = open(argv[2+checker], O_WRONLY);
    int fd2, flag = 0, count = 0;
    posix_header info;

    char* str = (char*)malloc(sizeof(char)* 513);
    null_str(str, 513);

    for(int i = 3+checker; i < argc; i++){
        if((fd2 = open(argv[i], O_RDONLY) >= 0) && (my_strcmp(argv[2+checker], argv[i]) != 0)){
            add_info_tfile(argv[2+checker], argv[i]);
            count++;
            close(fd2);
        } else {
            error_file(argv[i]);
            flag = 1;
        }
    }

    if(count == 0) {
        null_posix_header(&info);
        write(fd, &info, 512);
    }
    free(str);
    close(fd);

    if(flag == 1)
        my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);
}

void content_tar_file(int argc, char** argv, int checker){
    int fd = open(argv[2+checker], O_RDONLY);
    int flag = 0, check = 0;
    int* faults = (int*)malloc(sizeof(int)* argc);

    for(int i = 0; i < argc; i++){
        faults[i] = 0;
    }

        posix_header tmp;
        while(read(fd, &tmp, 512) > 0){
            if(my_strcmp(tmp.magic, "ustar  ") == 0){
                if((argc == 3+checker) || (check = check_content_file(tmp.name, argc, argv, checker)) != 0){
                    my_putstr(tmp.name, 1);
                    my_putstr("\n", 1);
                    null_posix_header(&tmp);
                    faults[check] = 1;
                }
            }
        }

        for(int i = argc+checker; i < argc; i++){
            if(faults[i] == 0){
                not_found_err(argv[i]);
                flag = 1;
            }
        }

        free(faults);

        if(flag == 1)
            my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);

    close(fd);
}

void tar_rf_option(int argc, char** argv, int checker){
    if(open(argv[2+checker], O_RDONLY) < 0){
        unlink(argv[2+checker]);
        creat(argv[2+checker], 0000644);
    }

    int fd = open(argv[2+checker], O_APPEND);
    int flag = 0;
    posix_header head;

    for(int i = 3+checker; i < argc; i++){
        if((open(argv[i], O_RDONLY)) >= 0 && (my_strcmp(argv[2+checker], argv[i]) != 0)){
            add_info_tfile(argv[2+checker], argv[i]);
        } else {
            error_file(argv[i]);
            flag = 1;
        }
    }

    if(argc == 3+checker){
        null_posix_header(&head);
        write(fd, &head, 512);
    }

    close(fd);
    
    if(flag == 1)
        my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);
}

void tar_uf_option(int argc, char** argv, int checker){
    int create_file = 0;
    posix_header head;
    if(open(argv[2+checker], O_RDONLY) < 0){
        unlink(argv[2+checker]);
        creat(argv[2+checker], 0000644);
        create_file = 1;
    }
    struct stat fs;
    int fd = open(argv[2+checker], O_RDONLY | O_APPEND);
    int file_time = 0, index = 0, flag = 0, flag2 = 0;
    stat(argv[2+checker], &fs);
    int* files_time = (int*)malloc(sizeof(int)* (fs.st_size / 512));

    while(read(fd, &head, 512) > 0){
        if(head.typeflag == '0'){
            files_time[index++] = trans_oct_dec(head.mtime);
        }
    }
    for(int i = 3+checker; i < argc; i++){
        stat(argv[i], &fs);
        file_time = fs.st_mtim.tv_sec;
        for(int j = 0; j < index; j++){
            if(file_time < files_time[j]){
                flag = 1;
            }
        }
        if((open(argv[i], O_RDONLY) >= 0) && flag == 0 && (my_strcmp(argv[2+checker], argv[i]) != 0)){
            add_info_tfile(argv[2+checker], argv[i]);
        } else if((open(argv[i], O_RDONLY) < 0)){
            error_file(argv[i]);
            flag2 = 1;
        }
        flag = 0;
    }

    if(argc == 3+checker || create_file){
        null_posix_header(&head);
        write(fd, &head, 512);
    }
    free(files_time);
    close(fd);

    if(flag2 == 1)
        my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);
}

void tar_xf_option(int argc, char** argv, int checker){
    int fd = open(argv[2+checker], O_RDONLY), fd2 = 0;
    if(argc == 3+checker){
        if(fd < 0){
            my_putstr("my_tar: ", 1);
            my_putstr(argv[2+checker], 1);
            my_putstr(": Cannot open: No such file or directory\nmy_tar: Error is not recoverable: exiting now\n", 2);
        }
    }
    int md_file = 0, size_file = 0, size = 0;
    char* info;
    posix_header head;
    if(argc == 3+checker){
        while(read(fd, &head, 512) > 0){
            if(my_strcmp(head.magic, "ustar  ") == 0){
                md_file = trans_oct_dec(head.mode);
                size_file = trans_oct_dec(head.size);
                size = size_file;
                while(size_file % 512 != 0){
                    size_file++;
                }
                info = (char*)malloc(sizeof(char)* size_file+1);
                null_str(info, size_file+1);
                read(fd, info, size_file);
                creat(head.name, md_file);
                fd2 = open(head.name, O_WRONLY);
                write(fd2, info, size);
                close(fd2);
                free(info);
            }
        }
    } else {
        unzip_file(argc, argv, fd, checker);
    }

    close(fd);
}

void my_tar(int argc, char** argv, int option){
    if(option == -1)
        my_putstr("my_tar: option requires an argument -- 'f'\nTry 'tar --help' or 'tar --usage' for more information.\n", 2);

    int flag = 0;
    if(option < 6)  flag = 1;
    else    option -= 5;

    if(option == 1) {
        create_tar_file(argc, argv, flag);
    } else if(option == 2) {
        content_tar_file(argc, argv, flag);
    } else if(option == 3) {
        tar_rf_option(argc, argv, flag);
    } else if(option == 4) {
        tar_uf_option(argc, argv, flag);
    } else if(option == 5) {
        tar_xf_option(argc, argv, flag);
    }
}