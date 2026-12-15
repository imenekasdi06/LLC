#ifndef LOG_LLC_BIBLIO_H_INCLUDED
#define LOG_LLC_BIBLIO_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <windows.h>
// Definition des structures
typedef struct {
    char type[10];
    int LB;
    int SM;
} logement_info;

typedef struct logement {
    int id;
    char type[10];
    float superficie;
    char quartier[100];
    float distance;
    float loyer;
    struct logement *next;
    bool status;
} logement;

typedef struct locataire {
    int id;
    char nom[100];
    char prenom[100];
    int telephone;
    struct locataire *next;
} locataire;

typedef struct location {
    int id_locataire;
    int id_logement;
    char date_debut[100];
    char date_fin[100];
    struct location *next;
} location;

typedef struct quartier {
    char nom[100];          // Name of the neighborhood
    int count;              // Number of rented logements
    struct logement* logements; // Linked list of logements in this quartier
    struct quartier* next;  // Pointer to the next quartier
} quartier;
// Définition des pointeurs
typedef struct logement* ptr1;
typedef struct locataire* ptr2;
typedef struct location* ptr3;

// Déclaration des fonctions
     // color_utils & Animation
void clearScreen();
void Reset();
void Animate_str(const char *str, int delay);
void Animate_lines(const char *lines[], int num_lines, int line_delay);
void green();
void white();
void blue();
void gray();
void red();
void setColor(int color);
void darkBlue();
void darkGray();
void bg_red();
void bg_white();
void bg_yellow();
void bg_gray();
void welcome();
void displayMenu();
       //Machine Abstraite
void next1(ptr1* p);
void next2(ptr2* p);
void next3(ptr3* p);
void ass_id1(ptr1 p, int value);
void ass_type(ptr1 p, char value[10]);
void ass_superficie(ptr1 p, float value);
void ass_quartier(ptr1 p, char value[100]);
void ass_distance(ptr1 p, float value);
void ass_id2(ptr2 p, int value);
void ass_nom(ptr2 p, char value[100]);
void ass_prenom(ptr2 p, char value[100]);
void ass_num(ptr2 p, int value);
void ass_adress2(ptr2 p1, ptr2 p2);
void ass_loyer(ptr1 p);
void allocate1(ptr1* p);
void allocate2(ptr2* p);
void allocate3(ptr3* p);
void ass_idloc(ptr3 p, int value);
void ass_idlog(ptr3 p, int value);
void ass_debut(ptr3 p, char value[100]);
void ass_fin(ptr3 p, char value[100]);
void ass_adress3(ptr3 p1, ptr3 p2);
float loyer_minimal(ptr1 proche_array[12]);

void create_fichier_logement(const char *fichier_logement);
ptr1 create_list1();
void create_fichier_locataire(const char *fichier_locataire);
ptr2 create_list2();
void create_fichier_location(const char *fichier_location);
ptr3 creat_list3();
void display_logements(ptr1 head1);
void display_locataires(ptr2 head2);
void display_locations(ptr3 head3);
void add_logement(ptr1* head1);
void add_locataire(ptr2* head2);
void add_location(ptr3* head3, ptr1 logement_head, ptr2 locataire_head);
void display_occupe(ptr3 head3);
void display_free(ptr3 head3);
ptr3 display_locataire_superficie(ptr3 head3, ptr2 head2, ptr1 head1);
void logement_proche(ptr1 head1, ptr1 proche_array[12]);
ptr1 close_cheap(ptr1 head1, ptr1 proche_array[12]);
float find_loyer(int logement_id, ptr1 head1);
ptr3 list_type(ptr3 head3, ptr1 head1, char type[10]);
void generate_sorted_lists(ptr3 head3, ptr1 head1, ptr3* list_F2, ptr3* list_F3, ptr3* list_F4, ptr3* list_Studio);
void N_bytype(ptr3 head3, ptr1 head1);
void N_loue(ptr3 head3);
quartier* add_quartier(quartier** head_quartier, char quartier_name[100]);
quartier* generate_quartier_list(ptr3 head3, ptr1 head1);
void display_quartier_list(quartier* head_quartier);
ptr2 delete_locataire(ptr2 head2, ptr3 head3, ptr2 archive_headlocataire);
ptr1 delete_logement(ptr1 head1,ptr3 head3,ptr1 archive_headlogement );
ptr3 delete_location(ptr3 *head3,ptr3 archive_headlocation);
ptr1 delete_logement_by_type(ptr1 *head1, ptr3 head3, ptr1 archive_headlogement);



#endif // LOG_LLC_BIBLIO_H_INCLUDED
