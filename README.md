am rezvolvat toate cele 7 cerinte incercand sa folosesc
cat mai multe functii, atat din motive de lizbilitate,
cat si din perspectiva reutilizarii acelor sectiuni de cod
am adaugat comentarii codului pentru ce mi s-a parut relevant

in main am folosit un switch pentru a selecta cerinta dorita
si am declarat structurile pentru cartiere, pachete si postasi
am definit dimensiunile maxime pentru structuri

in cadrul primei cerinte am afisat datele citite de la tastatura 
in formatul dorit

pentru cerinta 2 am extras idCartier, strada si numarul folosind
vectorul adresa, l-am impartit in 3 parti,
am folosit o functie de de calculare a puterilor lui 2

pentru cerinta 3 am folosit doua functii:
una in care distribui pachetele postasilor, 
iar alta pentru a afisa

cerinta 4 a presupus sortarea vectorilor adresa din structura pachete
dupa ce am distribuit pachetele, le-am sortat in functie de prioritate
si greutate prin metoda bubble sort
le-am afisat in mod similar cerintei 3

cerinta 5 a presupus o intoarcere la cerinta 2
am construit 2 functii noi pentru a afla id-ul cartierului,
strada si numarul (cred ca asa ar fi fost indicat sa fac
si pentru cerinta 2)
am codificat mesajul conform formulei indicate, iar dupa
am salvat codurile in cadrul structurii pachete
afisez ca mai devreme

cerinta 6 repet aceleasi operatii ca la cerinta 5 cu exceptia afisarii
pentru fiecare postas, verific fiecare pachet in parte daca va fi supus
alterarii, astfel apelez o functie pentru a verifica
aici verific daca id-ul si codul pachetului au cifre comune
in caz afirmativ, codul va fi inlocuit prin rezultatul intors de
functia alterare
in aceasta functie descopar factorii primi, apoi aplic operatia xor
bitilor corespunzatori
afisez exact ca la cerinta 5, acum codurile fiind modificate

cerinta 7 implica sa reluam pasii de la cerinta 6
in cazul in care codul unui pachet nu se modifica dupa ce este
supus verificarii pentru alterare acesta poate fi considerat corect
astfel calculez o rata de succes folosind pachetele distribuite corect
si numarul total al pachetelor ale fiecarui postas

