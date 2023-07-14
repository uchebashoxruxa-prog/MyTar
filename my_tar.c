#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>

#ifndef STRUCT_POSIX_HEADER
#define STRUCT_POSIX_HEADER
typedef struct s_posix_header
{
    char name[100];               /*   0 */
    char mode[8];                 /* 100 */
    char uid[8];                  /* 108 */
    char gid[8];                  /* 116 */
    char size[12];                /* 124 */
    char mtime[12];               /* 136 */
    char chksum[8];               /* 148 */
    char typeflag;                /* 156 */
    char linkname[100];           /* 157 */
    char magic[6];                /* 257 */
    char version[2];              /* 263 */
    char uname[32];               /* 265 */
    char gname[32];               /* 297 */
    char devmajor[8];             /* 329 */
    char devminor[8];             /* 337 */
    char prefix[155];             /* 345 */
    char str[12];            /* 500 */
} posix_header;
#endif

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

void nullStr(char* str, int size){
    for(int i = 0; i < size; i++){
        str[i] = '\0';
    }
}

char* strAdd(char* info, char* text){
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

void infoCopy(char* str1, char* str2){
    int i = 0;
    for(; str2[i]; i++){
        str1[i] = str2[i];
    }
    str1[i] = '\0';
}

int asciiSum(char* str){
    int sum = 0;
    for(int i = 0; str[i]; i++){
        sum += (int)str[i];
    }
    return sum;
}

char* transNumStr(int value, int size){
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

int powNums(int num, int power){
    if(power == 0)
        return 1;
    for(int i = 0; i < power-1; i++){
        num *= num;
    }
    return num;
}

int transOctDec(char* strval){
    int i = 0, sum = 0, res = 0, val = 0;

    for(int i = 0; strval[i]; i++){
        val += (strval[i] - 48);
        val *= 10;
    }
    val /= 10;

    while(val > 0){
        sum = powNums(8, i);
        res = res + ((val % 10) * sum);
        i++;
        val /= 10;
    }
    return res;
}

int init_chksum(posix_header *head){
    int sum = 256;
    sum += 48;
    sum += asciiSum(head->name);
    sum += asciiSum(head->mode);
    sum += asciiSum(head->uid);
    sum += asciiSum(head->gid);
    sum += asciiSum(head->size);
    sum += asciiSum(head->mtime);
    sum += asciiSum(head->magic);
    sum += asciiSum(head->uname);
    sum += asciiSum(head->gname);
    return sum;
}

void null_posix_header(posix_header *head){
    nullStr(head->name, 100);
    nullStr(head->mode, 8);
    nullStr(head->uid, 8);
    nullStr(head->gid, 8);
    nullStr(head->size, 12);
    nullStr(head->mtime, 12);
    nullStr(head->chksum, 8);
    nullStr(head->linkname, 100);
    nullStr(head->magic, 6);
    nullStr(head->version, 2);
    nullStr(head->uname, 32);
    nullStr(head->gname, 32);
    nullStr(head->devmajor, 8);
    nullStr(head->devminor, 8);
    nullStr(head->prefix, 155);
    nullStr(head->str, 12);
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
    infoCopy(head->name, name);
    infoCopy(head->mode, transNumStr(fs.st_mode, 8));
    infoCopy(head->uid, transNumStr(u->pw_uid, 8));
    infoCopy(head->gid, transNumStr(g->gr_gid, 8));
    infoCopy(head->size, transNumStr(fs.st_size, 12));
    infoCopy(head->mtime, transNumStr(fs.st_mtim.tv_sec, 12));
    head->typeflag = '0';
    infoCopy(head->magic, "ustar  ");
    infoCopy(head->uname, u->pw_name);
    infoCopy(head->gname, g->gr_name);
    sum = init_chksum(head);
    infoCopy(head->chksum, transNumStr(sum, 8));
}

void errorFile(char* fname){
    write(2, "my_tar: ", 8);
    write(2, fname, length(fname));
    write(2, ": Cannot stat: No such file or directory\n", 41);
}

void addInfoTfile(char* tarName, char* fname){
    int fd = open(tarName, O_WRONLY | O_APPEND);
    char* info, ch;
    int fd2, size = 0, powByt = 0, lenf = 0;
    posix_header head;
    
    init_posix_header(&head, fname);
    write(fd, &head, 512);

    fd2 = open(fname, O_RDONLY);

    while(read(fd2, &ch, 1) > 0){
        write(fd, &ch, 1);
        if(size % 512 == 0)
            powByt++;
        
        size++;
    }

    if(size % 512 == 0)
        powByt--;

    lenf = size;
    size = (512 * powByt - lenf);
    info = (char*)malloc(sizeof(char)* size);
    nullStr(info, size);
    write(fd, info, size);
    free(info);
    info = NULL;
    close(fd2);
    close(fd);
}

void createTarFile(int argc, char** argv){
    if(argc == 3)
        my_putstr("my_tar: Cowardly refusing to create an empty archive\nTry 'tar --help' or 'tar --usage' for more information.", 2);

    if(open(argv[2], O_RDONLY) < 0)
        unlink(argv[2]);

    creat(argv[2], 0000644);

    int fd = open(argv[2], O_WRONLY);
    int fd2, flag = 0, count = 0;
    posix_header info;

    char* str = (char*)malloc(sizeof(char)* 513);
    nullStr(str, 513);

    for(int i = 3; i < argc; i++){
        if((fd2 = open(argv[i], O_RDONLY) > 0)){
            addInfoTfile(argv[2], argv[i]);
            count++;
        } else {
            errorFile(argv[i]);
            flag = 1;
        }
        close(fd2);
    }

    if(count == 0) {
        null_posix_header(&info);
        write(fd, &info, 512);
    }
    free(str);
    str = NULL;
    close(fd);

    if(flag == 1)
        my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);
}

void notFoundErr(char* tfile){
    write(2, "my_tar: ", 8);
    write(2, tfile, length(tfile));
    write(2, ": Not found in archive\n", 23);
}

int checkContentFile(char* tfile, int argc, char** argv){
    for(int i = 3; i < argc; i++){
        if(my_strcmp(tfile, argv[i]) == 0)
            return 1;
    }
    notFoundErr(tfile);
    return 0;
}

void contentTarFile(int argc, char** argv){
    int fd = open(argv[2], O_RDONLY);
    int flag = 0, check = 0;

        posix_header tmp;
        while(read(fd, &tmp, 512)){
            if(my_strcmp(tmp.magic, "ustar  ") == 0){
                if(argc == 3 || (check = checkContentFile(tmp.name, argc, argv)) == 1){
                    my_putstr(tmp.name, 1);
                    my_putstr("\n", 1);
                    null_posix_header(&tmp);
                }
            }
            if(check == 0 && argc != 3)
                flag = 1;
        }

        if(flag == 1)
            my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);

    close(fd);
}

