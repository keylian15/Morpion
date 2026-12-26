#include "../grille.h"
#include "../IA.h"
#include <check.h>

START_TEST(test_ia_facile_joue_la_seule_case_vide) {
  int ligne = 0;
  int colonne = 0;
  const int ligne_vide = 1;
  const int colonne_vide = 2;

  for (int i = 0; i < TAILLE_GRILLE; i++) {
    for (int j = 0; j < TAILLE_GRILLE; j++) {
      grille[i][j] = 'X';
    }
  }
  grille[ligne_vide][colonne_vide] = ' ';

  jouer_ia_facile('O', &ligne, &colonne);

  ck_assert_int_eq(ligne, ligne_vide + 1);
  ck_assert_int_eq(colonne, colonne_vide + 1);
  ck_assert_int_eq(grille[ligne_vide][colonne_vide], 'O');
}
END_TEST

int main(void) {
  Suite *suite = suite_create("IA");
  TCase *test_case = tcase_create("Coups légaux");

  tcase_add_test(test_case, test_ia_facile_joue_la_seule_case_vide);
  suite_add_tcase(suite, test_case);

  SRunner *runner = srunner_create(suite);
  srunner_run_all(runner, CK_NORMAL);

  int echecs = srunner_ntests_failed(runner);
  srunner_free(runner);

  return echecs == 0 ? 0 : 1;
}
