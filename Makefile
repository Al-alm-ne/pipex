# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: alde-alm <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/11/19 13:02:45 by alde-alm          #+#    #+#              #
#    Updated: 2025/03/18 10:30:49 by alde-alm         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Compilador / flags / variaveis

NAME =	pipex
CC =	gcc
CFLAGS =	-Wall -Wextra -Werror -g
AR =	ar -rcs
RM =	rm -f
NORMINETTE =	norminette ./*.c ./*.h
VALGRIND =	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes
GDB =	gdb -q --tui

# Arquivos de origem
SRCS =	pipex.c utils.c lib_utils.c ft_split.c create_child.c

# Arquivos de objeto
OBJS =	$(SRCS:.c=.o)

# Regra para compilar arquivos .c em .o
.c.o:
	@$(CC) $(CFLAGS) -c $< -o $@

# Regra para compilar a biblioteca principal
all:	$(NAME)

# Regra para criar a biblioteca 'push_swap.a'
$(NAME):	$(OBJS)
	@echo "\n--Compiling--"
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "\033[32;1mPipex Compiled.\033[0m\n"

norm:
	@$(NORMINETTE)
# Regra para executar e rodar o valgrind
val:	$(NAME)
	@$(VALGRIND) ./$(NAME) $(ARGS)

# Regra para abrir o gdb
gdb:	$(NAME)
	$(GDB) ./$(NAME)

# Limpeza dos arquivos objeto
clean:
	@${RM} $(OBJS)
	
# Limpeza completa, incluindo a biblioteca	
fclean:	clean
	@$(RM) $(NAME)
	@echo "\n\033[91mDeleting Everything.\033[0m\n"
	
# Recompila tudo
re:	fclean all

# Marcas de alvo
.PHONY:	all clean fclean re
