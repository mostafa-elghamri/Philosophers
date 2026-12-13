NAME = philo

CC = gcc
CFLAGS = -Wall -Wextra -Werror #-fsanitize=thread
SRCS = philo.c time.c routine.c validate_input.c supervisor.c routine2.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.SECONDARY: $(OBJS)

.PHONY: all clean fclean re