void tarRfOption(int argc, char** argv){
    if(open(argv[2], O_RDONLY) < 0){
        unlink(argv[2]);
        creat(argv[2], 0000644);
    }

    int fd = open(argv[2], O_WRONLY | O_APPEND);
    int flag = 0;
    posix_header head;
    
    for(int i = 3; i < argc; i++){
        if((open(argv[i], O_RDONLY)) > 0){
            addInfoTfile(argv[2], argv[i]);
        } else {
            errorFile(argv[i]);
            flag = 1;
        }
    }

    if(argc == 3){
        null_posix_header(&head);
        write(fd, &head, 512);
    }

    close(fd);
    
    if(flag == 1)
        my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);
}

void tarUfOption(int argc, char** argv){
    int createFile = 0;
    posix_header head;
    if(open(argv[2], O_RDONLY) < 0){
        unlink(argv[2]);
        creat(argv[2], 0000644);
        createFile = 1;
    }
    struct stat fs;
    int fd = open(argv[2], O_WRONLY | O_RDONLY | O_APPEND);
    int filetime = 0, index = 0, flag = 0, flag2 = 0;
    stat(argv[2], &fs);
    int* filesTime = (int*)malloc(sizeof(int)* fs.st_size / 512);

    while(read(fd, &head, 512) > 0){
        filesTime[index++] = transOctDec(head.mtime);
    }
    for(int i = 3; i < argc; i++){
        stat(argv[i], &fs);
        filetime = fs.st_mtim.tv_sec;
        for(int j = 0; j < index; j++){
            if(filetime < filesTime[j])
                flag = 1;
        }
        if((open(argv[i], O_RDONLY) > 0) && flag == 0){
            addInfoTfile(argv[2], argv[i]);
        } else if((open(argv[i], O_RDONLY) < 0)){
            errorFile(argv[i]);
            flag2 = 1;
        }
        flag = 0;
    }

    if(argc == 3 || createFile){
        null_posix_header(&head);
        write(fd, &head, 512);
    }
    free(filesTime);
    filesTime = NULL;
    close(fd);

    if(flag2 == 1)
        my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);
}

