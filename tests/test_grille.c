
#include "../grille.h"
#include <check.h>

/* Vérifie que toutes les cases sont initialisées avec un espace. */
START_TEST(test_initialiser_grille_vide) {
  initialiser_grille();

  for (int ligne = 0; ligne < TAILLE_GRILLE; ligne++) {
    for (int colonne = 0; colonne < TAILLE_GRILLE; colonne++) {
      ck_assert_int_eq(grille[ligne][colonne], ' ');
    }
  }
}
END_TEST

/* Vérifie que l'initialisation efface une ancienne partie. */
START_TEST(test_reinitialiser_grille) {
  for (int ligne = 0; ligne < TAILLE_GRILLE; ligne++) {
    for (int colonne = 0; colonne < TAILLE_GRILLE; colonne++) {
      grille[ligne][colonne] = 'X';
    }
  }

  initialiser_grille();

  for (int ligne = 0; ligne < TAILLE_GRILLE; ligne++) {
    for (int colonne = 0; colonne < TAILLE_GRILLE; colonne++) {
      ck_assert_int_eq(grille[ligne][colonne], ' ');
    }
  }
}
END_TEST

Suite *grille_suite(void) {
  Suite *suite = suite_create("Grille");
  TCase *test_case = tcase_create("Initialisation");

  tcase_add_test(test_case, test_initialiser_grille_vide);
  tcase_add_test(test_case, test_reinitialiser_grille);

  suite_add_tcase(suite, test_case);

  return suite;
}

int main(void) {
  Suite *suite = grille_suite();
  SRunner *runner = srunner_create(suite);

  srunner_run_all(runner, CK_NORMAL);

  int echecs = srunner_ntests_failed(runner);

  srunner_free(runner);

  return echecs == 0 ? 0 : 1;
}
