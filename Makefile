CC = gcc
TARGET = my_tar 
SOURCE = my_tar.c
CFLAGS = -g3 -fsanitize=address -Wall -Wextra -Werror

.PHONY : fclean re

$(TARGET) : $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

fclean :
	rm -f $(TARGET)

re : fclean