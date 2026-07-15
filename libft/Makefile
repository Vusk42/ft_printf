# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: marudlof <marudlof@42angouleme.fr>         +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/13 11:28:44 by marudlof          #+#    #+#              #
#    Updated: 2025/10/22 22:55:00 by marudlof         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# **************************************************************************** #
# 								NAME PROJECT				   				   #
# **************************************************************************** #
NAME	=	libft.a

# **************************************************************************** #
#								COMMANDS									   #
# **************************************************************************** #

AR		=	ar rcs
CC		=	cc
CFLAGS	=	-Wall -Wextra -Werror

SRC_CHECK	:=	ft_isalnum.c ft_isalpha.c ft_isascii.c ft_isdigit.c ft_isprint.c ft_isspace.c

SRC_LIST	:=	ft_lstadd_back.c ft_lstadd_front.c ft_lstclear.c ft_lstdelone.c ft_lstiter.c ft_lstlast.c ft_lstmap.c ft_lstnew.c ft_lstsize.c

SRC_MEM		:=	ft_bzero.c ft_calloc.c ft_memchr.c ft_memcmp.c ft_memcpy.c ft_memmove.c ft_memset.c

SRC_PRINT	:=	ft_putchar_fd.c ft_putendl_fd.c ft_putnbr_fd.c ft_putstr_fd.c ft_putuhexa_fd.c ft_putunbr_base_fd.c

SRC_STRING	:=	ft_atoi.c ft_itoa.c ft_split.c ft_strchr.c ft_strdup.c ft_striteri.c ft_strjoin.c ft_strlcat.c ft_strlcpy.c ft_strlen.c ft_strmapi.c ft_strncmp.c ft_strnstr.c ft_strrchr.c ft_strtrim.c ft_substr.c ft_tolower.c ft_toupper.c ft_nbrlen_base.c ft_unbrlen_base.c

SRC_MATH	:= ft_abs.c

SRCS	:=	$(SRC_CHECK) $(SRC_MEM) $(SRC_PRINT) $(SRC_STRING) $(SRC_MATH) $(SRC_LIST)

OBJS		:=	$(SRCS:%.c=%.o)

# **************************************************************************** #
# 								     RULES									   #
# **************************************************************************** #

all: $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o  $@

$(NAME): $(OBJS)
	$(AR) $(NAME) $(OBJS)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
