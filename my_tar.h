#ifndef CORRECT
#define CORRECT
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

int length(char* str);
int my_strcmp(char* str1, char* str2);
void my_putstr(char* str, int fd);
void null_str(char* str, int size);
char* str_add(char* info, char* text);
void info_copy(char* str1, char* str2);
int ascii_sum(char* str);
char* trans_num_str(int value, int size);
long double pow_nums(long double num, int power);
int trans_oct_dec(char* strval);
int init_chksum(posix_header *head);
void null_posix_header(posix_header *head);
void init_posix_header(posix_header *head, char* name);
void error_file(char* fname);
void add_info_tfile(char* tarName, char* fname);
void not_found_err(char* tfile);
int check_content_file(char* tfile, int argc, char** argv, int checker);
void create_tar_file(int argc, char** argv, int checker);
void content_tar_file(int argc, char** argv, int checker);
void tar_rf_option(int argc, char** argv, int checker);
void tar_uf_option(int argc, char** argv, int checker);
void tar_xf_option(int argc, char** argv, int checker);
void unzip_file(int argc, char** argv, int fd, int checker);
void my_tar(int argc, char** argv, int option);
int my_getopt(int argc, char** argv);
int main(int argc, char** argv) ;

#endif