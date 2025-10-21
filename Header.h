
#define _CRT_SECURE_NO_WARNINGS

#ifndef FUNC_H
#define FUNC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <errno.h>
#include <io.h>
#include <windows.h>
#include <conio.h>

#define TAILLE_DE_BLOC 1000
#define Speed 20
#define DEFAULT_FILE "Default_File"
#define FAQ_FILE "FAQ"


#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"


#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define PURPLE "\033[35;1m"
#define PINK "\033[38;5;206m"
#define ORANGE "\033[38;5;208m"
#define GRAY "\033[90m"
#define RESET "\033[0m"
#define BLACK "\033[30m"

//  declaration de type bloc
typedef struct {

    char bloc[TAILLE_DE_BLOC];

}TBloc;

// declaration de type Etudiant , la structure de notre etudiinat
typedef struct {
    bool efface;                            // bit deface
    int taille;             // la taille
    int matricule;                          // la matricule
    char etudiantData[990];

}Etudiant;


typedef struct Container
{
    char matricule[6];             // 6 bit de mattriule
    char efface;             // bit defface logique
    char taille[3];           // 3 bit de taille
    char info[990];            // le rest , les information

} Container;

typedef struct Header
{
    int adrLastBloc;  //nombre de blocs utilises
    int nbrEnreg;        //nombre d'enregistrement dans le fichiers (qui ne sont pas supprimes)
    int nbrSuprLogiq;          //nombre d'elements supprimes logiquement
} Header;


typedef struct TnOVnC {

    FILE* mainFile;                             // le fichier ou on va ecrire
    Header header;                              // la tete de fichier qui contien  les information sure le fichier

}TnOVnC;

typedef struct Tmatricule {
    int Tmatricule;          // Represente un element dans le tableau de matricule qu'on va utiliser pour ordonner le fichier
}Tmatricule;




// ouvrire le fichier
TnOVnC* openMainFile(char* fileName, char mode);

// ferme est enregistre le header
int closeMainFile(TnOVnC* tnOVnC);

// change la tete selen valeur de "val" , et i pour choisire quoi change
void SetHeader(TnOVnC* tnOVnC, int i, int val);

// lire l'entete dans la as numBloc
int GetHeader(TnOVnC* tnOVnC, int i);

int liredir(TnOVnC* tnOVnC, int i, TBloc* buf);  // lire un bloc

// ecrire un bloc return -1 si lindex est depasse
int ecriredir(TnOVnC* tnOVnC, int i, TBloc buf);

//  sauvgarde les donne de fichier dans le disque
int sauvgardeFichier(TnOVnC* tnOVnC);

// lire un etudint a partir d'un bloc
int lireEtudiant(TBloc tBloc, int debutENregDansLeBloc, Etudiant* etudiantACharge);

// lire un etudint a partir d'un bloc
int ecrireEtudiant(TBloc* buf, Etudiant etudiant);

void creerBloc(TnOVnC* tnOVnC);    // crier un bloc

// remplire les autre information de l'etudiant (les 3 bit de taille) a partire de la taille des donne insere dans l'etudiant
int remplireRestEtudiantDefault(Etudiant* etudiant);

// rechereche un etudiant et renvoi quelque informatios comme les donne de l'etudiant ,l,adress, trouve ou pas, supprime logiquement ou pas (resp dans la corbeille ou pas)
int rechercheEtudiant(TnOVnC* tnOVnC, int matricule, bool* trouv, Etudiant* etudiant, int* numBloc, int* debutEnregEtudt, bool* corbeille);

// insertion d'un dans un bloc
int insertionEtudiant(TnOVnC* tnOVnC, Etudiant etudiant, bool* testInsere);

// supprime un etudiant logiquement (resp envoi le dans la corbeille)
int supprimeLogique(TnOVnC* tnOVnC, int matriculle, bool* trouv, bool* corbeille);

// supprime un etudiant physiquement
int supprimePhysique(TnOVnC* tnOVnC, int matricule);

// supprime tout les etudiant qui sont deja supprimer logiquement (resp vider la corbeille)
int videLaCorbeille(TnOVnC* tnOVnC);

// restore un etudiant supprime deja logiquement
int restoreUnEtudiant(TnOVnC* tnOVnC, int matriculle);

// restore tout les etudiants supprime deja logiquement
int restoreToutLesEtudiantDansLaCorbeille(TnOVnC* tnOVnC);

// chargement initial pour le fichier pas defaut
void chargementInitiale(TnOVnC* tnOVnc);

// crier un fichier par defaut
void crierFichierParDefaut();

// envoi le rest d'un bloc
int RestDeBloc(TnOVnC* tnOVnC, int numBloc);

// reorganisation de fichier apers suppression physique / insertion pour gaggne de l'espace
int reorganisation(TnOVnC* tnOVnC);

// creer un fichier ordonne a partir de fichier selectionne
int ordonner(TnOVnC* tnOVnC, char nomFichier[], bool defaultName);

// test si l'utilisateur shouhitez quitte ou pas
int testRevenireMenu(bool* contin);

// pour affichage
void sFSD_ProjectAffichige();
void affichageDebut(int optionSelectionne, bool selection, char* nomFichierSelectionne);
void asciiArtTextLine(const char* text, int animspeed);
void affichageFin();

// pour le son
void enterSound();
void successSound();
void failSound();


void fAQ();  // pour ameliorer notre tool (app ou projet)







TnOVnC* openMainFile(char* fileName, char mode) { // open , creat entet !


    TnOVnC* tnOVnC = (TnOVnC*)malloc(sizeof(TnOVnC));
    if (tnOVnC == NULL) {
        perror("\nERROR,   ouverture "); return NULL;
    }

    if ((mode == 'A') || (mode == 'a'))  (tnOVnC->mainFile) = fopen(fileName, "rb+");     //ouverture d'un nouveau fichier
    else (tnOVnC->mainFile) = fopen(fileName, "wb+");        // creation de fichier

    if ((mode == 'A') || (mode == 'a'))                   //ouverture d'un ancien fichier
    {

        rewind(tnOVnC->mainFile);
        fread(&(tnOVnC->header), sizeof(Header), 1, tnOVnC->mainFile);

    }
    else
    {
        rewind(tnOVnC->mainFile);
        // Initialisation de l'entete
        tnOVnC->header.adrLastBloc = 0;      //d'adresse de dernier bloc=0
        tnOVnC->header.nbrEnreg = 0;            //le nombre des enregestrements=0
        tnOVnC->header.nbrSuprLogiq = 0;              //le nombre des enregestrements supprim�s =0
        fwrite(&(tnOVnC->header), sizeof(Header), 1, tnOVnC->mainFile);
    }
    return tnOVnC;
}



//pour la fermeture de fichier  , libre lespace de pointer est ecrire la donne de la tete , est ferme le fichier
int closeMainFile(TnOVnC* tnOVnC) {

    rewind(tnOVnC->mainFile);               // mettre le curseur au debut

    fwrite(&(tnOVnC->header), sizeof(Header), 1, tnOVnC->mainFile);  // Mise a jour de l'ent�te dans le fichier !
    fclose(tnOVnC->mainFile);

    free(tnOVnC);   // libre la memoire
    tnOVnC = NULL;      // juste pour assure

    return 0;
}



