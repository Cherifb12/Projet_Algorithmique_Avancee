#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>  // ajout pour la gestion du temps d'exécution
#define MAXANTENNES 10
#define MAXPOINTS 1000

typedef struct {
	float portee;
	int cout;
} antenne_t;

// declaration des variables globales
int NbAntennes;   // nombre d'antennes disponibles
antenne_t Antennes[MAXANTENNES];  // tableau contenant les antennes

int NbPoints;
float Distances[MAXPOINTS][MAXPOINTS]; // matrice des distances entre les points
int Visibilite[MAXPOINTS][MAXPOINTS]; // matrice indiquant la visibilité entre les points

// fonction pour lire les données du fichier de couverture
void readCouverture(char *filename)
{
	FILE *fp = fopen(filename, "r");
	if (!fp) exit(0);
    // lecture des antennes
	fscanf(fp, "%d", &NbAntennes);
	for (int a=0; a<NbAntennes; a++)
		fscanf(fp, "%f%d", &(Antennes[a].portee),
				   &(Antennes[a].cout));
    // lecture des points et de leur visibilité
	fscanf(fp, "%d", &NbPoints);
	for (int i=0; i<NbPoints; i++)
		for (int j=0; j<NbPoints; j++)
			fscanf(fp, "%f%d", 
				&(Distances[i][j]),
				&(Visibilite[i][j]));
}
// fonction heuristique pour sélectionner les antennes et couvrir un maximum de points
int couvrir(int select[MAXANTENNES][MAXPOINTS])
{
float cout = 0.0;
    int nonCouverts[MAXPOINTS];   // tableau des points non couverts
    for (int i = 0; i < NbPoints; i++) nonCouverts[i] = 1; // tous les points sont non couverts au début

    while (1) {
        int bestAntenne = -1;
        int bestPoint = -1;
        int bestCouverts = 0;
        float bestRatio = -1.0;

        // parcourir toutes les antennes disponibles 
        for (int a = 0; a < NbAntennes; a++) {
            // tester chaque point comme emplacement possible pour une antenne
            for (int pa = 0; pa < NbPoints; pa++) {
                int couverts = 0;

                // vérifier quels points non couverts peuvent être couverts par cette antenne
                for (int p = 0; p < NbPoints; p++) {
                    if (nonCouverts[p] && Distances[pa][p] <= Antennes[a].portee && Visibilite[pa][p]) {
                        couverts++;
                    }
                }

                // calculer le rapport couverture/coût
                if (couverts > 0) {
                    float ratio = (float)couverts / Antennes[a].cout;
                    if (ratio > bestRatio) { // Garder la meilleure antenne trouvée
                        bestRatio = ratio;
                        bestAntenne = a;
                        bestPoint = pa;
                        bestCouverts = couverts;
                    }
                }
            }
        }

        // si aucune antenne n a été trouvee on va arreter 
        if (bestAntenne == -1) break;

        // sélectionner cette antenne
        select[bestAntenne][bestPoint] = 1;
        cout += Antennes[bestAntenne].cout;

        // on va mettre à jour les points couverts
        for (int p = 0; p < NbPoints; p++) {
            if (nonCouverts[p] && Distances[bestPoint][p] <= Antennes[bestAntenne].portee && Visibilite[bestPoint][p]) {
                nonCouverts[p] = 0;
            }
        }
    }

    return cout;
}

int main(char argc, char *argv[])
{
	char *filename = "c.dat";   // fichier de données par défaut
        // vérification des arguments et exécution du modèle si nécessaire
	if (argc == 2) {
		filename = argv[1];
		char cmd[1024];

sprintf(cmd, "/home/commun_depinfo/enseignants/lemarchand/CPLEX_Studio126/opl/bin/x86-64_linux/oplrun dat2cprog.mod %s", argv[1]);		
system(cmd);
		sleep(1);
	}
        // lecture des données depuis le fichier
	readCouverture("c.dat");

	printf("from %s: read %d points and %d antennas problem\n", 
			filename, NbPoints, NbAntennes);

	int select[MAXANTENNES][MAXPOINTS];   //tableau de sélection
    clock_t start = clock();  // la on démarre le chronomètre    
	// appel à l'heuristique
	int cout = couvrir(select);
    clock_t end = clock();  // arrêter le chronomètre
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;  // calcul du temps d'exécution
	// affichage des antennes sélectionnées et leurs emplacements
	for(int a=0; a<NbAntennes; a++)
		for(int p=0; p<NbPoints; p++)
			if (select[a][p] == 1)
				printf("ant %d at point %d\n", a+1, p+1);
    // affichage du coût total
	printf("cost : %d\n", cout);
    // ecrire le temps d'exécution le coût et les points dans un fichier 
    FILE *outputFile = fopen("resultats_heuristique_c.res", "w");
    if (outputFile != NULL) {
        fprintf(outputFile, "%d\n", cout);
        fprintf(outputFile, "%.6f secondes\n", time_spent);
        
        // sauvegarde des antennes placées
        for (int a = 0; a < NbAntennes; a++) {
            for (int p = 0; p < NbPoints; p++) {
                if (select[a][p] == 1) {
                    fprintf(outputFile, "Antenne: %d à Point: %d\n", a + 1, p + 1);
                }
            }
        }
        
        fclose(outputFile);  // fermeture du fichier
    } else {
        printf("Erreur lors de l'ouverture du fichier de résultats.\n");
    }

}



