/*
 *  Analyse lexicale manuelle (sous-ensemble du langage)
 *  - construction des AFN de chaque entite
 *  - transformation AFN -> AFD
 *  - minimisation de l'AFD
 *  - test de quelques mots
 */
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_ETATS 20
#define MAX_TRANS 50

#define EPS     'e'     /* epsilon                 */
#define LETTRE  'l'     /* une lettre [a-zA-Z]     */
#define CHIFFRE 'c'     /* un chiffre [0-9]        */
//structure des transitions
typedef struct {
    int  de;
    char symbole;
    int  vers;
} Transition;

typedef struct {
    int  nb_etats;
    int  etat_initial;
    bool etats_finaux[MAX_ETATS];
    Transition trans[MAX_TRANS];
    int  nb_trans;
    char alphabet[10];
    int  nb_symboles;
} Automate;

/* fonctions de base */
//pour initialiser l'automate a 0 en c au depart les variables ne contient pas des 0
void init_automate(Automate *a) {
    memset(a, 0, sizeof(Automate));
}

void ajouter_transition(Automate *a, int de, char symbole, int vers) {
    a->trans[a->nb_trans].de = de;
    a->trans[a->nb_trans].symbole = symbole;
    a->trans[a->nb_trans].vers = vers;
    a->nb_trans++;
}

void ajouter_alphabet(Automate *a, char symbole) {
    a->alphabet[a->nb_symboles] = symbole;
    a->nb_symboles++;
}

const char *nom_symbole(char s) {
    static char txt[2];
    if (s == EPS)     return "eps";
    if (s == LETTRE)  return "lettre";
    if (s == CHIFFRE) return "chiffre";
    txt[0] = s; txt[1] = '\0';
    return txt;
}

void afficher_automate(Automate *a, const char *titre, char lettre) {
    printf("\n=== %s ===\n", titre);
    printf("Nombre d'etats : %d\n", a->nb_etats);
    printf("Etat initial : %c%d\n", lettre, a->etat_initial);
    printf("Etats acceptants :");
    for (int i = 0; i < a->nb_etats; i++)
    //q pour afn et s pour afd
        if (a->etats_finaux[i]) printf(" %c%d", lettre, i);
    printf("\nTransitions :\n");
    for (int i = 0; i < a->nb_trans; i++)
        printf("  %c%d --[%s]--> %c%d\n", lettre, a->trans[i].de,
               nom_symbole(a->trans[i].symbole), lettre, a->trans[i].vers);
}

/* ---------- construction des AFN (regles de Thompson) ----------*/

/* Mot-cle FOR */
void construire_afn_for(Automate *a) {
    init_automate(a);
    a->nb_etats = 4;
    a->etat_initial = 0;
    a->etats_finaux[3] = true;

    ajouter_transition(a, 0, 'F', 1);
    ajouter_transition(a, 1, 'O', 2);
    ajouter_transition(a, 2, 'R', 3);

    ajouter_alphabet(a, 'F');
    ajouter_alphabet(a, 'O');
    ajouter_alphabet(a, 'R');
}

/* AFFECTATION */
void construire_afn_aff(Automate *a) {
    init_automate(a);
    a->nb_etats = 3;
    a->etat_initial = 0;
    a->etats_finaux[2] = true;

    ajouter_transition(a, 0, '<', 1);
    ajouter_transition(a, 1, '-', 2);

    ajouter_alphabet(a, '<');
    ajouter_alphabet(a, '-');
}

/* IDF  */
void construire_afn_idf(Automate *a) {
    init_automate(a);
    a->nb_etats = 5;
    a->etat_initial = 0;
    a->etats_finaux[4] = true;

    ajouter_transition(a, 0, LETTRE, 1);
    ajouter_transition(a, 1, EPS, 2);        /* entrer dans la boucle */
    ajouter_transition(a, 1, EPS, 4);        /* zero repetition       */
    ajouter_transition(a, 2, LETTRE, 3);
    ajouter_transition(a, 2, CHIFFRE, 3);
    ajouter_transition(a, 2, '_', 3);
    ajouter_transition(a, 3, EPS, 2);        /* recommencer           */
    ajouter_transition(a, 3, EPS, 4);        /* sortir                */

    ajouter_alphabet(a, LETTRE);
    ajouter_alphabet(a, CHIFFRE);
    ajouter_alphabet(a, '_');
}