int sauvgardeFichier(TnOVnC* tnOVnC) {

    rewind(tnOVnC->mainFile);               // mettre le curseur au debut
    fwrite(&(tnOVnC->header), sizeof(Header), 1, tnOVnC->mainFile);  // Mise a jour de l'ent�te dans le fichier !
    fflush(tnOVnC->mainFile);               // envoi les donne dans le buffer (le buffer dans MC)
    _commit(_fileno(tnOVnC->mainFile));     // fonction pour envoi les donne de buffer au disque sure dans windows , et fileno envoi des information de bas niveau de ce fichier
    return 0;
}

int GetHeader(TnOVnC* tnOVnC, int i)   //retourne les param�tres de l'entete
{
    if (i == 1) return ((tnOVnC->header).adrLastBloc); //d'adresse de dernier bloc
    else if (i == 2) return ((tnOVnC->header).nbrEnreg);       //nombre des enregestrements
    else return ((tnOVnC->header).nbrSuprLogiq);                   //nombre des enregestrements logiq supprim�s
}

// modifier lentet
void SetHeader(TnOVnC* tnOVnC, int i, int val)

{
    if (i == 1) (tnOVnC->header).adrLastBloc = val;  //modifier  d'adresse de dernier bloc
    else if (i == 2) (tnOVnC->header).nbrEnreg = val;   //modifier nombre des enregestrements
    else (tnOVnC->header).nbrSuprLogiq = val;               //modifier nombre des enregestrements supprimes
}


int liredir(TnOVnC* tnOVnC, int numBloc, TBloc* buf)       //fonction  lecture d'un bloc
{

    if (numBloc <= GetHeader(tnOVnC, 1))                        //si le numero de bloc < nbr de bloc totale
    {
        fseek(tnOVnC->mainFile, sizeof(Header) + (numBloc - 1) * sizeof(TBloc), SEEK_SET);      // mettre le cursure a la position pour lire le bloc

        fread(buf, sizeof(TBloc), 1, tnOVnC->mainFile);         // lire le bloc
        return 0;
    }
    else
    {
        printf("\nERROR, liredir() le bloc nexiste pas !"); return -1;
    }
}

int ecriredir(TnOVnC* tnOVnC, int numBloc, TBloc buf)     //fonction l'�criture d'un bloc
{

    if (numBloc <= GetHeader(tnOVnC, 1))                       //si le num de bloc < nbr de bloc totale
    {
        fseek(tnOVnC->mainFile, sizeof(Header) + (numBloc - 1) * sizeof(TBloc), SEEK_SET);   // mettre le cursure a la position pour ecrire le bloc
        fwrite(&buf, sizeof(TBloc), 1, tnOVnC->mainFile);           // ecrire le bloc
        return 0;
    }
    else
    {
        printf("\nERROR, ecriredir() le bloc n'existe pas !"); return -1;
    }
}


// fonction pour lire un etudiant
int lireEtudiant(TBloc tBloc, int debutENregDansLeBloc, Etudiant* etudiantACharge) {

    Container enreg;        // joue le role d'un moule ou buffer ,il est le passage decriteur ou leture dans le fichier


    for (int i = 0; i < 3; i++) {

        enreg.taille[i] = tBloc.bloc[debutENregDansLeBloc + i];           // lire la taille
    }
    enreg.taille[3] = '\0';                                               // mettre la fin de chaine de charachtaire ou string
    etudiantACharge->taille = atoi(enreg.taille);                         // convert la taille de type chaine de caractere a type entier
    ////////////////////////////////////////////////////////////////

    for (int i = 0; i < 6; i++) {

        enreg.matricule[i] = tBloc.bloc[debutENregDansLeBloc + i + 3];   // lire la matricule
    }
    enreg.matricule[6] = '\0';
    etudiantACharge->matricule = atoi(enreg.matricule);                // convert la taille de type chaine de caractere a type entier

    ///////////////////////////////////////////////////////////////

    etudiantACharge->efface = (tBloc.bloc[9 + debutENregDansLeBloc] == '1') ? true : false;      // on remplace par true si on lit '1' sinon false
    //////////////////////////////////////////////////////////////

    for (int i = 0; i < (etudiantACharge->taille - 10); i++)  // - 10 car on doit lire just la chaine , ou 10 represent la taille de donne de lenreg externe (matricule ...)
    {
        etudiantACharge->etudiantData[i] = tBloc.bloc[debutENregDansLeBloc + i + 10];              // recevoi le rest de lenrege ,+10 car linfo sont ecrite apartire to 10
    }
    etudiantACharge->etudiantData[etudiantACharge->taille] = '\0';                            // assure la fin de chaine de caractere

    return 0;
}



int ecrireEtudiant(TBloc* buf, Etudiant etudiant) { //ecrit letudiant a la fin

    sprintf(buf->bloc, "%s%03d", buf->bloc, etudiant.taille);  // ecrire la taille a la fin de bloc
    sprintf(buf->bloc, "%s%06d", buf->bloc, etudiant.matricule);            // ecrire la matricule a la fin de bloc
    (etudiant.efface == true) ? sprintf(buf->bloc, "%s%d", buf->bloc, 1) : sprintf(buf->bloc, "%s%d", buf->bloc, 0);        // ecrire le bit d'effacement a la fin de bloc
    sprintf(buf->bloc, "%s%s", buf->bloc, etudiant.etudiantData);           // ecrire les information de l'etudiant selon la taille de l'etudiant

    return 0;
}

void creerBloc(TnOVnC* tnOVnC) {

    int nbrBlocAvant = GetHeader(tnOVnC, 1);
    SetHeader(tnOVnC, 1, nbrBlocAvant + 1);   // ajout 1 au nombre de bloc

}


// rechereche un etudiant et renvoi quelque informatios comme les donne de l'etudiant ,l,adress, trouve ou pas, supprime logiquement ou pas (resp dans la corbeille ou pas)
int rechercheEtudiant(TnOVnC* tnOVnC, int matricule, bool* trouv, Etudiant* etudiant, int* numBloc, int* debutEnregEtudt, bool* corbeille) {

    int debutEnregEtudiant;                                           // la position dans le bloc pour qu'il nous aide a determine la postion de etudinat dans le bloc
    *trouv = false;
    TBloc* bufBloc = (TBloc*)malloc(sizeof(TBloc));                  // reserve espace memoire au pointer
    memset(bufBloc->bloc, '\0', sizeof(TBloc));                      // vider le buf avant l'utilise

    if (GetHeader(tnOVnC, 1) > 0) {             // test si nombre de bloc > a zero

        for (int i = 1; i <= tnOVnC->header.adrLastBloc; i++) {
            debutEnregEtudiant = 0;                                   // initialse a chaque fois il sorte dans un bloc a 0
            liredir(tnOVnC, i, bufBloc);                              // lire un bloc dans ce cas on peut dire que elle parcoure le fichier

            while (debutEnregEtudiant < TAILLE_DE_BLOC - 10) {

                lireEtudiant(*bufBloc, debutEnregEtudiant, etudiant); // lire letudiant dans l'adr debutEnregEtudiant dans bufBloc
                if ((etudiant->taille == 0)) { debutEnregEtudiant = 10000; } // pour sortir de la boucle while

                if ((etudiant->matricule == matricule)) {            // si on a trouve la matricule

                    if (!(etudiant->efface)) {                       // cas ou bite deffacement = 0
                        *debutEnregEtudt = debutEnregEtudiant;
                        *trouv = true;
                        *numBloc = i;
                        *corbeille = false;
                        return 0;
                    }
                    else {                                           // cas ou bite deffacement = 1
                        *debutEnregEtudt = debutEnregEtudiant;
                        *trouv = true;
                        *numBloc = i;
                        *corbeille = true;                           // on remarque que le bit de corbeille est vrai dans ce cas
                        return 0;
                    }
                }
                else {
                    debutEnregEtudiant = debutEnregEtudiant + etudiant->taille;                         //  debut de prochain enregistrement
                    memset(etudiant->etudiantData, '\0', sizeof(etudiant->etudiantData));               // initiaise les donnes de l'etudiant
                }
            }
            memset(bufBloc->bloc, '\0', sizeof(TBloc)); // initialise le bloc pour prochain l'ecture
        }
    }

    *trouv = false;                 // dans ce cas on a parcouru tout le fichier est on a pas trouve l'etudiant
    return -1;
}


