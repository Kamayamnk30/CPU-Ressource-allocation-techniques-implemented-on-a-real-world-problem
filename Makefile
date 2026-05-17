
# Makefile

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c11
LDFLAGS = -lm

# Fichiers sources
SRCS = main.c utils.c priority_demand.c dynamic_priority.c scheduling.c indicators.c
OBJS = $(SRCS:.c=.o)
HEADERS = bloc.h priority_demand.h dynamic_priority.h scheduling.h indicators.h

# Nom de l'exécutable
TARGET = gestion_energie

# Règle par défaut
all: $(TARGET)

# Compilation de l'exécutable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Compilation réussie ! Exécutable: $(TARGET)"

# Compilation des fichiers objets
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des fichiers générés
clean:
	rm -f $(OBJS) $(TARGET)
	@echo "Fichiers nettoyés"

# Nettoyage complet
distclean: clean
	rm -f *~ *.bak
	@echo "Nettoyage complet effectué"

# Exécuter le programme
run: $(TARGET)
	./$(TARGET)

# Vérification de la syntaxe (sans exécution)
check:
	$(CC) $(CFLAGS) -fsyntax-only $(SRCS)
	@echo "Vérification syntaxique réussie"

# Recompilation complète
rebuild: clean all

# Aide
help:
	@echo "Commandes disponibles:"
	@echo "  make          - Compiler le projet"
	@echo "  make clean    - Supprimer les fichiers objets et l'exécutable"
	@echo "  make run      - Compiler et exécuter le programme"
	@echo "  make check    - Vérifier la syntaxe sans compiler"
	@echo "  make rebuild  - Recompiler complètement le projet"
	@echo "  make help     - Afficher cette aide"

.PHONY: all clean distclean run check rebuild help