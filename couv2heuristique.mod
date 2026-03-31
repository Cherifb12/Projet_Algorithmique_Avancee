// L Lemarchand
// c 2018
// Un point qui est caractérisé par ses coordonnées (x,y).
tuple Tpoint {
        int x;
        int y;
};

// ensemble des points a couvrir qui est initialisé dans le fichier  .dat
{ Tpoint } points = ...;

// matrice des distances
float Distance[points][points];

execute {
// calcul des distances entre les points
        for (var p1 in points)
                for (var p2 in points) {
                        var dx = p1.x - p2.x;
                        var dy = p1.y - p2.y;
                        Distance[p1][p2] = Opl.sqrt(dx*dx + dy*dy);
                }
}
// definition d une antenne avec sa portée et son cout
tuple Tantenne {
        float portee;
        int cout;
};
// ensemble des antennes disponibles qu'on va charger dans le fichier .dat
{ Tantenne } antennes = ...;
// matrice qui indique si deux points sont visibles entre eux 
// 1 pour vrai et 0 pour faux
int visibilite[points][points] = ...;

// variables utiles
{Tpoint} nonCouverts; // points non encore couverts
{Tpoint} tmpCouverts; // sauvegarde des points couverts par une antenne dans une iteration
{Tpoint} bestCouverts; // meilleure ens couvert courant
int select[antennes][points]; // solution qui est une matrice indiquant quelle antenne est placée a quel endroit
float cout = 0.0; // cout totale des antennes utilisees
float temps_execution = 0.0;
// Déclaration de la variable de temps
execute{
        var debut = new Date();
        temps_execution = debut.getTime();
}
// Heuristique
execute {
        // Algorithme heuristique � compl�ter
        nonCouverts.importSet(points); // cad au debut on a aucun point n est couvert
        for(var p in points){
                nonCouverts.add(p);
        }
        while (nonCouverts.size > 0) {      //si il reste encore des points a couvrir
            var bestAntenne = null;         // la meilleure antenne actuelle
            var bestPa =null;       //  meilleur emplacement d antenne
            var bestratio = -1;         //  meilleur rapport couverture/cout
            // parcourir toutes les antennes disponibles
            for (var a in antennes) {
                    // on teste chaque point comme emplacement possible pour une antenne
                for (var pa in points) {
                    tmpCouverts.clear();        // pour supprimer les anciens points couverts avant d ajouter les nouveaux
                    for (var p in nonCouverts) {
                        if (Distance[pa][p] <= a.portee && visibilite[pa][p] == 1) { // ici on respecte les contraintes
                            tmpCouverts.add(p);
                        }
                    }
            // on selectionne l antenne avec le meilleur rapport points couverts / cout
            var ratio = tmpCouverts.size/a.cout ; // nombre de points couverts par unité de cout

                    if (tmpCouverts.size > 0 && ratio > bestratio ) { //on garde la meilleure antenne trouvée
                        bestratio = ratio ;
                        bestAntenne = a;
                        bestPa = pa;
                        bestCouverts.importSet(tmpCouverts);
                    }
                }
            }
            // si on a trouvé une antenne optimale à placer
            if (bestAntenne != null && bestPa != null) {
                    // on marque cette antenne
                select[bestAntenne][bestPa] = 1;
                    //on ajoute son cout au total
                cout += bestAntenne.cout;
                    // mise a jour de la liste des points couverts
                for (var p in bestCouverts) {
                    nonCouverts.remove(p);
                }
            } else {
                break;  // Aucun ajout possible, arrêt
            }
        }
}
execute{
        var fin = new Date();
        temps_execution = (fin.getTime() - temps_execution)/1000;
        writeln("Temps d'execution : ", temps_execution, " secondes.");     // calcul temps d execution 
        writeln("cout : ", cout);
}

// sortie du resultat
execute {
        var sortie = "couv2.res";
        var ofile = new IloOplOutputFile(sortie);
        ofile.writeln(cout);
         // ecrire le temps d execution dans le fichier
        ofile.writeln(temps_execution);
        for(var a in antennes)
                for (var pa in points)
                        if (select[a][pa] == 1)
                                ofile.writeln(a.portee, ", ", pa.x, " ", pa.y);
        //fermer le fichier 
        ofile.close();
        writeln("trace dans ", sortie);
}