int remplireRestEtudiantDefault(Etudiant* etudiant) {

    etudiant->etudiantData[strlen(etudiant->etudiantData) -1] = '\0'; // assure que la chaine de charachtere termine par un \0 est ecrase le \n que la fonction fgets a envoye
    etudiant->efface = 0;
    etudiant->taille = 10 + strlen(etudiant->etudiantData);

    return 0;
}


int insertionEtudiant(TnOVnC* tnOVnC, Etudiant etudiant, bool* testInsere) {

    int numBloc;
    int debutEnregDansBloc;                              // retourne les information c est la recherche bien effectue
    Etudiant et = etudiant;
    bool corbeille;
    bool trouv;
    TBloc buf;
    memset(buf.bloc, '\0', sizeof(TBloc));

    rechercheEtudiant(tnOVnC, etudiant.matricule, &trouv, &et, &numBloc, &debutEnregDansBloc, &corbeille);          // recherche
    *testInsere = !trouv;


    if (*testInsere) {

        if (GetHeader(tnOVnC, 1) > 0) {

            liredir(tnOVnC, GetHeader(tnOVnC, 1), &buf);  //lecture de dernier  bloc
            if (TAILLE_DE_BLOC - strlen(buf.bloc) >= etudiant.taille)               // test si il y a de l'espace
            {
                ecrireEtudiant(&buf, etudiant);
                ecriredir(tnOVnC, GetHeader(tnOVnC, 1), buf);
            }
            else                // sinon on crier un bloc et on ecrit l'etudiant
            {
                creerBloc(tnOVnC);
                memset(buf.bloc, '\0', sizeof(TBloc)); // initialise le buffer
                ecrireEtudiant(&buf, etudiant);
                ecriredir(tnOVnC, GetHeader(tnOVnC, 1), buf);
            }
        }
        else          // crier un nouveau bloc
        {
            creerBloc(tnOVnC);
            ecrireEtudiant(&buf, etudiant);
            ecriredir(tnOVnC, GetHeader(tnOVnC, 1), buf);
        }
        SetHeader(tnOVnC, 2, GetHeader(tnOVnC, 2) + 1);       // incremant le nbr detudiant avec 1
        return  0;

    }

    return -1;

}


int supprimeLogique(TnOVnC* tnOVnC, int matriculle, bool* trouv, bool* corbeille) {

    int numBloc;
    int debutEnregEtudt;                              //  retourn
    Etudiant etudiant;                                //       les information
    //             que on doit  savoire

    TBloc buf;  memset(buf.bloc, '\0', sizeof(TBloc));

    rechercheEtudiant(tnOVnC, matriculle, trouv, &etudiant, &numBloc, &debutEnregEtudt, corbeille);

    if (*trouv && !*corbeille) {        // si on a touve l'etudiant est il est pas deja supprime logiquement
        liredir(tnOVnC, numBloc, &buf);
        buf.bloc[debutEnregEtudt + 9] = '1';                                        // ecrire le bit d'effacement a 1
        ecriredir(tnOVnC, numBloc, buf);
        SetHeader(tnOVnC, 3, (GetHeader(tnOVnC, 3) + 1));                           // ajout 1 nbr dedutiant efface logiqument (dans la corbeille )
        SetHeader(tnOVnC, 2, (GetHeader(tnOVnC, 2) - 1));                           // soustraire 1 nbr detudiant
        return 0;
    }

    return -1;
}



int supprimePhysique(TnOVnC* tnOVnC, int matricule) {


    int numBloc;
    int debutEnregEtudt;                              //  retourn
    Etudiant etudiant;                                //         les information
    bool trouv;                                       //                          que on doit
    bool corbeille;                                   //                                        connaitre dnas la recherche
    TBloc buf;
    int tailleBuf = 0;
    memset(buf.bloc, '\0', sizeof(TBloc));                              // initialise le buf

    char tabAffichage[sizeof(TBloc)] = { 0 };
    char tabAffichage2[sizeof(TBloc)] = { 0 };

    rechercheEtudiant(tnOVnC, matricule, &trouv, &etudiant, &numBloc, &debutEnregEtudt, &corbeille);
    if (trouv) {            // si il existe soit supprime logiquemnt ou pas

        liredir(tnOVnC, numBloc, &buf);
        tailleBuf = strlen(buf.bloc);               // renvoi la taille de buffer

        memmove(tabAffichage, buf.bloc, debutEnregEtudt);       // la chaine de caractaire de bloc avant l'etudiant a efface
        memmove(tabAffichage2, &buf.bloc[debutEnregEtudt + etudiant.taille], tailleBuf - (debutEnregEtudt + etudiant.taille)); // copie le rest de bloc sauf les information de ce etudiant

        printf("\nle bloc avant : \n" GRAY"%s" RED"%03d%06d%d%s" GRAY"%s" WHITE, tabAffichage, etudiant.taille, etudiant.matricule, etudiant.efface, etudiant.etudiantData, tabAffichage2);                // affiche le bloc avant avec les information de letudiant on rouge



        //remplace le bloc de debut enreg que on va supp par le rest de bloc apres le enreg de debutEnregEtudt + etudiant.taille jusqua la fin )
        memmove(&buf.bloc[debutEnregEtudt], &buf.bloc[debutEnregEtudt + etudiant.taille], tailleBuf - (debutEnregEtudt + etudiant.taille));

        // mettre le rest a \0
        memset(&buf.bloc[tailleBuf - etudiant.taille], '\0', etudiant.taille);

        printf("\nLe bloc apres : \n" GRAY"%s" WHITE, buf.bloc);
        (corbeille) ? SetHeader(tnOVnC, 3, (GetHeader(tnOVnC, 3) - 1)) : SetHeader(tnOVnC, 2, (GetHeader(tnOVnC, 2) - 1));

        ecriredir(tnOVnC, numBloc, buf);

        return 0;
    }

    return -1;
}


int RestDeBloc(TnOVnC* tnOVnC, int numBloc) {

    TBloc buf;
    memset(buf.bloc, '\0', sizeof(TBloc)); // initialisation

    liredir(tnOVnC, numBloc, &buf);  //lecture de dernier  bloc
    return (TAILLE_DE_BLOC - strlen(buf.bloc));

}



