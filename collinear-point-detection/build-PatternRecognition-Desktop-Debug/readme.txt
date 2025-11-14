/**********************************************************************
 *  Mönsterigenkänning readme.txt
 **********************************************************************/

/**********************************************************************
 *  Empirisk    Fyll i tabellen nedan med riktiga körtider i sekunder
 *  analys      när det känns vettigt att vänta på hela beräkningen.
 *              Ge uppskattningar av körtiden i övriga fall.
 *
 **********************************************************************/
    
      N       brute       sortering
 ----------------------------------
    150	0,031		0,034
    200	0,089		0,062
    300	0,306		0,116
    400	0,680		0,181
    800	4,920		0,793
   1600	38,381		2,880
   3200	~600?		11,232
   6400	~10000?	44,938
  12800	~1000000?	~300?


/**********************************************************************
 *  Teoretisk   Ge ordo-uttryck för värstafallstiden för programmen som
 *  analys      en funktion av N. Ge en kort motivering.
 *
 **********************************************************************/

Brute:	O(n^4)
Motivering: "Algoritmen" innehåller 4 nivåer av for-loopar som var och en traverserar samlingen av punkter. En iterering över listan hade haft tidskomplexitet O(n), men eftersom det är 4 st nästlade loopar blir det O(n*n*n*n) = O(n^4).

Sortering: O(n^2)
Motivering: Samma motivering som för 'Brute' med skillnaden att det nu endast är 2 nivåer av for-loopar som traverserar points-listan.
