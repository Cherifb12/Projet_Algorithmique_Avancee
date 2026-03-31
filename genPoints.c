#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// genPoints <nbPoints> [<seed>]
// les points sont à la fois les points à couvrir et les points possibles pour les antennes

int main(int argc, char *argv[]) 
{
    int i, j;
    int n = atoi(argv[1]); // convertit le premier argument en entier
    int Px[n], Py[n];
    int points_generated[100][100] = {0};  // tableau pour éviter de générer deux fois le même point

    if (argc < 2) goto usage; // verification du nombre de paramètres
    // initialisation du générateur aeatoire avec l'heure actuelle si une graine n'est pas fournie
    if (argc == 3) srand(atoi(argv[2]));  // si une graine est fournie
    else srand(time(NULL));  // Si aucune graine, utilise l'heure actuelle pour avoir une graine aléatoire

    // debut de la génération des points
    printf("points = {\n");

    // Génération des points uniques
    for (int generated = 0; generated < n;) {
        int x = rand() % 100;  // coordonnée x entre 0 et 99
        int y = rand() % 100;  // coordonnée y entre 0 et 99

        if (!points_generated[x][y]) {  // verifie si le point n'a pas encore ete genere
            points_generated[x][y] = 1; // marque ce point comme genere
            Px[generated] = x;
            Py[generated] = y;
            printf("  <%d, %d>%s\n", x, y, (generated + 1 < n) ? "," : "");
            generated++;
        }
    }
    printf("};\n");

    // generation de la matrice de visibilite
    printf("visibilite = [\n");
    for (int i = 0; i < n; i++) {
        printf("  [ ");
        for (int j = 0; j < n; j++) {
            if (i == j) {
                printf("1");
            } else {
                printf("%d", rand() % 2);  // genere aléatoirement 0 ou 1 pour la visibilite
            }
            if (j < n - 1) printf(" ");  // ajoute un espace sauf pour le dernier élément
        }
        printf(" ]\n");
    }
    printf("];\n");

    return 0;

usage:
    fprintf(stderr, "usage: %s <nbPoints> [<seed>]\n", argv[0]);
    return 1;
}
