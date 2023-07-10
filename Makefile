CC = gcc
TARGET = my_tar 
SOURCE = my_tar.c
CFLAGS = -Wall -Wextra -Werror

.PHONY : fclean re

$(TARGET) : $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

fclean :
	@rm -rf $(TARGET)

re : fclean