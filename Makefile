SHELL = cmd.exe

# ==================================================
# Configuration
# ==================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -Wshadow -std=c99
TARGET  = main.exe

TEST_TARGET     = tests.exe
IA_TEST_TARGET  = tests_ia.exe
COVERAGE_TARGET = coverage/coverage_tests.exe

CHECK_CFLAGS = $(shell pkg-config --cflags check)
CHECK_LIBS   = $(shell pkg-config --libs check)

FORMAT_FILES = $(wildcard *.c *.h tests/*.c tests/*.h)
SRC = $(filter-out main.c,$(wildcard *.c))
TEST_SRC = $(wildcard tests/*.c)

# ==================================================
# Compilation
# ==================================================

all: $(TARGET)

$(TARGET): $(wildcard *.c) $(wildcard *.h)
	$(CC) $(CFLAGS) *.c -o $@

run: all
	.\$(TARGET)

# ==================================================
# Tests unitaires - Check
# ==================================================

$(TEST_TARGET): $(SRC) $(filter tests/test_grille.c,$(TEST_SRC)) $(wildcard *.h)
	$(CC) $(CFLAGS) -O0 -g $(CHECK_CFLAGS) $(SRC) $(filter tests/test_grille.c,$(TEST_SRC)) $(CHECK_LIBS) -o $@

$(IA_TEST_TARGET): $(SRC) $(filter tests/test_ia.c,$(TEST_SRC)) $(wildcard *.h)
	$(CC) $(CFLAGS) -O0 -g $(CHECK_CFLAGS) $(SRC) $(filter tests/test_ia.c,$(TEST_SRC)) $(CHECK_LIBS) -o $@

test: $(TEST_TARGET) $(IA_TEST_TARGET)
	.\$(TEST_TARGET)
	.\$(IA_TEST_TARGET)


# ==================================================
# Coverage - GCC / gcovr
# ==================================================

$(COVERAGE_TARGET): $(SRC) $(filter tests/test_grille.c,$(TEST_SRC)) $(wildcard *.h)
	if not exist coverage mkdir coverage
	$(CC) $(CFLAGS) -O0 -g --coverage $(CHECK_CFLAGS) $(SRC) $(filter tests/test_grille.c,$(TEST_SRC)) $(CHECK_LIBS) -o $@

coverage: $(COVERAGE_TARGET)
	.\coverage\coverage_tests.exe
	gcovr --root . --filter ".*\.c$$" --exclude ".*test_grille\.c$$" --html-details coverage/index.html
	cmd /C start "" "coverage\index.html"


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

check: format-check lint test

# ==================================================
# Nettoyage
# ==================================================

clean:
	@if exist $(TARGET) del /Q $(TARGET)
	@if exist $(TEST_TARGET) del /Q $(TEST_TARGET)
	@if exist $(IA_TEST_TARGET) del /Q $(IA_TEST_TARGET)
	@if exist $(COVERAGE_TARGET) del /Q $(COVERAGE_TARGET)
	@if exist *.o del /Q *.o
	@if exist *.gcda del /Q *.gcda
	@if exist *.gcno del /Q *.gcno
	@if exist coverage rmdir /S /Q coverage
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
	@echo Tests et couverture :
	@echo   make test         Compile et execute les tests unitaires
	@echo   make coverage     Genere le rapport de couverture HTML
	@echo.
	@echo Qualite du code :
	@echo   make format       Formate les fichiers avec Clang-Format
	@echo   make format-check Verifie le formatage sans modifier les fichiers
	@echo   make lint         Analyse le code avec Cppcheck
	@echo   make check        Execute format-check, lint et test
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

.PHONY: all run test coverage format format-check lint check clean help docs