/* CST_INT = [0-9]+ = chiffre.chiffre* */
void construire_afn_entier(Automate *a) {
    init_automate(a);
    a->nb_etats = 5;
    a->etat_initial = 0;
    a->etats_finaux[4] = true;

    ajouter_transition(a, 0, CHIFFRE, 1);
    ajouter_transition(a, 1, EPS, 2);
    ajouter_transition(a, 1, EPS, 4);
    ajouter_transition(a, 2, CHIFFRE, 3);
    ajouter_transition(a, 3, EPS, 2);
    ajouter_transition(a, 3, EPS, 4);

    ajouter_alphabet(a, CHIFFRE);
}

/* CST_FLOAT = [0-9]+ \. [0-9]+ = chiffre.chiffre* . '.' . chiffre.chiffre* */
void construire_afn_reel(Automate *a) {
    init_automate(a);
    a->nb_etats = 10;
    a->etat_initial = 0;
    a->etats_finaux[9] = true;

    /* partie entiere : chiffre.chiffre* (etats 0 a 4) */
    ajouter_transition(a, 0, CHIFFRE, 1);
    ajouter_transition(a, 1, EPS, 2);
    ajouter_transition(a, 1, EPS, 4);
    ajouter_transition(a, 2, CHIFFRE, 3);
    ajouter_transition(a, 3, EPS, 2);
    ajouter_transition(a, 3, EPS, 4);
    /* le point (q4 : fin de la partie entiere = debut du point) */
    ajouter_transition(a, 4, '.', 5);
    /* partie decimale : chiffre.chiffre* (etats 5 a 9) */
    ajouter_transition(a, 5, CHIFFRE, 6);
    ajouter_transition(a, 6, EPS, 7);
    ajouter_transition(a, 6, EPS, 9);
    ajouter_transition(a, 7, CHIFFRE, 8);
    ajouter_transition(a, 8, EPS, 7);
    ajouter_transition(a, 8, EPS, 9);

    ajouter_alphabet(a, CHIFFRE);
    ajouter_alphabet(a, '.');
}

/* ---------- transformation AFN -> AFD ---------- */

/* epsilon-fermeture(T) : algorithme du cours avec une pile */
void epsilon_fermeture(Automate *afn, bool ens[]) {
    int pile[MAX_ETATS];
    int sommet = 0;

    /* empiler les etats de T */
    for (int e = 0; e < MAX_ETATS; e++)
        if (ens[e]) pile[sommet++] = e;

    while (sommet > 0) {
        int t = pile[--sommet];                       /* depiler t */
        for (int i = 0; i < afn->nb_trans; i++) {
            Transition tr = afn->trans[i];
            /* pour chaque etat u avec une epsilon-transition de t a u */
            if (tr.de == t && tr.symbole == EPS && !ens[tr.vers]) {
                ens[tr.vers] = true;                  /* ajouter u */
                pile[sommet++] = tr.vers;             /* empiler u */
            }
        }
    }
}

/* etats atteints depuis T en lisant le symbole s */
void transiter(Automate *afn, bool T[], char s, bool res[]) {
    for (int i = 0; i < MAX_ETATS; i++) res[i] = false;
    for (int i = 0; i < afn->nb_trans; i++)
        if (afn->trans[i].symbole == s && T[afn->trans[i].de])
            res[afn->trans[i].vers] = true;
}

bool est_vide(bool e[]) {
    for (int i = 0; i < MAX_ETATS; i++)
        if (e[i]) return false;
    return true;
}

bool meme_ensemble(bool a[], bool b[]) {
    for (int i = 0; i < MAX_ETATS; i++)
        if (a[i] != b[i]) return false;
    return true;
}

void afficher_ensemble(bool e[]) {
    bool premier = true;
    printf("{");
    for (int i = 0; i < MAX_ETATS; i++)
        if (e[i]) {
            if (!premier) printf(",");
            printf("q%d", i);
            premier = false;
        }
    printf("}");
}

