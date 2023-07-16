#include "my_tar.h"

int my_getopt(int argc, char** argv){
    int flag = 0;
    
    for(int i = 1; i < argc; i++){
        if(argv[i][0] == '-'){
            if(my_strcmp(argv[i], "-cf") == 0)
                return 6; 
            if(my_strcmp(argv[i], "-tf") == 0)
                return 7;
            if(my_strcmp(argv[i], "-rf") == 0)
                return 8;
            if(my_strcmp(argv[i], "-uf") == 0)
                return 9;
            if(my_strcmp(argv[i], "-xf") == 0)
                return 10;
            if(my_strcmp(argv[i], "-c") == 0)
                flag = 1;
            if(my_strcmp(argv[i], "-t") == 0)
                flag = 2;
            if(my_strcmp(argv[i], "-r") == 0)
                flag = 3;
            if(my_strcmp(argv[i], "-u") == 0)
                flag = 4;
            if(my_strcmp(argv[i], "-x") == 0)
                flag = 5;
        }
        if(flag != 0 && my_strcmp(argv[i+1], "-f") == 0){
            return flag;
        }
    }
    return -1;
}


int main(int argc, char** argv) {

    if(argc == 1)
        my_putstr("my_tar: You must specify one of the '-Acdtrux', '--delete' or '--test-label' options\nTry 'tar --help' or 'tar --usage' for more information.\n", 2);

    int option = my_getopt(argc, argv);
    if(argc == 2 || (argc == 3 && option < 6))
        my_putstr("my_tar: option requires an argument -- 'f'\nTry 'tar --help' or 'tar --usage' for more information.\n" , 2);

    my_tar(argc, argv, option);

    return 0;
}