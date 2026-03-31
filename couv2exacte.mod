// Couverture
tuple Tpoint {
	int x;
	int y;
};

{ Tpoint } points = ...;

tuple Tantenne {
	float portee;  // coordonne x du point
	int prix;    // coordonne y du point
};

{ Tantenne } antennes = ...;

int visibilite[points][points] = ...;
float temps_execution = 0.0;


execute{
        var debut = new Date();
        temps_execution = debut.getTime();
}

// definir Distances[][]  
float distances[points][points] ;

// initialiser en utilisant  Opl.sqrt()

execute { 
 for(var p1 in points)
  for(var p2 in points)
   distances[p1][p2] = Opl.sqrt((p1.x-p2.x)*(p1.x-p2.x) + (p1.y-p2.y)*(p1.y-p2.y)); 

 }
// une solution = liste des antennes possibles qui sont allumees: SELECT[a][pa]=1

// definir SELECT
dvar boolean SELECT[antennes][points];  

// minimiser le cout total des antennes choisies
minimize (sum(a in antennes , pa in points) SELECT[a][pa] * a.prix);

subject to {
    forall(pcouv in points)
    sum(a in antennes, pa in points : (distances[pcouv][pa]<= a.portee) && visibilite[pcouv][pa] ==1 ) SELECT[a][pa] >= 1 ;
 
}
// afin de calculer le temps d execution 
execute{
         var fin = new Date();
         temps_execution = (fin.getTime() - temps_execution)/1000;   // calcul temps d execution 
         writeln("Temps d'execution : ", temps_execution, " secondes.");
       
}

// sortie du résultat
execute {
    var sortie = "couv2exacte.res";      
    var ofile = new IloOplOutputFile(sortie);   // creer un fichier de sortie 

    // initialiser le cout 
    /// pour accumuler le cout total des antennes selectionnees
    var coutTotal = 0;   

    //calculer le cout totale 
    for (var a in antennes) {   //parcourir toutes les antennes 
        for (var p in points) {    //parcourir les points 
            if (SELECT[a][p] == 1) {
                coutTotal += SELECT[a][p] * a.prix;  //ajouter le prix de l antenne au cout total
            }
        }
    }
    // ecrire le cout total et le temps d execution dans le fichier de sortie
    ofile.writeln(coutTotal);
    ofile.writeln(temps_execution);

    // ecrire les antennes selectionnees et leurs coordonnees
    for(var a in antennes) {
        for(var p in points) {
            if (SELECT[a][p] == 1) {   // si l antenne a est activée pour le point p 
                ofile.writeln("Antenne: ", a.portee, ", Point: (", p.x, ", ", p.y, ")"); // ecrire dans le fichier
            }
        }
    }
    // fermer le fichier 
    ofile.close();
    // affichage dans le terminal 
    writeln("trace dans ", sortie);
}