void afn_vers_afd(Automate *afn, Automate *afd) {
    bool ens[MAX_ETATS][MAX_ETATS];   /* ens[i] = etats de l'AFN contenus dans Si */
    int nb = 1;

    init_automate(afd);
    afd->etat_initial = 0;
    for (int k = 0; k < afn->nb_symboles; k++)
        ajouter_alphabet(afd, afn->alphabet[k]);

    /* S0 = epsilon-fermeture de l'etat initial */
    for (int i = 0; i < MAX_ETATS; i++) ens[0][i] = false;
    ens[0][afn->etat_initial] = true;
    epsilon_fermeture(afn, ens[0]);

    /* pour chaque etat Si et chaque symbole s : U = eps-fermeture(transiter(Si, s)) */
    for (int i = 0; i < nb; i++) {
        for (int k = 0; k < afn->nb_symboles; k++) {
            bool U[MAX_ETATS];
            transiter(afn, ens[i], afn->alphabet[k], U);
            if (est_vide(U)) continue;
            epsilon_fermeture(afn, U);

            int j = -1;                        /* U existe deja ? */
            for (int x = 0; x < nb; x++)
                if (meme_ensemble(ens[x], U)) j = x;

            if (j == -1) {                     /* sinon : nouvel etat */
                j = nb;
                for (int q = 0; q < MAX_ETATS; q++) ens[nb][q] = U[q];
                nb++;
            }
            ajouter_transition(afd, i, afn->alphabet[k], j);
        }
    }
    afd->nb_etats = nb;

    /* Si est final s'il contient un etat final de l'AFN */
    printf("\nSous-ensembles :\n");
    for (int i = 0; i < nb; i++) {
        for (int q = 0; q < afn->nb_etats; q++)
            if (ens[i][q] && afn->etats_finaux[q]) afd->etats_finaux[i] = true;
        printf("  S%d = ", i);
        afficher_ensemble(ens[i]);
        if (afd->etats_finaux[i]) printf("  (final)");
        printf("\n");
    }
}

/* ---------- minimisation de l'AFD ---------- */

/* etat atteint depuis "etat" avec le symbole s (-1 si aucun) */
int destination(Automate *a, int etat, char s) {
    for (int i = 0; i < a->nb_trans; i++)
        if (a->trans[i].de == etat && a->trans[i].symbole == s)
            return a->trans[i].vers;
    return -1;
}

/* i et j restent ensemble s'ils sont dans le meme groupe
   et vont dans le meme groupe pour chaque symbole        */
bool equivalents(Automate *a, int groupe[], int i, int j) {
    if (groupe[i] != groupe[j]) return false;
    for (int k = 0; k < a->nb_symboles; k++) {
        int di = destination(a, i, a->alphabet[k]);
        int dj = destination(a, j, a->alphabet[k]);
        int gi = (di == -1) ? -1 : groupe[di];
        int gj = (dj == -1) ? -1 : groupe[dj];
        if (gi != gj) return false;
    }
    return true;
}

void minimiser(Automate *afd, Automate *min) {
    int groupe[MAX_ETATS], nouveau[MAX_ETATS];
    int nb_groupes = 0, nb;

    /* partition initiale : groupe 0 = non finaux, groupe 1 = finaux */
    for (int i = 0; i < afd->nb_etats; i++)
        groupe[i] = afd->etats_finaux[i] ? 1 : 0;
    bool g0 = false, g1 = false;
    for (int i = 0; i < afd->nb_etats; i++) {
        if (groupe[i] == 0) g0 = true; else g1 = true;
    }
    nb_groupes = g0 + g1;

    /* on separe les groupes jusqu'a ce que rien ne change */
    while (true) {
        nb = 0;
        for (int i = 0; i < afd->nb_etats; i++) nouveau[i] = -1;
        for (int i = 0; i < afd->nb_etats; i++) {
            if (nouveau[i] != -1) continue;
            nouveau[i] = nb;
            for (int j = i + 1; j < afd->nb_etats; j++)
                if (nouveau[j] == -1 && equivalents(afd, groupe, i, j))
                    nouveau[j] = nb;
            nb++;
        }
        for (int i = 0; i < afd->nb_etats; i++) groupe[i] = nouveau[i];
        if (nb == nb_groupes) break;
        nb_groupes = nb;
    }

    /* AFD minimal : un etat par groupe */
    init_automate(min);
    min->nb_etats = nb_groupes;
    min->etat_initial = groupe[afd->etat_initial];
    for (int k = 0; k < afd->nb_symboles; k++)
        ajouter_alphabet(min, afd->alphabet[k]);
    for (int i = 0; i < afd->nb_etats; i++)
        if (afd->etats_finaux[i]) min->etats_finaux[groupe[i]] = true;
    for (int i = 0; i < afd->nb_trans; i++) {
        int de = groupe[afd->trans[i].de];
        int vers = groupe[afd->trans[i].vers];
        if (destination(min, de, afd->trans[i].symbole) == -1)
            ajouter_transition(min, de, afd->trans[i].symbole, vers);
    }

    printf("\nGroupes :\n");
    for (int g = 0; g < nb_groupes; g++) {
        printf("  S%d = {", g);
        bool premier = true;
        for (int i = 0; i < afd->nb_etats; i++)
            if (groupe[i] == g) {
                if (!premier) printf(",");
                printf("S%d", i);
                premier = false;
            }
        printf("}\n");
    }
    if (nb_groupes == afd->nb_etats) printf("  -> l'AFD est deja minimal\n");
}