int videLaCorbeille(TnOVnC* tnOVnC) {

    int numBloc = 1;
    TBloc buf;
    int debutEnregEtudiant = 0;
    Etudiant etudiant1;
    int tailleBuf = 0;
    for (numBloc; numBloc <= tnOVnC->header.adrLastBloc; numBloc++) {               // prcoure le bloc
        debutEnregEtudiant = 0;
        liredir(tnOVnC, numBloc, &buf);
        tailleBuf = strlen(buf.bloc);
        while (debutEnregEtudiant < TAILLE_DE_BLOC - 10) {


            lireEtudiant(buf, debutEnregEtudiant, &etudiant1);

            if ((etudiant1.taille == 0)) { break; }                         // car on a initialise le bloc a \0 alors si ila lue 0 donc ila lu \0\0\0
            //qui indique la fin ou on a atient la fin des etudiant ecrit
//si le bit efface vrai on supprime lenregestrement
            if (etudiant1.efface) {

                memmove(&buf.bloc[debutEnregEtudiant], &buf.bloc[debutEnregEtudiant + etudiant1.taille], tailleBuf - (debutEnregEtudiant + etudiant1.taille));
                // remplace le bloc de debut enreg que on va supp par le rest de bloc apres le enreg de debutEnregEtudt + etudiant.taille jusqua la fin )
                memset(&buf.bloc[tailleBuf - etudiant1.taille], '\0', etudiant1.taille);

            }
            else {
                debutEnregEtudiant = debutEnregEtudiant + etudiant1.taille;

            }
            memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
            // vide le tableau
        }

        ecriredir(tnOVnC, numBloc, buf);
    }

    SetHeader(tnOVnC, 3, 0);
    // printf("\n La corbeille est vide  ");
    return 0;
}

int restoreUnEtudiant(TnOVnC* tnOVnC, int matriculle) {

    int numBloc;
    int debutEnregEtudt;                              //  retourn
    Etudiant etudiant;                                //         les information
    bool trouv;                                       //                          que on doit
    bool corbeille;                                   //                                        connaitre dans la recherche
    TBloc buf;

    rechercheEtudiant(tnOVnC, matriculle, &trouv, &etudiant, &numBloc, &debutEnregEtudt, &corbeille);
    memset(buf.bloc, '\0', sizeof(TBloc));

    if (trouv && corbeille) {                       // && corbeille indique que cette enreg est efface logiquement
        liredir(tnOVnC, numBloc, &buf);
        buf.bloc[debutEnregEtudt + 9] = '0';   // +9 car c'est la ou on trouve le bit deffacment de letudiant
        ecriredir(tnOVnC, numBloc, buf);
        SetHeader(tnOVnC, 3, (GetHeader(tnOVnC, 3) - 1));                           // soustraire 1 nbr dedutiant efface logiqument (dans la corbeille )
        SetHeader(tnOVnC, 2, (GetHeader(tnOVnC, 2) + 1));                           // ajout 1 nbr detudiant

        return 0;
    }
    else
    {
        return -1;
    }

}


int restoreToutLesEtudiantDansLaCorbeille(TnOVnC* tnOVnC) {


    int numBloc = 0;
    TBloc buf;
    int debutEnregEtudiant = 0;
    Etudiant etudiant1;
    int tailleBuf = 0;
    for (numBloc; numBloc <= tnOVnC->header.adrLastBloc; numBloc++) {               // prcoure le bloc

        liredir(tnOVnC, numBloc, &buf);
        //   tailleBuf = strlen(buf.bloc);
        while (debutEnregEtudiant < TAILLE_DE_BLOC - 10) {                              // -10 car si la taille de donne est 1 on va avoir une taille 11 pour tout lenregesrement

            lireEtudiant(buf, debutEnregEtudiant, &etudiant1);

            if ((etudiant1.taille == 0)) { break; }                         // car on a initialise le bloc a \0 alors si ila lue 0 donc ila lu \0\0\0
            //qui indique la fin ou on a atient la fin des etudiant ecrit
           //si le bit efface vrai on supprime lenregestrement

            if (etudiant1.efface) { buf.bloc[debutEnregEtudiant + 9] = '0'; }
            // +9 car c'est la ou on trouve le bit deffacment de letudiant

            debutEnregEtudiant = debutEnregEtudiant + etudiant1.taille;
            memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));                               // vide le tableau
        }

        ecriredir(tnOVnC, numBloc, buf);
    }

    SetHeader(tnOVnC, 2, (GetHeader(tnOVnC, 2) + GetHeader(tnOVnC, 3)));  // le nbr detudint + le nombre detudiant dans la corbeille
    SetHeader(tnOVnC, 3, 0);     // la corbeille est a 0

    return 0;
}





