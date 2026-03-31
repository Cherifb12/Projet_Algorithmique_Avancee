#!/bin/csh

# genere une serie de problemes de couverture
set trials = 10

# la description des antennes
rm -f tmpantennes.dat
cat << FIN > tmpantennes.dat
antennes = {
< 3.6, 120 >,
< 1.4, 100 >
< 0.4, 10 >
};
FIN

foreach i (`seq $trials`)
	rm -f tmpcouverture.dat
	cp tmpantennes.dat tmpcouverture.dat 
	./genPoints 100 $i >> tmpcouverture.dat 
	oplrun couv2heuristique.mod tmpcouverture.dat 
	echo val trial $i " : " `head -1 couv2.res` 
end



