#include "menu.h"
#include "utils.h"
#include <stdlib.h>
#include <time.h>

int main(void) {
  init_console();
  srand((unsigned int)time(NULL));
  afficher_menu();
  return 0;
}