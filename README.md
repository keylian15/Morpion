# Morpion

Morpion en C pour Windows, réalisé dans le cadre du Bureau d'Études Informatique (EILCO).

- Plusieurs niveaux d'IA (facile, moyenne)
- Sauvegarde et chargement des parties
- Personnalisation (couleurs, symboles)
- Historique : revoir une partie coup par coup et la reprendre
- Interface terminal optimisée (couleurs ANSI, UTF-8)

---

## Prérequis

Le projet fonctionne uniquement sous **Windows** avec **MSYS2 (UCRT64)**. Choisis ce que tu veux faire :

| Pour...                      | Outils nécessaires                |
|------------------------------|-----------------------------------|
| Jouer                        | Git, GCC, Make                    |
| Lancer les tests             | + Check, gcov/gcovr               |
| Générer la documentation     | + Doxygen, Graphviz               |
| Contribuer (qualité du code) | + Clang-Format, Cppcheck          |
| Tout faire (équipe)          | Tous les outils ci-dessus         |

### 1. Installer MSYS2

Télécharge et installe MSYS2 depuis https://www.msys2.org (dossier par défaut `C:\msys64`).

Ajoute `C:\msys64\ucrt64\bin` au **PATH Windows**
(*Paramètres → Variables d'environnement → Path → Nouveau*).

### 2. Installer les outils

Ouvre le terminal **MSYS2 UCRT64** (pas MSYS2 MSYS) et lance la commande qui correspond à ton besoin.

**Jouer**
```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
```

**Tests + couverture**
```bash
pacman -S --needed mingw-w64-ucrt-x86_64-check
pip install gcovr
```
> `gcov` est fourni avec GCC. `gcovr` s'installe via pip (Python requis : `pacman -S --needed mingw-w64-ucrt-x86_64-python-pip`).

**Documentation**
```bash
pacman -S --needed mingw-w64-ucrt-x86_64-doxygen mingw-w64-ucrt-x86_64-graphviz
```

**Qualité du code**
```bash
pacman -S --needed mingw-w64-ucrt-x86_64-clang-tools-extra mingw-w64-ucrt-x86_64-cppcheck
```

**Tout d'un coup**
```bash
pacman -S --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-check \
  mingw-w64-ucrt-x86_64-doxygen \
  mingw-w64-ucrt-x86_64-graphviz \
  mingw-w64-ucrt-x86_64-clang-tools-extra \
  mingw-w64-ucrt-x86_64-cppcheck \
  mingw-w64-ucrt-x86_64-python-pip
pip install gcovr
```

### 3. Installer Git et GNU Make (PowerShell ou CMD)

```powershell
winget install Git.Git
winget install ezwinports.make
```

### 4. Vérifier l'installation

**Rouvre un nouveau terminal** (PowerShell ou CMD), puis :

```bash
gcc --version
make --version
git --version
# Tests
gcovr --version
# Documentation
doxygen --version
dot -V
# Qualité
clang-format --version
cppcheck --version
```

Chaque commande doit afficher un numéro de version. Sinon, vérifie le PATH.

### Versions utilisées par l'équipe

| Outil        | Version |
|--------------|---------|
| GCC          | 16.2.0  |
| GNU Make     | 4.4.1   |
| Check        | 0.15.2-4|
| gcovr        | 8.9     |
| Clang-Format | 23.1.7  |
| Cppcheck     | 2.22.0  |
| Doxygen      | 1.18.0  |
| Graphviz     | 16.1.2  |

---

## Installation

```bash
git clone https://github.com/keylian15/Morpion.git
cd Morpion
```

---

## Utilisation

Toutes les commandes se lancent à la racine du projet. La liste complète est disponible avec :

```bash
make help
```

| Commande        | Description                                | Outils requis     |
|-----------------|--------------------------------------------|-------------------|
| `make help`     | Affiche toutes les commandes disponibles   | Make              |
| `make`          | Compile le projet (génère `main.exe`)      | GCC, Make         |
| `make run`      | Compile puis lance le jeu                  | GCC, Make         |
| `make test`     | Compile et exécute les tests unitaires     | Check             |
| `make coverage` | Génère le rapport de couverture de code    | gcov, gcovr       |
| `make format`   | Formate le code source                     | Clang-Format      |
| `make lint`     | Analyse statique du code                   | Cppcheck          |
| `make docs`     | Génère la documentation technique (HTML)   | Doxygen, Graphviz |
| `make clean`    | Supprime les fichiers générés              | Make              |

> Les nouveaux fichiers `.c` doivent être ajoutés à la variable `SRC` du Makefile.

### Raccourcis en jeu

- Saisies de lignes et colonnes entre **1** et **3**
- Taper **7** à tout moment pour quitter

---

## Contributeurs

- [Keylian Turbé](https://github.com/keylian15)
- [Romain Siame](https://github.com/rommick59)
- [Salwa Elkadiri](https://github.com/SoosCode-100)

---

## Liens

- [Documentation technique](https://keylian15.github.io/Morpion/)
- [Tableau Trello](https://trello.com/b/swwDk3r7/be-morpion)
- [Rapport officiel](Documents/Rapport_Morpion_3.pdf)