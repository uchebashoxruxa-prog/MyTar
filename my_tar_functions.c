#include "my_tar.h"

int length(char* str){
    int length = 0;
    for(int i = 0; str[i]; i++){
        length++;
    }
    return length;
}

int my_strcmp(char* str1, char* str2) {
    for(int i = 0; str1[i] || str2[i]; i++){
        if(str1[i] != str2[i]){
            return (int)str1[i] - str2[i];
        }
    }
    return 0;
}

void my_putstr(char* str, int fd){
    write(fd, str, length(str));
    if(fd == 2)
        exit(EXIT_FAILURE);
}

void null_str(char* str, int size){
    for(int i = 0; i < size; i++){
        str[i] = '\0';
    }
}

char* str_add(char* info, char* text){
    int size = length(info) + length(text);
    char* res = (char*)malloc(sizeof(char)* size+1);
    int i = 0;
    for(int j = 0, k = 0; i < size; i++){
        if(i < length(info))
            res[i] = info[j++];
        else
            res[i] = text[k++];
    }
    return res;
}

void info_copy(char* str1, char* str2){
    int i = 0;
    for(; str2[i]; i++){
        str1[i] = str2[i];
    }
    str1[i] = '\0';
}

int ascii_sum(char* str){
    int sum = 0;
    for(int i = 0; str[i]; i++){
        sum += (int)str[i];
    }
    return sum;
}

char* trans_num_str(int value, int size){
    char* num = (char*)malloc(sizeof(char)* size);
    char* res = (char*)malloc(sizeof(char)* size);
    int i = 0;
    int index = 0;

    while(value > 0){
        num[i++] = value % 8 + 48;
        value /= 8;
    }

    for(int j = size-2; j >= 0; j--){
        if(j >= i)
            res[index++] = '0';
        else
            res[index++] = num[j];
    }
    res[index] = '\0';
    free(num);
    return res;
}

long double pow_nums(long double num, int power){
    if(power == 0){
        return 1;
    }
    if (power == 1){
        return num;
    }
    if (power < 0){
        return 1 / pow_nums(num, -power);
    }
    
    long double val = num;
    
    for(int i = 1; i < power; i++){
        val *= num;
    }
    return val;
}

int trans_oct_dec(char* strval){
    int j = 0, sum = 0, res = 0, val = 0;

    for(int i = 0; strval[i] != '\0'; i++){
        val += (strval[i] - 48);
        val *= 10;
    }
    val /= 10;

    while(val > 0){
        sum = pow_nums(8, j);
        res = res + ((val % 10) * sum);
        j++;
        val /= 10;
    }
    return res;
}

int init_chksum(posix_header *head){
    int sum = 256;
    sum += 48;
    sum += ascii_sum(head->name);
    sum += ascii_sum(head->mode);
    sum += ascii_sum(head->uid);
    sum += ascii_sum(head->gid);
    sum += ascii_sum(head->size);
    sum += ascii_sum(head->mtime);
    sum += ascii_sum(head->magic);
    sum += ascii_sum(head->uname);
    sum += ascii_sum(head->gname);
    return sum;
}

void null_posix_header(posix_header *head){
    null_str(head->name, 100);
    null_str(head->mode, 8);
    null_str(head->uid, 8);
    null_str(head->gid, 8);
    null_str(head->size, 12);
    null_str(head->mtime, 12);
    null_str(head->chksum, 8);
    null_str(head->linkname, 100);
    null_str(head->magic, 6);
    null_str(head->version, 2);
    null_str(head->uname, 32);
    null_str(head->gname, 32);
    null_str(head->devmajor, 8);
    null_str(head->devminor, 8);
    null_str(head->prefix, 155);
    null_str(head->str, 12);
}

