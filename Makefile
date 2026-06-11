NAME = cub3d
CC = cc
CFLAGS = -Wall -Wextra -Werror -I include

ifeq ($(USE_MLX_STUB),1)
CFLAGS += -DUSE_MLX_STUB
endif
MLX_FLAGS = -lmlx -lXext -lX11 -lm

ifeq ($(USE_MLX_STUB),1)
MLX_FLAGS = -lm
endif
SRCDIR = src
OBJDIR = obj
SRCS = $(SRCDIR)/main.c $(SRCDIR)/parser.c $(SRCDIR)/map.c $(SRCDIR)/raycast.c $(SRCDIR)/renderer.c $(SRCDIR)/events.c $(SRCDIR)/utils.c $(SRCDIR)/textures.c

ifeq ($(USE_MLX_STUB),1)
SRCS += $(SRCDIR)/mlx_stub.c
endif

OBJS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))

all: $(NAME)

$(NAME): $(OBJDIR) $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(MLX_FLAGS)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: $(SRCDIR)/%.c include/cub3d.h | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

bonus:
	@echo "No bonus rule implemented"

.PHONY: all clean fclean re bonus