void chargementInitiale(TnOVnC* tnOVnc) {

    int numBloc = 1;
    TBloc buf; memset(buf.bloc, '\0', sizeof(TBloc));
    TBloc buf2;  memset(buf2.bloc, '\0', sizeof(TBloc));
    bool test;

    int debutEnregEtudiant = 0;
    Etudiant etudiant1 = { 0 };
    int tailleBuf = 0;

    int tailleBufavant = 0;

    // dans ces informations j'ai ajout ' ' (espace) car la fontion remplireRestEtudiantDefault() ecrase le dernier caractere ! (j'ai fais ca car fgets envoye un \n a la fin de chaque insertion et je veux l'ecrase) 
    etudiant1.matricule = 000111;
    strcpy(etudiant1.etudiantData, "aghiles fellag est un etudiant ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 000222;
    strcpy(etudiant1.etudiantData, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);


    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 000333;
    strcpy(etudiant1.etudiantData, "Projet de SFSD 2023");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 000444;
    strcpy(etudiant1.etudiantData, "Les EMD sont proche !! ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 111000;
    strcpy(etudiant1.etudiantData, "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 111222;
    strcpy(etudiant1.etudiantData, " 2 Aghiles fellag est un etudiant a l'universite UMMTO ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 111333;
    strcpy(etudiant1.etudiantData, "Hamrani Mouhand Idir aussi un etudiant a l'universite de UMMTO ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 111444;
    strcpy(etudiant1.etudiantData, "i think that the best thing to do in life and the reasen why we are here is to improve and do our best, with remembering that nothing really matter ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 111555;
    strcpy(etudiant1.etudiantData, "but the reality i guess we willl never knoww , we will never know what is realy the right thing, so be flexible ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 222000;
    strcpy(etudiant1.etudiantData, "cccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccccc ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 222111;
    strcpy(etudiant1.etudiantData, " What about you ? share us your thought ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 222333;
    strcpy(etudiant1.etudiantData, "aghiles fellag est un etudiant dans le departement informatique a UMMTO !! ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);

    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 222444;
    strcpy(etudiant1.etudiantData, "Mouhand OUidir aussi est un etudiant dans le departemtn informatique UMMTO est + dans la meme section et meme group !! ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);


    memset(etudiant1.etudiantData, '\0', sizeof(etudiant1.etudiantData));
    etudiant1.matricule = 000222555;
    strcpy(etudiant1.etudiantData, "Aurevoir ");
    remplireRestEtudiantDefault(&etudiant1);
    insertionEtudiant(tnOVnc, etudiant1, &test);



}

void crierFichierParDefaut() {

    TnOVnC* tnOVnC = (TnOVnC*)malloc(sizeof(TnOVnC));
    char filename[30] = DEFAULT_FILE;
    if (_access(filename, 0) != 0) {
    tnOVnC = openMainFile(filename, 'w');
    chargementInitiale(tnOVnC);
    closeMainFile(tnOVnC);
    }


}

 //pas fini
     /*
int reorganisation(TnOVnC* tnOVnC) {

    int numBloc = 1;
    TBloc buf; memset(buf.bloc, '\0', sizeof(TBloc));
    TBloc buf2;  memset(buf2.bloc, '\0', sizeof(TBloc));


    int debutEnregEtudiant = 0;
    Etudiant etudiant = { 0 };
    Etudiant etudiant1 = { 0 };
    int tailleBuf = 0;
    int tailleBuf2 = 0;
    int tailleBufavant = 0;
    int debutEnregEtudiant2 = 0;

    char tabEnreg[sizeof(TBloc)] = { 0 };
    char tabApresEnreg[sizeof(TBloc)] = { 0 };

    for (int i = 1; i < tnOVnC->header.adrLastBloc; i++) {

        liredir(tnOVnC, i, &buf);
        tailleBufavant = strlen(buf.bloc);              // on va teste la taille de bloc avant est apres pour savoir si on doit mettre a jour le bloc au pas
        if (tailleBuf == 0) goto NextBloc;  // si il est plein on passe au prochain bloc
 
        for (numBloc = i + 1; numBloc <= tnOVnC->header.adrLastBloc; numBloc++) {               // prcoure le bl  oc

            debutEnregEtudiant = 0;
            liredir(tnOVnC, numBloc, &buf2);

            while (debutEnregEtudiant < TAILLE_DE_BLOC - 10) {                              // -10 car si la taille de donne est 1 on va avoir une taille 11 pour tout lenregesrement

                tailleBuf = strlen(buf.bloc);
                if (tailleBuf == 0) goto NextBloc;                              // donc il est plein ,on test le prochain bloc

                tailleBuf2 = strlen(buf2.bloc);
                lireEtudiant(buf2, debutEnregEtudiant, &etudiant);

                if ((etudiant.taille == 0)) { break; }                         // car on a initialise le bloc a \0 alors si ila lue 0 donc ila lu \0\0\0

                if (etudiant.taille <= (TAILLE_DE_BLOC - tailleBuf))
                {
                    ecrireEtudiant(&buf, etudiant);

                    //remplace le bloc de debut enreg que on va supp par le rest de bloc apres le enreg de debutEnregEtudt + etudiant.taille jusqua la fin )
                    memmove(&buf2.bloc[debutEnregEtudiant], &buf2.bloc[debutEnregEtudiant + etudiant.taille], tailleBuf2 - (debutEnregEtudiant + etudiant.taille));

                    // mettre le rest a \0
                    memset(&buf2.bloc[tailleBuf2 - etudiant.taille], '\0', etudiant.taille);

                    tailleBuf = strlen(buf.bloc);               // renvoi la taille de buffer

                }
                else // on va saute ou bien dire on va met le curseur au prochain enregistrement
                {
                    debutEnregEtudiant = debutEnregEtudiant + etudiant.taille;
                }

                memset(etudiant.etudiantData, '\0', sizeof(etudiant.etudiantData));                               // vide le tableau
            }
            ecriredir(tnOVnC, numBloc, buf2);

            sauvgardeFichier(tnOVnC);
            memset(buf2.bloc, '\0', sizeof(TBloc));
        }
 NextBloc:

        if (tailleBufavant < tailleBuf)             // si le cas donc le buf est modifier sinon il est pas necessaire de l'ecrire dans le disque pas de changement
            ecriredir(tnOVnC, i, buf);

        memset(buf.bloc, '\0', sizeof(TBloc));

    }
    int nbrBloc = GetHeader(tnOVnC, 1);
    for (int j = nbrBloc; j > 0; j--) {

        TBloc buf; memset(buf.bloc, '\0', sizeof(TBloc));
        liredir(tnOVnC, j, &buf);

        if (strlen(buf.bloc) == 0) SetHeader(tnOVnC, 1, (GetHeader(tnOVnC, 1) - 1));
    }
    return 0;

}*/
int reorganisation(TnOVnC* tnOVnC) {

    int numBloc = 1;
    TBloc buf; memset(buf.bloc, '\0', sizeof(TBloc));
    TBloc buf2;  memset(buf2.bloc, '\0', sizeof(TBloc));


    int debutEnregEtudiant = 0;
    Etudiant etudiant = { 0 };
    Etudiant etudiant1 = { 0 };
    int tailleBuf = 0;
    int tailleBuf2 = 0;
    int tailleBufavant = 0;
    int debutEnregEtudiant2 = 0;

    char tabEnreg[sizeof(TBloc)] = { 0 };
    char tabApresEnreg[sizeof(TBloc)] = { 0 };

    for (int i = 1; i < tnOVnC->header.adrLastBloc; i++) {

        liredir(tnOVnC, i, &buf);
        tailleBufavant = strlen(buf.bloc);              // on va teste la taille de bloc avant est apres pour savoir si on doit mettre a jour le bloc au pas

        for (numBloc = i + 1; numBloc <= tnOVnC->header.adrLastBloc; numBloc++) {               // prcoure le bl  oc

            debutEnregEtudiant = 0;
            liredir(tnOVnC, numBloc, &buf2);

            while (debutEnregEtudiant < TAILLE_DE_BLOC - 10) {                              // -10 car si la taille de donne est 1 on va avoir une taille 11 pour tout lenregesrement

                tailleBuf = strlen(buf.bloc);

                tailleBuf2 = strlen(buf2.bloc);
                lireEtudiant(buf2, debutEnregEtudiant, &etudiant);

                if ((etudiant.taille == 0)) { break; }                         // car on a initialise le bloc a \0 alors si ila lue 0 donc ila lu \0\0\0

                if (etudiant.taille <= (TAILLE_DE_BLOC - tailleBuf))
                {
                    ecrireEtudiant(&buf, etudiant);

                    //remplace le bloc de debut enreg que on va supp par le rest de bloc apres le enreg de debutEnregEtudt + etudiant.taille jusqua la fin )
                    memmove(&buf2.bloc[debutEnregEtudiant], &buf2.bloc[debutEnregEtudiant + etudiant.taille], tailleBuf2 - (debutEnregEtudiant + etudiant.taille));

                    // mettre le rest a \0
                    memset(&buf2.bloc[tailleBuf2 - etudiant.taille], '\0', etudiant.taille);

                    tailleBuf = strlen(buf.bloc);               // renvoi la taille de buffer

                }
                else // on va saute ou bien dire on va met le curseur au prochain enregistrement
                {
                    debutEnregEtudiant = debutEnregEtudiant + etudiant.taille;
                }

                memset(etudiant.etudiantData, '\0', sizeof(etudiant.etudiantData));                               // vide le tableau
            }
            ecriredir(tnOVnC, numBloc, buf2);

            sauvgardeFichier(tnOVnC);
            memset(buf2.bloc, '\0', sizeof(TBloc));
        }


        if (tailleBufavant < tailleBuf)             // si le cas donc le buf est modifier sinon il est pas necessaire de l'ecrire dans le disque pas de changement
            ecriredir(tnOVnC, i, buf);

        memset(buf.bloc, '\0', sizeof(TBloc));

    }
    int nbrBloc = GetHeader(tnOVnC, 1);
    for (int j = nbrBloc; j > 0; j--) {

        TBloc buf; memset(buf.bloc, '\0', sizeof(TBloc));
        liredir(tnOVnC, j, &buf);

        if (strlen(buf.bloc) == 0) SetHeader(tnOVnC, 1, (GetHeader(tnOVnC, 1) - 1));
    }
    return 0;

}


int ordonner(TnOVnC* tnOVnC, char nomFichier[], bool defaultName)
{
    char nomFichierOrdonne[40];

    if (defaultName) {// le nom est de nomAvant_Ordonne
        strcpy(nomFichierOrdonne, nomFichier);
        strcat(nomFichierOrdonne, "_Ordonne");
    }
    else {
        strcpy(nomFichierOrdonne, nomFichier);
    }

    // creer le nouveau fichier
    TnOVnC* tOVnC = (TnOVnC*)malloc(sizeof(TnOVnC));

    tOVnC = openMainFile(nomFichierOrdonne, 'w');

    Etudiant etudiant = { 0 };
    int TAILLE_TABLEAU = GetHeader(tnOVnC, 2) + GetHeader(tnOVnC, 3);  // envoye la taille de tableau
    int numBloc;
    TBloc buf;
    bool trouve, test, corb;
    int debutEnregEtudiant = 0;

    //variable - sized array(VLA) dans le C99 on peut creer un tableau de taille determine a l'execution
    Tmatricule tableau[14];
    int j = 0; // indice des elements du tableau "tableau[j]"

    // lire les matricules a un tableau de matricule
    for (numBloc = 1; numBloc <= GetHeader(tnOVnC, 1); numBloc++) {

        debutEnregEtudiant = 0;
        liredir(tnOVnC, numBloc, &buf);

        // lire les enreg d'bloc
        while (debutEnregEtudiant < TAILLE_DE_BLOC - 10) {

            lireEtudiant(buf, debutEnregEtudiant, &etudiant);

            if ((etudiant.taille == 0)) {
                debutEnregEtudiant = 10000;
            }
            else {
                // eriture de la matriulle au tableau
                tableau[j].Tmatricule = etudiant.matricule;
                debutEnregEtudiant = debutEnregEtudiant + etudiant.taille;
                j++;
            }

        }
    }
    int temp;

    // tri a bulle de tableau
    for (int i = 0; i < TAILLE_TABLEAU; i++) {
        for (int j = 0; j < TAILLE_TABLEAU - 1; j++) {
            if (tableau[j].Tmatricule > tableau[j + 1].Tmatricule) {
                temp = tableau[j].Tmatricule;
                tableau[j].Tmatricule = tableau[j + 1].Tmatricule;
                tableau[j + 1].Tmatricule = temp;
            }
        }
    }

    numBloc = 1;
    debutEnregEtudiant = 0;

    memset(etudiant.etudiantData, '\0', sizeof(etudiant.etudiantData));
    // l'ecriture au fichier selon les matricule ordonne
    for (j = 0; j < TAILLE_TABLEAU; j++)
    {
        // rechrhe
        rechercheEtudiant(tnOVnC, tableau[j].Tmatricule, &trouve, &etudiant, &numBloc, &debutEnregEtudiant, &corb);

        //ereture
        insertionEtudiant(tOVnC, etudiant, &test);
        //initialisation des donne de l'etudiant pour la prochain ecriture
        memset(etudiant.etudiantData, '\0', sizeof(etudiant.etudiantData));
        sauvgardeFichier(tOVnC);

    }

    // fermeture de fichier ordonne
    closeMainFile(tOVnC);
    return 0;
}


int modifierEtudiant(TnOVnC* tnOVnC, Etudiant etudiant,int numBloc,int debutEnregDansBloc,Etudiant etudiant2) {
      
    TBloc buf;
    memset(buf.bloc, '\0', sizeof(TBloc));
    
    liredir(tnOVnC, numBloc, &buf);
    int tailleBuf = strlen(buf.bloc);               // renvoi la taille de buffer

    //remplace le bloc de debut enreg que on va supp par le rest de bloc apres le enreg de debutEnregEtudt + etudiant.taille jusqua la fin )
    memmove(&buf.bloc[debutEnregDansBloc], &buf.bloc[debutEnregDansBloc + etudiant2.taille], tailleBuf - (debutEnregDansBloc + etudiant2.taille));

    // mettre le rest a \0
    memset(&buf.bloc[tailleBuf - etudiant2.taille], '\0', etudiant2.taille);

    ecriredir(tnOVnC, numBloc, buf);
    sauvgardeFichier(tnOVnC);

    liredir(tnOVnC, GetHeader(tnOVnC, 1), &buf);  //lecture de dernier  bloc
    if (TAILLE_DE_BLOC - strlen(buf.bloc) >= etudiant.taille)               // test si il y a de l'espace
    {
        ecrireEtudiant(&buf, etudiant);
        ecriredir(tnOVnC, GetHeader(tnOVnC, 1), buf);
    }
    else                // sinon on crier un bloc et on ecrit l'etudiant
    {
        creerBloc(tnOVnC);
        memset(buf.bloc, '\0', sizeof(TBloc)); // initialise le buffer
        ecrireEtudiant(&buf, etudiant);
        ecriredir(tnOVnC, GetHeader(tnOVnC, 1), buf);
    }

    return 0;
   

}

void enterSound() {
    Beep(750, 150);     // la premier case pour Hz et la 2 case pour le temps
    // par example ici 750 Hz et 150 ms
}

void successSound() {    // le son augment la dure deminiue

    Beep(2100, 190);
    Beep(2600, 100);
}


void failSound() {      // le son deminiue la dure augment
    Beep(700, 300);
    Beep(400, 800);

}

void sFSD_ProjectAffichige() {

    bool contin = true;
    int key = 0;
    bool permut = true;
    //int i = 0;
    while (contin)
    {



        system("cls");
        printf("\n\n");
        
               // printf(BLUE);
        const char* afficheStartSFSD[] = {
            "\t ######  ########  ######  ########       ""\t########  ########   #######        ## ########  ######  ########""\t #######    #####    #######   ####### \n",
            "\t##    ## ##       ##    ## ##     ##      ""\t##     ## ##     ## ##     ##       ## ##       ##    ##    ##   ""\t##     ##  ##   ##  ##     ## ##     ##\n",
            "\t##       ##       ##       ##     ##      ""\t##     ## ##     ## ##     ##       ## ##       ##          ##   ""\t       ## ##     ##        ##        ##\n",
            "\t ######  ######    ######  ##     ##      ""\t########  ########  ##     ##       ## ######   ##          ##   ""\t #######  ##     ##  #######   ####### \n",
            "\t      ## ##             ## ##     ##      ""\t##        ##   ##   ##     ## ##    ## ##       ##          ##   ""\t##        ##     ## ##               ##\n",
            "\t##    ## ##       ##    ## ##     ##      ""\t##        ##    ##  ##     ## ##    ## ##       ##    ##    ##   ""\t##         ##   ##  ##        ##     ##\n",
            "\t ######  ##        ######  ########       ""\t##        ##     ##  #######   ######  ########  ######     ##   ""\t#########   #####   #########  ####### \n"
        };


        permut = !permut;
        for (int i = 0; i < 7; i++)
        {

            if (permut) {

                if (i % 2 == 0) printf(PURPLE"%s", afficheStartSFSD[i]);
                else
                    printf(BLUE"%s", afficheStartSFSD[i]);
            }
            else
            {
                if (i % 2 != 0)
                    printf(PURPLE"%s", afficheStartSFSD[i]);
                else
                    printf(BLUE"%s", afficheStartSFSD[i]);
            }
        }

            printf("\n\n\n\n\n");
            printf("\n\n\n\n");
            printf("\n\n\n\n\n\n");

            printf(GRAY"\t\t\t\t\t\t\t\t       press any key to continue " CYAN);


            key = _kbhit();
            if (key != 0) {
                contin = false;
                enterSound();
            }

            if (contin) Sleep(1023);
        
    }


}

int testRevenireMenu(bool* contin ) {

    char restart = ' ';
    printf("\n\nVoulez vous revenire ou menu y/n ? : " CYAN);
    scanf(" %c", &restart); printf(WHITE);
    enterSound();

    (restart == 'y' || restart == 'Y')? *contin = true: *contin = false;

    return 0;
}

void affichageDebut(int optionSelectionne, bool selection,char* nomFichierSelectionne) {

    system("cls");

    // pour aide lutilisateur a savoir quelle fichier est selectionne
    if (selection) { printf(GRAY"\t\t\t -------- Le fichier selection est " BLUE "%s " GRAY "-------- \n", nomFichierSelectionne); }
    else
    {
        printf(GRAY"\t\t\t-------- Pas de fichier selection pour le moment % s--------\n" WHITE);
    }



    printf(PURPLE);
    printf("\t _____ _     _    _____     _        _____             \n"
        "\t|     |_|___|_|  |     |___|_|___   |     |___ ___ _ _ \n"
        "\t| | | | |   | |  | | | | .'| |   |  | | | | -_|   | | |\n"
        "\t|_|_|_|_|_|_|_|  |_|_|_|__,|_|_|_|  |_|_|_|___|_|_|___|\n\n\n");
    printf(BLUE);



    const char* menu[] = {
        GRAY"-0 " BLUE"Selectionne un fichier existant\n",
        GRAY"-1 " BLUE"Creer un fichier (juste creation) \n",
        GRAY"-2 " BLUE"Insertion d'un etudiant \n" ,
        GRAY"+-------------------------------------------------------------------------------------------+\n",

        GRAY"-3 " BLUE"Lecture d'un etudiant \n",
        GRAY"-4 " BLUE"Lecture de tout les etudinats dans un bloc  \n",
        GRAY"-5 " BLUE"Lecture de tout les etudiants  \n",
        GRAY"-6 " BLUE"Lecture de tout les etudiants dans la corbeille \n",
        GRAY"+-------------------------------------------------------------------------------------------+\n",

        GRAY"-7 " BLUE"Avoir le nombre des etudiant   \n",
        GRAY"-8 " BLUE"Avoir le nombre des etudiant supprime dans la corbeille   \n",
        GRAY"-9 " BLUE"Affiche le reste dans un bloc \n",
        GRAY"+-------------------------------------------------------------------------------------------+\n",

        GRAY"-10 " BLUE"Supprime un etudiant logiquement   \n",
        GRAY"-11 " BLUE"Supprime un etudiant completment (physiquement)   \n",
        GRAY"-12 " BLUE"Vider la corbeille \n",
        GRAY"+-------------------------------------------------------------------------------------------+\n",

        GRAY"-13 " BLUE"Modifier un etudiant deja existant\n" WHITE,
        GRAY"-14 " BLUE"Restore un etudinat \n",
        GRAY"-15 " BLUE"Restore tout les  etudinats dans la corbeille \n",
        GRAY"-16 " BLUE"Ordonne le fichier a un autre fichier \n",
        GRAY"+-------------------------------------------------------------------------------------------+\n",

        GRAY"-17 " RED"Deselectionne le fichier\n",
        GRAY"-18 " RED"Quite \n"
    };




    const char* menuSelectionne[] = {
    GRAY"-0 " GREEN"Selectionne un fichier existant\n",
    GRAY"-1 " GREEN"Creer un fichier (juste creation) \n",
    GRAY"-2 " GREEN"Insertion d'un etudiant \n" ,
    GRAY"+-------------------------------------------------------------------------------------------+\n",

    GRAY"-3 " GREEN"Lecture d'un etudiant \n",
    GRAY"-4 " GREEN"Lecture de tout les etudinats dans un bloc  \n",
    GRAY"-5 " GREEN"Lecture de tout les etudiants  \n",
    GRAY"-6 " GREEN"Lecture de tout les etudiants dans la corbeille \n",
    GRAY"+-------------------------------------------------------------------------------------------+\n",

    GRAY"-7 " GREEN"Avoir le nombre des etudiant   \n",
    GRAY"-8 " GREEN"Avoir le nombre des etudiant supprime dans la corbeille   \n",
    GRAY"-9 " GREEN"Affiche le reste dans un bloc \n",
    GRAY"+-------------------------------------------------------------------------------------------+\n",

    GRAY"-10 " GREEN"Supprime un etudiant logiquement   \n",
    GRAY"-11 " GREEN"Supprime un etudiant completment (physiquement)   \n",
    GRAY"-12 " GREEN"Vider la corbeille \n",
    GRAY"+-------------------------------------------------------------------------------------------+\n",

    GRAY"-13 " GREEN"Modifier un etudiant deja existant\n" WHITE,
    GRAY"-14 " GREEN"Restore un etudinat \n",
    GRAY"-15 " GREEN"Restore tout les  etudinats dans la corbeille \n",
    GRAY"-16 " GREEN"Ordonne le fichier a un autre fichier \n",
    GRAY"+-------------------------------------------------------------------------------------------+\n",

    GRAY"-17 " ORANGE"Deselectionne le fichier\n",
    GRAY"-18 " ORANGE"Quite \n"
    };


    for (int i = 0; i < 24; ++i) {
        if (i == optionSelectionne)   printf("%s", menuSelectionne[i]);        
        else    printf("%s", menu[i]);
              
    }

    printf(GRAY"\n+- Choisissez une fonction a faire (with up down arrow , Enter to execute it " WHITE);
    
}



void asciiArtTextLine(const char* text, int animspeed)
{
    int i;
    for (i = 0; i < strlen(text); i++) {

        printf("%c", text[i]);
        Sleep(animspeed);
    }
}


void affichageFin() {


    system("cls");
    Sleep(700);
    printf(PURPLE);

    asciiArtTextLine("                                   ('-.                        _  .-')     ('-.        (`-.                         _  .-')                                        \n"
        "                                  ( OO ).-.                   ( \\( -O )  _(  OO)     _(OO  )_                      ( \\( -O )                                       \n"
        "                                  / . --. / ,--. ,--.          ,------. (,------.,--(_/   ,. \\ .-'),-----.   ,-.-') ,------.       ,--.                            \n"
        "                                  | \\-.  \\  |  | |  |          |   /`. ' |  .---'\\   \\   /(__/( OO'  .-.  '  |  |OO)|   /`. '      '.  \\   .-')                    \n"
        "                                .-'-'  |  | |  | | .-')        |  /  | | |  |     \\   \\ /   / /   |  | |  |  |  |  \\|  /  | |        `--'_(  OO)                   \n"
        "                                 \\| |_.'  | |  |_|( OO )       |  |_.' |(|  '--.   \\   '   /, \\_) |  |\\|  |  |(_/|  |  |_.' |           (,------.                  \n"
        "                                  |  .-.  | |  | | `-' /       |  .  '.' |  .--'    \\     /__)  \\ |  | |  | ,|  |_.'|  .  '.'      ..... '------'                  \n"
        "                               .-.|  | |  |('  '-'(_.-'        |  |\\  \\  |  `---.    \\   /       `'  '-'  '(_|  |   |  |\\  \\                                        \n"
        "                               `-'`--' `--'  `-----'           `--' '--' `------'     `-'          `-----'   `--'   `--' '--'                                       \n"
        , 0);

    printf(CYAN);
    Sleep(300);
    asciiArtTextLine(" \t\t\t\t\t ++  .........-----------------------------------------------------.-...-++##++\n"
        " \t\t\t\t\t  #+.......--------------------------------------------------------.--......-+##++ \n"
        " \t\t\t\t\t  +#-...--.-------------------......-------------------------------.....-..... .+##++ \n"
        " \t\t\t\t\t   +#+...-.-------------------.------...-........---....--...---------------....  .+ \n"
        " \t\t\t\t\t    +#+..-.-----------...-----.--..-.--.-.---.--...-.--....-...-----------...-...-+ \n"
        " \t\t\t\t\t    +##+--.----------....-.....--  +....-..-.-.-.-....-.-.----.-----------.-.. -##+\n"
        " \t\t\t\t\t  ##+. ....--------...-+.-.-...#   ----.-.-.-+ #..-..-..# -..-.-----------....##+ \n"
        " \t\t\t\t       ##+-.......---------..- #.-...-#. .. -.....-.#   #....-..# +-.-.------------.-##+ \n"
        " \t\t\t\t     +-.  ...--------------.-# #.-..--. ....--------. . .+.---.-  .+...----...-----.-##\n"
        " \t\t\t\t      #- ......----.........-  -...--- ......+....+ . .. --....# . .+-..-...-....-... -##\n"
        " \t\t\t\t        #+.....----.....-..-- ..+...+. ..... .-.-.+ ......---+-#.----++++++++--------...-## \n"
        " \t\t\t\t\t  ##........-----..# .. +-.-. ........+..#.....---.--        .     -. ...-+++++-..+#+ \n"
        " \t\t\t\t\t    ##--.--.--.--.-  ....-.-.--...... -+-..--..    .- #.-.   .- . # +          ---.+#+\n"
        " \t\t\t\t\t    #-..--..- .+..+..- -.+-. ..........-#.           .+  .-.- ..  #  -  ... ..      .++- \n"
        " \t\t\t\t\t   #-....----  ---...... .- .......--.                       .#+ -   +. ....    .#### \n"
        " \t\t\t\t\t #+...--.--.- ..-#. .....  ....---.                            . +    - .... -#### \n"
        " \t\t\t\t\t#-...---..--+ ..............---                                .#     + ...  ##\n"
        " \t\t\t\t       + ......-.-.-. ............--            ..                            ......  +#\n"
        " \t\t\t\t      +- ....-.-.-.+ ......    ___         .    .--           +####+_         . ....   +# \n"
        " \t\t\t\t\t##-......-.- .......###++###- .       ....-        -##       ##+       - .....  ##\n"
        " \t\t\t\t\t   ##-..--.-.......*           +     .+-..-+.     --                   . . ...   ## \n"
        " \t\t\t\t\t     #---.--......--.                                                  -....      ## \n"
        " \t\t\t\t\t    +#-.-. +.. ....                                           --.       . ..        +#- \n"
        " \t\t\t\t\t   #-..-.- +- ..-.-+.                 .-. -. .                     .   - .. .#######+\n"
        " \t\t\t\t\t  #- ..- .  #..-       .                                     --       +  +.  -#\n"
        " \t\t\t\t\t +-    . .. ...    +                                            ..       ..  +#+ \n"
        " \t\t\t\t\t  #####- ...-  ..     .                  ..........       .         +.       -#+ \n"
        " \t\t\t\t\t\t#  ...       -.         .   +##..           --##-.  ..       ..-  ##.  ++ \n"
        " \t\t\t\t\t\t#. ..-.    -         -#.                         #    --    -... .#####+++ \n"
        " \t\t\t\t\t\t #  .-.         ..-        .####################-#         ---.  ##+ \n"
        " \t\t\t\t\t\t  #. ...          .  +########+---------#####+###         #  .  ##+ \n"
        " \t\t\t\t\t\t   #.  ..         .####+#+.................-+###         +     ##+ \n"
        " \t\t\t\t\t\t    #-  -           -##+--.----.--------++++#           .    ###+\n"
        " \t\t\t\t\t\t     ###-.-              +#++++++++++#+#.              ..+####+ \n"
        " \t\t\t\t\t\t\t#..-+                                        .-. +#+\n"
        " \t\t\t\t\t\t\t#+. ..-.                                   -.. . ++ \n"
        " \t\t\t\t\t\t\t #. #.. -.                              -#. -#.  #+ \n"
        " \t\t\t\t\t\t\t #+ ##-.####-.                      .-#.#+# +##+ + \n"
        " \t\t\t\t\t\t\t   #-.+++++#-.----               .--..- +++#+.-###+ \n"
        " \t\t\t\t\t\t\t #+. +++---#.-....---.-----------...... #+--+++.-#+ \n"
        " \t\t\t\t\t\t     +##+....+++---+.  ........................ #+++++-...#+ \n"
        " \t\t\t\t\t\t  +##+.......-++---+. ...........----------...  +---+-.--..-##+\n"
        " \t\t\t\t\t\t++#-..........#+---++  ....-----.            . --.-++. ......-##+ \n"
        " \t\t\t\t\t    ++##+............ #+---+++  ..-                  .----+-- .......  .+##+ \n"
        " \t\t\t\t\t  +++#-................#+-++++++                    .+--+--- ........... .++ \n"
        " \t\t\t\t        +++#+..............-.-.-#++-----++.               .++--+--+............... .##+-\n"
        " \t\t\t\t       ++#+............------.. .#+---+--++++.        ..+++--++--+.................. -##+- \n"
        " \t\t\t\t      ++#+..........----........  +#+-------++++++#++++++-------+. ..................  +#++ \n"
        " \t\t\t\t     ++++.........---............. .++---------+++++----------++....................... -#++ \n"
        " \t\t\t\t    ++++.......---.................. .-++-----------------+++-. ........................ -#++ \n"
        " \t\t\t\t   ++++......--.......................  .+++---------+++++-.  ........................... -#++ \n"
        " \t\t\t\t  ++#+.....--............................  --++++++++-..   ................................#++ \n"
        " \t\t\t\t ++++.....--................................    +     .....................................-#++ \n"
        " \t\t\t\t+++#-...--..................................................................................+++ \n", 0);

    printf(GRAY);
}



void fAQ() {

    char faq[300] = { 0 };
    char testfAQ;

    printf(WHITE"Any FAQ about our tool ? y/n: " CYAN);
    scanf(" %c", &testfAQ);
    printf(GRAY);

    if (testfAQ == 'y' || testfAQ == 'Y') {

        printf(GRAY"\nFAQ : "); printf(CYAN);

        getchar();
        fgets(faq, sizeof(faq), stdin);
        printf(WHITE);

        FILE* faqf = fopen(FAQ_FILE, "wb+");

        fwrite(faq, sizeof(faq), 1, faqf);
        fclose(faqf);

        printf(WHITE"\nThanksss !!\n" GRAY);

    }


}

#endif FUNC_H