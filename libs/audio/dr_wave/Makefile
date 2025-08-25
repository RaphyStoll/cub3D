# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: raphalme <raphalme@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/07 14:35:00 by raphalme         #+#    #+#              #
#    Updated: 2025/08/07 14:35:00 by raphalme         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# WAV Analyser Library Makefile
NAME = libdrwav_analyser.a
EXAMPLE = wav_analyser_example

# Directories
SRCDIR = .
OBJDIR = objects
INCDIR = .

# Source files
SRCS =\
	analysis/analysis_free.c \
	analysis/check_audio_quality.c \
	analysis/check_bit_depth.c \
	analysis/check_channels.c \
	analysis/check_duration.c \
	analysis/check_file_size.c \
	analysis/dr_wav_analyser.c \
	analysis/dr_wav_checker.c \
	analysis/dr_wav_file_analyser.c \
	dr_wav_wrapper.c \
	analysis/drwav_print_analyser.c

EXAMPLE_SRC = wav_analyser_example.c
OBJS = $(SRCS:%.c=$(OBJDIR)/%.o)
TOTAL_OBJS := $(words $(OBJS))
PROGRESS_FILE := $(OBJDIR)/.progress
PROGBAR_LEN ?= 30
EXAMPLE_OBJ = $(OBJDIR)/$(EXAMPLE_SRC:%.c=%.o)

# Compiler settings
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99
INCLUDES = -I$(INCDIR) -I../../../includes -I../../../libs/libft/includes
LIBS = -L../../../libs/libft -lft

# Colors for output
GREEN = \033[0;32m
YELLOW = \033[0;33m
RED = \033[0;31m
NC = \033[0m # No Color

# Default target
all: $(NAME)

# Create library
$(NAME): $(OBJDIR) $(OBJS)
	@echo "$(YELLOW)Creating dr_wav_analyser library...$(NC)"
	@ar rcs $(NAME) $(OBJS)
	@echo "$(GREEN)✅ Library $(NAME) created successfully!$(NC)"

# Create object directory
$(OBJDIR):
	@mkdir -p $(OBJDIR)

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@count=$$(cat $(PROGRESS_FILE) 2>/dev/null || echo 0); \
	total=$(TOTAL_OBJS); [ $$total -le 0 ] && total=1; \
	[ $$count -ge $$total ] && count=0; \
	count=$$((count+1)); echo $$count > $(PROGRESS_FILE); \
	percent=$$(( (count*100)/total )); \
	bar_len=$(PROGBAR_LEN); filled=$$(( (percent*bar_len)/100 )); \
	bar=""; i=0; while [ $$i -lt $$filled ]; do bar="$$bar#"; i=$$((i+1)); done; \
	printf "\r[%-*s] %3d%% (%d/%d) Compiling: %s" $$bar_len "$$bar" $$percent $$count $$total "$<"; \
	[ $$count -eq $$total ] && printf "\n" || true

# Build example program
example: $(NAME) $(EXAMPLE_OBJ)
	@echo "$(YELLOW)Building example program...$(NC)"
	@$(CC) $(CFLAGS) $(INCLUDES) $(EXAMPLE_OBJ) -o $(EXAMPLE) -L. -ldrwav_analyser $(LIBS)
	@echo "$(GREEN)✅ Example program $(EXAMPLE) built successfully!$(NC)"
	@echo "$(GREEN)Run with: ./$(EXAMPLE)$(NC)"

# Test the analyser with sample files
test: example
	@echo "$(YELLOW)Testing WAV analyser...$(NC)"
	@if [ -f "$(EXAMPLE)" ]; then \
		echo "$(GREEN)Running analyser example...$(NC)"; \
		./$(EXAMPLE); \
	else \
		echo "$(RED)Example program not found. Run 'make example' first.$(NC)"; \
	fi

# Analyze actual project audio files
analyze-project: example
	@echo "$(YELLOW)Analyzing cub3D audio assets...$(NC)"
	@if [ -d "../../../assets/sounds" ]; then \
		echo "$(GREEN)Found audio assets directory$(NC)"; \
		find ../../../assets/sounds -name "*.wav" -exec echo "Analyzing: {}" \; ; \
	else \
		echo "$(YELLOW)No assets/sounds directory found. Create some WAV files to analyze.$(NC)"; \
	fi

# Clean object files
clean:
	@echo "$(YELLOW)Cleaning object files...$(NC)"
	@rm -rf $(OBJDIR)
	@echo "$(GREEN)✅ Object files cleaned$(NC)"

# Clean everything
fclean: clean
	@echo "$(YELLOW)Cleaning library and executables...$(NC)"
	@rm -f $(NAME)
	@rm -f $(EXAMPLE)
	@echo "$(GREEN)✅ All files cleaned$(NC)"

# Rebuild everything
re: fclean all

# Install to main project
install: $(NAME)
	@echo "$(YELLOW)Installing to main cub3D project...$(NC)"
	@cp $(NAME) ../../../libs/
	@cp dr_wav_analyser.h ../../../includes/
	@echo "$(GREEN)✅ dr_wav_analyser installed to project$(NC)"

# Show help
help:
	@echo "$(GREEN)dr_wav_analyser Makefile Help$(NC)"
	@echo "================================"
	@echo "$(YELLOW)Available targets:$(NC)"
	@echo "  all              - Build the library"
	@echo "  example          - Build example program"
	@echo "  test             - Run example tests"
	@echo "  analyze-project  - Analyze actual cub3D audio files"
	@echo "  install          - Install library to main project"
	@echo "  clean            - Remove object files"
	@echo "  fclean           - Remove all generated files"
	@echo "  re               - Rebuild everything"
	@echo "  help             - Show this help"
	@echo ""
	@echo "$(YELLOW)Usage examples:$(NC)"
	@echo "  make example && ./wav_analyser_example"
	@echo "  make analyze-project"
	@echo "  make install"

.PHONY: all example test analyze-project clean fclean re install help