void init_posix_header(posix_header *head, char* name){
    null_posix_header(head);
    struct stat fs;
    stat(name, &fs);
    int sum = 0;
    uid_t user = fs.st_uid;
    gid_t group = fs.st_gid;
    struct passwd *u = getpwuid(user);
    struct group *g = getgrgid(group);
    char* str1 = trans_num_str(fs.st_mode, 8);
    char* str2 = trans_num_str(u->pw_uid, 8);
    char* str3 = trans_num_str(g->gr_gid, 8);
    char* str4 = trans_num_str(fs.st_size, 12);
    char* str5 = trans_num_str(fs.st_mtim.tv_sec, 12);
    info_copy(head->name, name);
    info_copy(head->mode, str1);
    info_copy(head->uid, str2);
    info_copy(head->gid, str3);
    info_copy(head->size, str4);
    info_copy(head->mtime, str5);
    free(str1);
    free(str2);
    free(str3);
    free(str4);
    free(str5);
    head->typeflag = '0';
    info_copy(head->magic, "ustar  ");
    info_copy(head->uname, u->pw_name);
    info_copy(head->gname, g->gr_name);
    sum = init_chksum(head);
    char* str6 = trans_num_str(sum, 8);
    info_copy(head->chksum, str6);
    free(str6);
}

void error_file(char* fname){
    write(2, "my_tar: ", 8);
    write(2, fname, length(fname));
    write(2, ": Cannot stat: No such file or directory\n", 41);
}

void add_info_tfile(char* tar_name, char* fname){
    int fd = open(tar_name, O_WRONLY | O_APPEND);
    char* info, ch;
    int fd2, size = 0, pow_byt = 0, lenf = 0;
    posix_header head;
    
    init_posix_header(&head, fname);
    write(fd, &head, 512);
    fd2 = open(fname, O_RDONLY);

    while(read(fd2, &ch, 1) > 0){
        write(fd, &ch, 1);
        if(size % 512 == 0)
            pow_byt++;
        
        size++;
    }

    if(size % 512 == 0)
        pow_byt--;

    lenf = size;
    size = (512 * pow_byt - lenf);
    info = (char*)malloc(sizeof(char)* size);
    null_str(info, size);
    write(fd, info, size);
    free(info);
    close(fd2);
    close(fd);
}

void not_found_err(char* t_file){
    write(2, "my_tar: ", 8);
    write(2, t_file, length(t_file));
    write(2, ": Not found in archive\n", 23);
}

int check_content_file(char* t_file, int argc, char** argv, int checker){
    for(int i = 3+checker; i < argc; i++){
        if(my_strcmp(t_file, argv[i]) == 0)
            return i;
    }
    return 0;
}

void unzip_file(int argc, char** argv, int fd, int checker){
    int mdfile = 0, sizefile = 0, size = 0, flag = 0, fd2;
    int* args = (int*)malloc(sizeof(int)* argc);
    char* info;
    posix_header head;

    for(int i = 0; i < argc; i++)
        args[i] = 0;

    while(read(fd, &head, 512) > 0){
        for(int i = 3+checker; i < argc; i++){
            if(my_strcmp(head.magic, "ustar  ") == 0 && my_strcmp(head.name, argv[i]) == 0 && args[i] == 0){
                mdfile = trans_oct_dec(head.mode);
                sizefile = trans_oct_dec(head.size);
                size = sizefile;
                while(sizefile % 512 != 0){
                    sizefile++;
                }
                info = (char*)malloc(sizeof(char)* sizefile+1);
                null_str(info, sizefile+1);
                read(fd, info, sizefile);
                creat(head.name, mdfile);
                fd2 = open(head.name, O_WRONLY);
                write(fd2, info, size);
                close(fd2);
                flag = 1;
                args[i] = 1;
                free(info);
                break;
            }
        }
        flag = 0;
    }
    for(int i = 3+checker; i < argc; i++){
        if(args[i] == 0){
            not_found_err(argv[i]);
            flag = 1;
        }
    }
    
    free(args);

    if(flag == 1)
        my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);
}