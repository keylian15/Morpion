SHELL = cmd.exe

# ==================================================
# Configuration
# ==================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -Wshadow -std=c99
TARGET  = main.exe

FORMAT_FILES = $(wildcard *.c *.h)

# ==================================================
# Compilation
# ==================================================

all: $(TARGET)

$(TARGET): $(wildcard *.c) $(wildcard *.h)
	$(CC) $(CFLAGS) *.c -o $@

run: all
	.\$(TARGET)

# ==================================================
# Formatage - Clang-Format
# ==================================================

format:
	clang-format -i $(FORMAT_FILES)

format-check:
	clang-format --dry-run --Werror $(FORMAT_FILES)

# ==================================================
# Analyse statique - Cppcheck
# ==================================================

lint:
	cppcheck --enable=warning,style,performance,portability --inline-suppr --suppress=unusedStructMember --std=c99 --language=c --error-exitcode=1 $(FORMAT_FILES)

# ==================================================
# Vérification globale
# ==================================================

check: format-check lint

# ==================================================
# Nettoyage
# ==================================================

clean:
	@if exist $(TARGET) del /Q $(TARGET)
	@if exist *.o del /Q *.o
	@if exist docs\html rmdir /S /Q docs\html
	@if exist docs\latex rmdir /S /Q docs\latex

# ==================================================
# Aide
# ==================================================

help:
	@echo.
	@echo ===== MORPION - COMMANDES DISPONIBLES =====
	@echo.
	@echo Compilation et execution :
	@echo   make              Compile le jeu
	@echo   make run          Compile et lance le jeu
	@echo   make clean        Supprime les fichiers generes
	@echo.
	@echo Qualite du code :
	@echo   make format       Formate les fichiers avec Clang-Format
	@echo   make format-check Verifie le formatage sans modifier les fichiers
	@echo   make lint         Analyse le code avec Cppcheck
	@echo   make check        Execute format-check et lint
	@echo.
	@echo Documentation :
	@echo   make docs         Genere la documentation HTML avec Doxygen
	@echo.
	@echo Aide :
	@echo   make help         Affiche cette aide
	@echo.

# ==================================================
# Documentation - Doxygen
# ==================================================

docs:
	doxygen Doxyfile
	cmd /C start "" "docs\html\index.html"

.PHONY: all run format format-check lint check clean help docs