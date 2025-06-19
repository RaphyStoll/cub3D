NAME = libft.a

OBJ_DIR = obj
SRCDIR = libft/src
PRINTFDIR = libft/ft_printf/src
DEBUGDIR = libft/ft_debug/src
SNPRINTFDIR = libft/ft_snprintf/src

CC = cc
CFLAGS = -Wall -Wextra -Werror -I./include -Ift_debug/include -I$(PRINTFDIR) -Ift_snprintf/include -Iincludes


LIBFT_SRC =	$(SRCDIR)/ft_bzero.c $(SRCDIR)/ft_calloc.c \
			$(SRCDIR)/ft_htol.c $(SRCDIR)/ft_isalnum.c $(SRCDIR)/ft_isalpha.c \
			$(SRCDIR)/ft_isascii.c $(SRCDIR)/ft_isblank.c $(SRCDIR)/ft_isdigit.c \
			$(SRCDIR)/ft_isprint.c $(SRCDIR)/ft_isspace.c $(SRCDIR)/ft_itoa.c \
			$(SRCDIR)/ft_lstadd_back.c $(SRCDIR)/ft_lstadd_front.c $(SRCDIR)/ft_lstclear.c \
			$(SRCDIR)/ft_lstdelone.c $(SRCDIR)/ft_lstiter.c $(SRCDIR)/ft_lstlast.c \
			$(SRCDIR)/ft_lstmap.c $(SRCDIR)/ft_lstnew.c $(SRCDIR)/ft_lstremove.c \
			$(SRCDIR)/ft_lstsize.c $(SRCDIR)/ft_lstsub.c $(SRCDIR)/ft_memchr.c \
			$(SRCDIR)/ft_memcmp.c $(SRCDIR)/ft_memcpy.c $(SRCDIR)/ft_memmove.c \
			$(SRCDIR)/ft_memset.c $(SRCDIR)/ft_putchar_fd.c $(SRCDIR)/ft_putstr_fd.c \
			$(SRCDIR)/ft_realloc.c $(SRCDIR)/ft_split.c $(SRCDIR)/ft_strchr.c \
			$(SRCDIR)/ft_strcmp.c $(SRCDIR)/ft_strcpy.c $(SRCDIR)/ft_strdup.c \
			$(SRCDIR)/ft_strend.c $(SRCDIR)/ft_striteri.c $(SRCDIR)/ft_strjoin.c \
			$(SRCDIR)/ft_strlcat.c $(SRCDIR)/ft_strlcpy.c $(SRCDIR)/ft_strlen.c \
			$(SRCDIR)/ft_strmapi.c $(SRCDIR)/ft_strncmp.c $(SRCDIR)/ft_strnstr.c \
			$(SRCDIR)/ft_str_only_spaces.c $(SRCDIR)/ft_strrchr.c $(SRCDIR)/ft_strstr_outside.c \
			$(SRCDIR)/ft_strtrim.c $(SRCDIR)/ft_substr.c $(SRCDIR)/ft_tolower.c \
			$(SRCDIR)/ft_toupper.c $(SRCDIR)/get_next_line.c $(SRCDIR)/set.c \
			$(SRCDIR)/stop_time.c $(SRCDIR)/ft_atoi.c

FT_DEBUG_SRC =	$(DEBUGDIR)ft_debug.c $(DEBUGDIR)ft_vdprintf.c

FT_PRINTF_SRC = $(PRINTFDIR)/ft_printf.c $(PRINTFDIR)/src/src/free_spec.c $(PRINTFDIR)/src/inner_length.c \
				$(PRINTFDIR)/src/null_str.c $(PRINTFDIR)/src/output_general.c $(PRINTFDIR)/src/output_general2.c \
				$(PRINTFDIR)/src/output_hex_int_ptr.c $(PRINTFDIR)/src/output_str_char.c $(PRINTFDIR)/src/parse_format_str.c \
				$(PRINTFDIR)/src/split_format_str.c

FT_SNPRINTF_SRC =	$(SNPRINTFDIR)/src/ft_buffer_utils.c $(SNPRINTFDIR)/src/ft_itoa.c \
					$(SNPRINTFDIR)/src/ft_itoa_base.c $(SNPRINTFDIR)/src/ft_snprintf_core.c \
					$(SNPRINTFDIR)/src/ft_snprintf_format_info.c $(SNPRINTFDIR)/src/ft_snprintf_format_numeric_arg.c \
					$(SNPRINTFDIR)/src/ft_snprintf_format_parsing.c $(SNPRINTFDIR)/src/ft_snprintf_numeric_format.c \
					$(SNPRINTFDIR)/src/ft_snprintf_numeric_setup.c $(SNPRINTFDIR)/src/ft_snprintf_padding.c \
					$(SNPRINTFDIR)/src/ft_snprintf_parse_field_width.c $(SNPRINTFDIR)/src/ft_snprintf_parse_precision.c \
					$(SNPRINTFDIR)/src/ft_snprtinf_process_non_format_chars.c $(SNPRINTFDIR)/src/ft_snprtinf_string_precision.c \
					$(SNPRINTFDIR)/src/ft_utoa.c $(SNPRINTFDIR)/src/utils.c

SOURCES = $(LIBFT_SRC) $(FT_DEBUG_SRC) $($(PRINTFDIR)_SRC) $(FT_SNPRINTF_SRC)
OBJECTS = $(SOURCES:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJECTS)
	@mkdir -p $(OBJ_DIR)
	ar rcs $(NAME) $(OBJECTS)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
