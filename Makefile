# Compilateur et options de compilation
CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2 -Iinclude
LDFLAGS = 

# Nom de l'exécutable final attendu
TARGET  = crashTech

# Dossiers du projet
SRC_DIR = src
OBJ_DIR = obj

# Récupère automatiquement tous les fichiers .c dans src/
SRCS    = $(wildcard $(SRC_DIR)/*.c)
OBJS    = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))
DEPS    = $(OBJS:.o=.d)

# Règle par défaut (exécutée quand on tape juste "make")
all: $(TARGET)

# Étape 2 : Assemble tous les fichiers objets (.o) pour créer l'exécutable crashTech
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

# Étape 1 : Compile chaque fichier .c séparément en fichier objet .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

# Surveille les modifications dans les fichiers .h
-include $(DEPS)

# Supprime les fichiers intermédiaires (.o et .d)
clean:
	rm -rf $(OBJ_DIR)

# Supprime les fichiers intermédiaires ET l'exécutable crashTech
fclean: clean
	rm -f $(TARGET)

# Recompile tout le projet depuis zéro
re: fclean all

.PHONY: all clean fclean re