void tarXfOption(int argc, char** argv){
    int fd = open(argv[2], O_RDONLY), fd2 = 0;
    if(argc == 3){
        if(fd < 0){
            my_putstr("my_tar: ", 1);
            my_putstr(argv[2], 1);
            my_putstr(": Cannot open: No such file or directory\nmy_tar: Error is not recoverable: exiting now\n", 2);
        }
    }
    int mdfile = 0, sizefile = 0, size = 0, flag = 0;
    int* args = (int*)malloc(sizeof(int)* argc);
    char* info;
    posix_header head;
    
    for(int i = 0; i < argc; i++){
        args[i] = 0;
    }
    
    if(argc == 3){
        while(read(fd, &head, 512) > 0){
            if(my_strcmp(head.magic, "ustar  ") == 0){
                mdfile = transOctDec(head.mode);
                sizefile = transOctDec(head.size);
                size = sizefile;
                while(sizefile % 512 != 0){
                    sizefile++;
                }
                info = (char*)malloc(sizeof(char)* sizefile+1);
                nullStr(info, sizefile+1);
                read(fd, info, sizefile);
                creat(head.name, mdfile);
                fd2 = open(head.name, O_WRONLY);
                write(fd2, info, size);
                close(fd2);
            }
        }
    } else {
        while(read(fd, &head, 512) > 0){
            for(int i = 3; i < argc; i++){
                if(my_strcmp(head.magic, "ustar  ") == 0 && my_strcmp(head.name, argv[i]) == 0 && args[i] == 0){
                    mdfile = transOctDec(head.mode);
                    sizefile = transOctDec(head.size);
                    size = sizefile;
                    while(sizefile % 512 != 0){
                        sizefile++;
                    }
                    info = (char*)malloc(sizeof(char)* sizefile+1);
                    nullStr(info, sizefile+1);
                    read(fd, info, sizefile);
                    creat(head.name, mdfile);
                    fd2 = open(head.name, O_WRONLY);
                    write(fd2, info, size);
                    close(fd2);
                    flag = 1;
                    args[i] = 1;
                    break;
                }
            }
            flag = 0;
        }
    }

    for(int i = 3; i < argc; i++){
        if(args[i] == 0){
            notFoundErr(argv[i]);
            flag = 1;
        }
    }

    free(info);
    info = NULL;
    free(args);
    args = NULL;
    close(fd);

    if(flag == 1)
        my_putstr("my_tar: Exiting with failure status due to previous errors\n", 2);
}

void my_tar(int argc, char** argv, int option){
    if(option == -1)
        my_putstr("my_tar: option requires an argument -- 'f'\nTry 'tar --help' or 'tar --usage' for more information.\n", 2);

    if(option == 1){
        createTarFile(argc, argv);
    } else if(option == 2){
        contentTarFile(argc, argv);
    } else if(option == 3){
        tarRfOption(argc, argv);
    } else if(option == 4){
        tarUfOption(argc, argv);
    } else if(option == 5){
        tarXfOption(argc, argv);
    }
    
    for(int i = 0; i < argc; i++){
        free(argv[i]);
        argv[i] = NULL;
    }
    free(argv);
    argv = NULL;
}

int tar_options(char* option){

    int optionFlag;
    if(my_strcmp(option, "-cf") == 0){
        optionFlag = 1;
    } else if(my_strcmp(option, "-tf") == 0){
        optionFlag = 2;
    } else if(my_strcmp(option, "-rf") == 0){
        optionFlag = 3;
    } else if(my_strcmp(option, "-uf") == 0){
        optionFlag = 4;
    } else if(my_strcmp(option, "-xf") == 0){
        optionFlag = 5;
    } else {
        optionFlag = -1;
    }
    return optionFlag;
}

int main(int argc, char** argv) {

    if(argc == 1)   my_putstr("my_tar: You must specify one of the '-Acdtrux', '--delete' or '--test-label' options\nTry 'tar --help' or 'tar --usage' for more information.\n", 2);
    else if(argc == 2)
        my_putstr("my_tar: option requires an argument -- 'f'\nTry 'tar --help' or 'tar --usage' for more information." , 2);

    int option = tar_options(argv[1]);

    my_tar(argc, argv, option);

    return 0;
}