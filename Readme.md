# Morpion

Projet Bureau d'Études Informatique (EILCO) : un Morpion en C pour Windows.

## Prérequis

- GCC (MSYS2 UCRT64)
- GNU Make
- Git

```bash
# Terminal MSYS2 UCRT64
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
```

Ajouter `C:\msys64\ucrt64\bin` au PATH Windows, puis dans PowerShell ou CMD :

```powershell
winget install ezwinports.make
```

Rouvrir le terminal et vérifier avec `gcc --version` et `make --version`.

## Installation

```bash
git clone https://github.com/keylian15/Morpion.git
cd Morpion
```

## Utilisation

| Commande | Description |
|---|---|
| `make` | Compile le projet (génère `main.exe`) |
| `make run` | Compile puis lance le jeu |
| `make clean` | Supprime `main.exe` |

Les nouveaux fichiers `.c` doivent être ajoutés à la variable `SRC` du Makefile.

## Contributeurs

- [Keylian Turbé](https://github.com/keylian15)
- [Romain Siame](https://github.com/rommick59)
- [Salwa Elkadiri](https://github.com/SoosCode-100)

## Liens

- [Rapports non officiels (Google Docs)](https://docs.google.com/document/d/1iwlKs16fjbW2h8GjFw0ondsbdVzn43qeNucHU5tn2Vo/edit?tab=t.183b9b4zt5kg)
- [Tableau Trello](https://trello.com/b/swwDk3r7/be-morpion)