/* ---------- test d'un mot ---------- */

bool correspond(char symbole, char c) {
    if (symbole == LETTRE)  return isalpha((unsigned char)c);
    if (symbole == CHIFFRE) return isdigit((unsigned char)c);
    return symbole == c;
}

bool reconnaitre(Automate *afd, const char *mot) {
    int etat = afd->etat_initial;
    for (int i = 0; mot[i] != '\0'; i++) {
        int suivant = -1;
        for (int k = 0; k < afd->nb_trans; k++)
            if (afd->trans[k].de == etat && correspond(afd->trans[k].symbole, mot[i]))
                suivant = afd->trans[k].vers;
        if (suivant == -1) return false;      /* pas de transition : rejete */
        etat = suivant;
    }
    return afd->etats_finaux[etat];
}

/* ---------- programme principal ---------- */

void traiter(Automate *afn, const char *nom, const char *mots[], int nb_mots) {
    Automate afd, min;
    char titre[60];

    bool a_epsilon = false;
    for (int i = 0; i < afn->nb_trans; i++)
        if (afn->trans[i].symbole == EPS) a_epsilon = true;

    if (!a_epsilon) {
        sprintf(titre, "AFN/AFD - %s (deja deterministe)", nom);
        afficher_automate(afn, titre, 'q');
        afd = *afn;
    } else {
        sprintf(titre, "AFN - %s", nom);
        afficher_automate(afn, titre, 'q');
        afn_vers_afd(afn, &afd);
        sprintf(titre, "AFD - %s", nom);
        afficher_automate(&afd, titre, 'S');
    }

    minimiser(&afd, &min);
    sprintf(titre, "AFD minimal - %s", nom);
    afficher_automate(&min, titre, 'S');

    printf("\nTests :\n");
    for (int i = 0; i < nb_mots; i++)
        printf("  %-10s -> %s\n", mots[i], reconnaitre(&min, mots[i]) ? "accepte" : "rejete");
}

int main(void) {
    Automate afn;

    printf("===== Analyse lexicale manuelle - RoboCode =====\n");

    const char *mots_for[] = { "FOR", "for", "FO", "FORM" };
    construire_afn_for(&afn);
    traiter(&afn, "Mot-cle FOR", mots_for, 4);

    const char *mots_aff[] = { "<-", "<", "<=" };
    construire_afn_aff(&afn);
    traiter(&afn, "Affectation <-", mots_aff, 3);

    const char *mots_idf[] = { "vitesse", "x_1", "2x", "_temp" };
    construire_afn_idf(&afn);
    traiter(&afn, "Identificateur", mots_idf, 4);

    const char *mots_int[] = { "0", "100", "12a" };
    construire_afn_entier(&afn);
    traiter(&afn, "Entier", mots_int, 3);

    const char *mots_reel[] = { "2.5", "3.14", "3.", ".5" };
    construire_afn_reel(&afn);
    traiter(&afn, "Reel", mots_reel, 4);

    return 0;
}