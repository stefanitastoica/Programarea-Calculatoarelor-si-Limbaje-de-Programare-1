#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define max_c 33
#define max_p 51

typedef struct {
    int id;
    char* nume;
} cartier;
typedef struct {
    int id, adresa[18], idCartier, strada, numar, prioritate;
    float greutate;
    char* mesaj;
    int codificare_mesaj;
} pachet;
typedef struct {
    int id;
    int nrPachete;
    int pos_pac[51];
} postas;
int putere_2(int n){
    int i = 1;
    while(n){
        i *= 2;
        n--;
    }
    return i;
}
void citire(int* nrC, int* nrP, cartier cartiere[], pachet pachete[]){
    int i, j;
    char temp[101];
    //citim cartierele
    scanf("%d\n", nrC); //golim bufferul de un newline
    //intai citim un string, ii aflam lungimea,
    // ca mai apoi sa alocam corect
    for (i = 0; i < *nrC; i++){
        fgets(temp, sizeof(temp), stdin); //sirul poate avea spatii
        //sterg newline citit de fgets
        temp[strlen(temp) - 1] = '\0';
        cartiere[i].nume = (char*)malloc((strlen(temp) + 1) * sizeof(char));
        strcpy(cartiere[i].nume, temp);
        cartiere[i].id = i;
    }
    //citim pachetele
    scanf("%d\n", nrP);
    for (i = 0; i < *nrP; i++){
        for (j = 0; j < 18; j++)
            scanf("%d", &pachete[i].adresa[j]);
        pachete[i].id = i;
        scanf("%d %f\n", &pachete[i].prioritate, &pachete[i].greutate);
        //citim si alocam in acelasi fel ca la cartiere
        fgets(temp, sizeof(temp), stdin);
        temp[strlen(temp) - 1] = '\0';
        pachete[i].mesaj = (char*)malloc((strlen(temp) + 1) * sizeof(char));
        strcpy(pachete[i].mesaj, temp);
    }
}
void cerinta_1(int* nrC, int* nrP, cartier cartiere[], pachet pachete[]){
    int i, j;
    //afisam datele pe care tocmai le-am citit
    for (i = 0; i < *nrC; i++)
        printf("%d %s\n", cartiere[i].id, cartiere[i].nume);
    for (i = 0; i < *nrP; i++){
        printf("%d\n", pachete[i].id);
        for (j = 0; j < 17; j++){
            printf("%d ", pachete[i].adresa[j]);
        }
        printf("%d", pachete[i].adresa[17]);
        printf("\n%d %.3f\n", pachete[i].prioritate, pachete[i].greutate);
        printf("%s\n", pachete[i].mesaj);
    }
}
void cerinta_2(int nrP, pachet pachete[]){
    int i, j;
    for (i = 0; i < nrP; i++){
        int idCartier = 0, strada = 0, numar = 0;
        printf("%d\n", pachete[i].id);
        // impart vectorul ce contine adresa in 3
        // fac 3 parcurgeri diferite pentru idCartier, strada, numar
        for (j = 0; j < 5; j++){
            if (pachete[i].adresa[j] == 1){
                idCartier += putere_2(4 - j);
            }
        }
        pachete[i].idCartier = idCartier;
        for (j = 5; j < 10; j++){
            if(pachete[i].adresa[j] == 1){
                strada += putere_2(9 - j);
            }
        }
        pachete[i].strada = strada;
        for (j = 10; j < 18; j++){
            if(pachete[i].adresa[j] == 1){
                numar += putere_2(17 - j);
            }
        }
        pachete[i].numar = numar;
        printf("%d %d %d\n",
         pachete[i].idCartier, pachete[i].strada, pachete[i].numar);
    }
}
int afla_id(pachet pachete[], int i) {
    // calculez id-ul cartierului 
    //folosesc primele 5 elemente din vectorul adresa
    int j, idCartier = 0;
    for (j = 0; j < 5; j++){
            if(pachete[i].adresa[j] == 1){
                idCartier += putere_2(4 - j);
            }
        }
    return idCartier;
}
void distribuire(int nrC, int nrP, cartier cartiere[],
                pachet pachete[], postas postasi[]) {
    int i, idCartier, nr;
    for (i = 0; i < nrC; i++){
        postasi[i].id = i;
        postasi[i].nrPachete = 0;
    }
    /*memorez id-urile pachetelor atribuite
    fiecarui postas in vectorul pos_pac[]*/
    for (i = 0; i < nrP; i++){
        idCartier = afla_id(pachete, i);
        /* folosesc variabila nr pentru a salva id-urile
        pachetelor pe pozitia corecta
        nrPachete devine practic lungimea vectorului (nr + 1)*/
        nr = postasi[idCartier].nrPachete;
        postasi[idCartier].nrPachete++;
        postasi[idCartier].pos_pac[nr] = i;
    }
}
void afisare_postasi(int nrC, int nrP, postas postasi[]) {
    int i, j;
    //afisez date despre postasi
    for (i = 0; i < nrC; i++) {
        printf("%d %d", postasi[i].id, postasi[i].nrPachete);
        if (postasi[i].nrPachete != 0) {
            printf("\n");
        }
        for (j = 0; j < postasi[i].nrPachete; j++) {
            printf("%d", postasi[i].pos_pac[j]);
            //conditie pentru a nu afisa spatiu la final de linie
            if (j < postasi[i].nrPachete - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}
void cerinta_3(int nrC, int nrP, cartier cartiere[],
                pachet pachete[], postas postasi[]) {
    distribuire (nrC, nrP, cartiere, pachete, postasi);
    afisare_postasi (nrC, nrP, postasi);
}
void sortare (int nrC, int nrP, cartier cartiere[],
                pachet pachete[], postas postasi[]) {
    int i, j, k;
    for (i = 0; i < nrC; i++) {
    //sortam vectorul: postasi[i].pos_pac[], folosind bubble sort
    for(k = 0; k < postasi[i].nrPachete - 1; k++)
        for(j = 0; j < postasi[i].nrPachete - 1; j++) {
            //intai comparam prioritatile
            if (pachete[postasi[i].pos_pac[j]].prioritate <
             pachete[postasi[i].pos_pac[j + 1]].prioritate) {
                int tmp = postasi[i].pos_pac[j];
                postasi[i].pos_pac[j] = postasi[i].pos_pac[j + 1];
                postasi[i].pos_pac[j + 1] = tmp; 
            }
            // in caz de egalitate comparam greutatile
            else if (pachete[postasi[i].pos_pac[j]].prioritate ==
             pachete[postasi[i].pos_pac[j + 1]].prioritate) {
                if (pachete[postasi[i].pos_pac[j]].greutate <
                 pachete[postasi[i].pos_pac[j + 1]].greutate) {
                    int tmp = postasi[i].pos_pac[j];
                    postasi[i].pos_pac[j] = postasi[i].pos_pac[j + 1];
                    postasi[i].pos_pac[j + 1] = tmp; 
                }
            }
        }
    }
}
void cerinta_4 (int nrC,int nrP, cartier cartiere[],
                pachet pachete[], postas postasi[]) {
    distribuire (nrC, nrP, cartiere, pachete, postasi);
    sortare (nrC, nrP, cartiere, pachete, postasi);
    afisare_postasi (nrC, nrP, postasi);
}
void afla_strada(int nrP, pachet pachete[]){
    /*aflam strada si numarul ca la cerinta 2
    pentru fiecare pachet extragem din adresa
    in aceasta functie folosim doar ultimele 2 parti
    ale vectorului, cartierul l-am aflat prin functia afla_id*/
    int i, j;
    for (i = 0; i < nrP; i++){
        int strada = 0, numar = 0;
        for (j = 5; j < 10; j++){
            if(pachete[i].adresa[j] == 1){
                strada += putere_2(9 - j);
            }
        }
        pachete[i].strada = strada;
        for (j = 10; j < 18; j++){
            if(pachete[i].adresa[j] == 1){
                numar += putere_2(17 - j);
            }
        }
        pachete[i].numar = numar;
    }
}
void codifica_mesaj(int nrP, pachet pachete[]) {
    int i, j, k;
    char cuvinte[256][256]; //vector de siruri
    //pun in vector separatorii (semnele de punctuatie)
    char separatori[10] = {' ', '.', '!', '?', ':', ','};
    for (i = 0; i < nrP; i++) {
        char *p, aux[256]= "";
        k = -1;
        p = strtok(pachete[i].mesaj, separatori);
        while (p != NULL) {
            strcpy(cuvinte[++k], p);
            p = strtok(NULL, separatori);
        }
        //concatenez cuvintele inversate
        for (j = k; j >= 0; j--)
            strcat(aux, cuvinte[j]);
        strcpy(pachete[i].mesaj, aux);
    }
}
void calculeaza_cod(int i, pachet pachete[]) {
    int lenght = strlen(pachete[i].mesaj);
    int cod = 0;
    int j;
    // calculez codul folosind formula
    for (j = 0; j < lenght; j++){
        int nr = pachete[i].mesaj[j];
        cod += j * nr;
    }
    pachete[i].codificare_mesaj = cod %
     (pachete[i].numar * pachete[i].strada + 1);
}
void afisare_mesaje(int nrC, pachet pachete[], postas postasi[]) {
    /*afisarea este asemanatoare cu cea de la cerinta 4
    aici afisez codul fiecarui pachet atribuit unui postas*/
    int i, j;
    for (i = 0; i < nrC; i++) {
        printf("%d %d", postasi[i].id, postasi[i].nrPachete);
        if (postasi[i].nrPachete != 0) {
            printf("\n");
        }
        for (j = 0; j < postasi[i].nrPachete; j++) {
            printf("%d ", postasi[i].pos_pac[j]);
            printf("%d", pachete[postasi[i].pos_pac[j]].codificare_mesaj);
            if (j < postasi[i].nrPachete - 1) {
                printf("\n");
            }
        }
        printf("\n");
    }
}
void cerinta_5(int nrC, int nrP, cartier cartiere[],
                pachet pachete[], postas postasi[]) {
    int i;
    //repet operatiile de la cerinta 4 pentru a obtine mesajele
    distribuire (nrC, nrP, cartiere, pachete, postasi);
    sortare (nrC, nrP, cartiere, pachete, postasi);
    afla_strada (nrP, pachete);
    codifica_mesaj (nrP, pachete);
    //calculez codul fiecarui pachet
    for (i = 0; i < nrP; i++){
        calculeaza_cod (i, pachete);
    }
    afisare_mesaje(nrC, pachete, postasi);
}
int verif_alterare(int id, int cod_vechi){
    int j, v[11] = {0};
    // cifrele din id le voi pune in vector caracteristic
    while (id) {
            v[id % 10] = 1;
            id /= 10;
        }
        // compar cifrele din id si cele din cod
        while (cod_vechi) {
            for(j = 0; j < 10; j++) {
                if (v[j])
                    if (j == cod_vechi % 10)
                        return 1;
            }
        cod_vechi /= 10;
        }        
    return 0;
}
void factori_primi(int id, int fac_primi[], int *nr_fac) {
    /* retin numarul de factori in nr_fac,
    pentru a avea si lungimea vectorului*/
    //abordez mai intai cazurile de exceptie
    if (id == 0) {
       *nr_fac = 1;
       fac_primi[0] = 0;
   }
   else
       if (id == 1) {
           *nr_fac = 1;
           fac_primi[0] = 1;
       }
       //algoritm clasic pentru determinarea factorilor primi
       else {
           int d = 2, p, k = -1;
           while (id != 1) {
               p = 0;
               while (id % d == 0) {
                   id /= d;
                   p = 1;
               }
               if (p > 0)
                   fac_primi[++k] = d;
               d++;
           }
           *nr_fac = k + 1;
       }
}
int alterare(int i, int cod) {
    int fac_primi[32] = {0}, nr_fac = 0, j;
    factori_primi (i, fac_primi, &nr_fac);
    //inversez bitii (functia xor)
    for (j = 0; j < nr_fac; j++) {
        cod ^= (1 << fac_primi[j]);
    }
    //functia returneaza codul alterat
    return cod;
}
void cerinta_6(int nrC, int nrP, cartier cartiere[],
                pachet pachete[], postas postasi[]) {
    //repet pasii de la 5 pentru a putea obtine codurile
    int i, j;
    distribuire (nrC, nrP, cartiere, pachete, postasi);
    sortare (nrC, nrP, cartiere, pachete, postasi);
    afla_strada (nrP, pachete);
    codifica_mesaj (nrP, pachete);
    for (i = 0; i < nrP; i++){
        calculeaza_cod (i, pachete);
    }
    //pentru fiecare postas, verificam pachetele
    for (i = 0; i < nrC; i++){
        for (j = 0; j < postasi[i].nrPachete; j++){
        if(verif_alterare(postasi[i].id,
         pachete[postasi[i].pos_pac[j]].codificare_mesaj)){
            //daca idul si codul au cifre in comun alteram
            pachete[postasi[i].pos_pac[j]].codificare_mesaj =
            alterare(i, pachete[postasi[i].pos_pac[j]].codificare_mesaj);
        }
        }
    }
    // folosesc aceeasi functie ca la cerinta 5 pentru afisare
    // codurile sunt modificate
    afisare_mesaje (nrC, pachete, postasi);
}
void cerinta_7(int nrC, int nrP, cartier cartiere[], pachet pachete[], postas postasi[]) {
    //repet pasii de la 5 pentru a putea obtine codurile
    int i, j, cod;
    distribuire (nrC, nrP, cartiere, pachete, postasi);
    sortare (nrC, nrP, cartiere, pachete, postasi);
    afla_strada (nrP, pachete);
    codifica_mesaj (nrP, pachete);
    for (i = 0; i < nrP; i++){
        calculeaza_cod (i, pachete);
    }
    //pentru fiecare postas, verificam pachetele
    for (i = 0; i < nrC; i++){
        float pachete_corecte = 0;
        for (j = 0; j < postasi[i].nrPachete; j++){
            //salvam codul nemodificat
            cod = pachete[postasi[i].pos_pac[j]].codificare_mesaj;
            if(verif_alterare(postasi[i].id,
            pachete[postasi[i].pos_pac[j]].codificare_mesaj)){
                //daca idul si codul au cifre in comun alteram
                pachete[postasi[i].pos_pac[j]].codificare_mesaj =
                alterare(i, pachete[postasi[i].pos_pac[j]].codificare_mesaj);
            }
            /*verificam ce coduri nu au fost alterate, 
            adica cele care sunt identice cu
            codurile inainte de if-ul precedent*/
            if (cod == pachete[postasi[i].pos_pac[j]].codificare_mesaj) {
                pachete_corecte++;
            }
        }
        printf("%d ", postasi[i].id);
        //calculam procentual succesul postasilor
        float rata_succes = pachete_corecte / (float) postasi[i].nrPachete;
        if (postasi[i].nrPachete == 0) rata_succes = 0;
        //afisez cu 3 zecimale
        printf("%.3lf\n", rata_succes);
    }
}
int main() {
    int nrC, nrP, cerinta;
    cartier cartiere[max_c];
    pachet pachete[max_p];
    postas postasi[max_c];
    scanf("%d", &cerinta);
    citire (&nrC, &nrP, cartiere, pachete);
    switch (cerinta) {
        case 1: 
            cerinta_1(&nrC, &nrP, cartiere, pachete);
            break;
        case 2:
            cerinta_2(nrP, pachete);
            break;
        case 3:
            cerinta_3(nrC, nrP, cartiere, pachete, postasi);
            break;
        case 4:
            cerinta_4(nrC, nrP, cartiere, pachete, postasi);
            break;
        case 5:
            cerinta_5(nrC, nrP, cartiere, pachete, postasi);
            break;
        case 6:
            cerinta_6(nrC, nrP, cartiere, pachete, postasi);
            break;
        case 7:
            cerinta_7(nrC, nrP, cartiere, pachete, postasi);
            break;
        default:
            break;
    }
    return 0;
}