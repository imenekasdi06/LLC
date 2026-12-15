#include "LOG_LLC_BIBLIO.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <conio.h>
#include <windows.h>
#include <unistd.h>
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13
#define KEY_ESC 27
#define MAX_OPTIONS 10
logement_info logement_type[] ={// an array that containts the struct as an element
       {"studio",15000,20},
       {"F2",20000,45},
       {"F3",30000,65},
       {"F4",45000,85},
};
/*****************************************************COULEURS&AFFICHAGE*************************************************************************/
void clearScreen() {
    system("cls");
}
void Reset() {
    printf("\033[0m");
}
// Fonction pour animer le texte
void Animate_str(const char *str, int delay) {
    while (*str) {
        putchar(*str++);
        fflush(stdout);
        usleep(delay);  // Délai entre chaque caractère
    }
}
// Fonction pour animer le texte avec un délai entre les lignes
void Animate_lines(const char *lines[], int num_lines, int line_delay) {
    for (int i = 0; i < num_lines; i++) {
        Animate_str(lines[i], 10000);  // Délai entre les caractères
        usleep(line_delay);           // Délai entre les lignes
    }
}

void green() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}

void white() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void blue() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_INTENSITY | FOREGROUND_BLUE);
}

void gray() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

void red() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
}
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void darkBlue() {
    setColor(FOREGROUND_BLUE);  // Bleu fonc�
}
void darkGray() {
    setColor(FOREGROUND_INTENSITY);  // Gris fonc�
}

void bg_red() {
     setColor(BACKGROUND_RED);
}
void bg_white() {
    setColor(BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY);  // Fond blanc
}
void bg_yellow() {
    setColor(BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_INTENSITY);  // Fond jaune clair
}
void bg_gray() {
    setColor(BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE);  // Fond gris
}

/*------------------------------------------------------------WELCOME---------------------------------------------------------------------------*/
void welcome() {
    // Délai entre les lignes (en microsecondes)
    int line_delay = 1000;  // 200 ms

    // Tableau de lignes pour l'en-tête
    const char *header[] = {
        "\n\t+============================================================================================================+      \n",
        "\t|                                     HIGHER SCHOOL OF COMPUTER SCIENCE                                      |      \n",
        "\t|                                            TP1 : LINKED LISTS                                              |      \n",
        "\t+============================================================================================================+      \n\n"
    };

    // Tableau de lignes pour les informations des créateurs
    const char *creators[] = {
        "\t+============================================================================================================+        \n",
        "\t| CREATED BY:                                                                                                |       \n",
        "\t|                  BERREHILKATEL KHADIDJA                                                                    |       \n",
        "\t|                  KASDI IMENE                                                                               |       \n",
        "\t|                                                                                                            |       \n",
        "\t|                                              SECTION: B                            GROUP: 07               |       \n",
        "\t|                                                                                                            |       \n",
        "\t| SUPERVISED BY: Mrs Daoudi Asmaa                                                                            |       \n",
        "\t+============================================================================================================+       \n\n"
    };


    // Tableau de lignes pour le guide d'utilisation du menu
    const char *menu_guide[] = {
        "\n                        ********************Menu Usage Guide:*******************                                      \n\n",
        "                                  1. Use arrow keys to navigate menu.                                                  \n",
        "                                  2. Press Enter to select highlighted option.                                         \n",
        "                                  3. Mouse input supported: Click on option.                                           \n",
        "                                  4. Interactive interface for easy selection.                                         \n",
        "                                  5. Convenient way to interact with program.                                          \n\n\n"
    };

    // Animer l'en-tête
    blue();

    Animate_lines(header, 4, 500);

    // Animer les informations de l'année
    bg_white();
    Animate_str("\t\t                        |   CPI - 1st Preparatory Year - 2024/2025   |                                            \n\n", 10000);

    // Animer les informations des créateurs
    gray();
    Animate_lines(creators, 9, 200);

 blue();

    Animate_str("  _______    _____    __ \n", line_delay);
    Animate_str(" |__   __|  |  __ \\  /_ |\n", line_delay);
    Animate_str("    | |     | |__) |  | |\n", line_delay);
    Animate_str("    | |     |  ___/   | |\n", line_delay);
    Animate_str("    | |     | |       | |\n", line_delay);
    Animate_str("    |_|     |_|       |_|\n", line_delay);

    // Animer l'invite pour continuer
         Reset();
    gray();
   printf("\n\n\nPRESS ENTER TO CONTINUE...");
 while (getch() != KEY_ENTER); /* Wait for Enter key press*/

    // Effacer l'écran et animer le guide d'utilisation du menu
    clearScreen();
    blue();
    bg_yellow();
    Animate_lines(menu_guide, 6, line_delay);
      Reset();
    gray();
   printf("PRESS ENTER TO CONTINUE...");
 while (getch() != KEY_ENTER); /* Wait for Enter key press*/
clearScreen();

 blue();

}
// Fonction pour afficher le menu avec ou sans animation
void displayMenu() {
    static bool first_display = true;  // Variable statique pour vérifier si c'est la première fois
    int line_delay = 1000;  // 100 ms
    int delay = 1000;       // 100 ms

    clearScreen();

    // Animation uniquement lors du premier affichage
    if (first_display) {
        Animate_str("\n", line_delay);
        Animate_str("       _ __ ___   ___ _ __  _   _             \n", line_delay);
        Animate_str("      | '_ ` _ \\ / _ \\ '_ \\| | | |            \n", line_delay);
        Animate_str("      | | | | | |  __/ | | | |_| |            \n", line_delay);
        Animate_str("      |_| |_| |_|\\___|_| |_|\\__,_|            \n\n", line_delay);
        Animate_str("\n-------------------------------- Choose an option---------------------------------------\n", delay);
        printf("\n");
    } else {
        // Affichage statique pour les affichages suivants
        printf("\n");
        printf("       _ __ ___   ___ _ __  _   _             \n");
        printf("      | '_ ` _ \\ / _ \\ '_ \\| | | |            \n");
        printf("      | | | | | |  __/ | | | |_| |            \n");
        printf("      |_| |_| |_|\\___|_| |_|\\__,_|            \n\n");
        printf("\n-------------------------------- Choose an option---------------------------------------\n");
        printf("\n");
    }

    // Affichage des options du menu (toujours statique après la première fois)
    white();
    if (first_display) {
        Animate_str("1) Add a new logement\n", delay);
        Animate_str("2) Add a new locataire\n", delay);
        Animate_str("3) Add a new location\n", delay);
        Animate_str("4) Delete a logement\n", delay);
        Animate_str("5) Delete a location\n", delay);
        Animate_str("6) Delete a locataire\n", delay);
        Animate_str("7) Delete logements by type\n", delay);
        Animate_str("8) Display logements sorted by price for a given type\n", delay);
        Animate_str("9) Print all occupied logements\n", delay);
        Animate_str("10) Print available logements based on a date\n", delay);
        Animate_str("11) Display locataires surpassing the average surface area\n", delay);
        Animate_str("12) Display the closest and cheapest logements\n", delay);
        Animate_str("13) Check history: Number of logements rented by type in a given year\n", delay);
        Animate_str("14) Check history: Number of logements rented in a given year\n", delay);
        Animate_str("15) Display rented logements grouped by quartier and year\n", delay);
    } else {
        printf("1) Add a new logement\n");
        printf("2) Add a new locataire\n");
        printf("3) Add a new location\n");
        printf("4) Delete a logement\n");
        printf("5) Delete a location\n");
        printf("6) Delete a locataire\n");
        printf("7) Delete logements by type\n");
        printf("8) Display logements sorted by price for a given type\n");
        printf("9) Print all occupied logements\n");
        printf("10) Print available logements based on a date\n");
        printf("11) Display locataires surpassing the average surface area\n");
        printf("12) Display the closest and cheapest logements\n");
        printf("13) Check history: Number of logements rented by type in a given year\n");
        printf("14) Check history: Number of logements rented in a given year\n");
        printf("15) Display rented logements grouped by quartier and year\n");
    }

    Reset();
    printf("\nPlease enter a number (1-15): ");

    // Désactiver l'animation pour les affichages suivants
    first_display = false;
}



/**********************************************************************MACHINE ABSTRAITE***********************************************************************************/
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

//******************************************************************************************************************************************************************************************* //
void next1(ptr1* p){ // to jump to the next node
    *p=(*p)->next;
};
void next2(ptr2* p){//to jump to the next node
   *p=(*p)->next;
};
void next3(ptr3* p){// to jump to the next node
   *p=(*p)->next;
};
void ass_id1(ptr1 p ,int value ){ //assign the id to the user
    p->id=value;
};
void ass_type(ptr1 p,char value[10]){ //assign the type of the aparetement
 strcpy(p->type,value);
};
void ass_superficie(ptr1 p, float value){ // assign the superficie if the aparetement
      p->superficie=value;
};
void ass_quartier(ptr1 p,char value[100]){ // assign the quartier's name of the aparetement
  strcpy(p->quartier,value);
};
void ass_distance(ptr1 p , float value){ // assign the distance of the quartier
   p->distance=value;
};
//assign information about the locataire---------------------------------------------------------------------------------------//
void ass_id2(ptr2 p,int value){
    p->id=value;
}
void ass_nom(ptr2 p,char value[100]){
    strcpy(p->nom,value);
};
void ass_prenom(ptr2 p,char value[100]){
    strcpy(p->prenom,value);
};
void ass_num(ptr2 p,int value){
   p->telephone=value;
};
void ass_adress2(ptr2 p1,ptr2 p2){
       p1->next=p2;
};


//** a module to calcule the loyer **//
void ass_loyer(ptr1 p){
    for (int i = 0; i < 4; i++)
    {
         if (strcasecmp(logement_type[i].type,p->type)==0)
         {
            p->loyer=logement_type[i].LB + (p->superficie - logement_type[i].SM) * 800;
            return;
         }

    }
};
void allocate1(ptr1* p){//to allocate a node for the first list of the logement
       *p= (ptr1)malloc(sizeof(logement));

};
void allocate2(ptr2* p){// to alloctae a node for the second list of the logement
       *p=(ptr2)malloc(sizeof(locataire));

};
void allocate3(ptr3* p){//to alloctae a node for the third list of the location
      *p=(ptr3)malloc(sizeof(location));
};
// assign information about fich_location ----------------------------------------------------------------------------------------------//
void ass_idloc(ptr3 p,int value){
    p->id_locataire=value;
};
void ass_idlog(ptr3 p,int value ){
   p->id_logement=value;
};
void ass_debut(ptr3 p,char value[100]){
  strcpy(p->date_debut,value);
};
void ass_fin(ptr3 p,char value[100]){
  strcpy(p->date_fin,value);
};
void ass_adress3(ptr3 p1,ptr3 p2){
   p1->next=p2;
};
float loyer_minimal(ptr1 proche_array[12]) {
    float min_loyer = proche_array[0]->loyer; // Start with the first logement

    for (int i = 1; i < 12; i++) {
        if (proche_array[i] != NULL && proche_array[i]->loyer < min_loyer) {
            min_loyer = proche_array[i]->loyer;
        }
    }

    return min_loyer;
}


//************************************************************************************************************************************************************************* */
/****************************************************************************************************************************************************************************/
void create_fichier_logement(const char *fichier_logement) {
    // Open the file in write mode
    FILE *fichier = fopen("fichier_logement", "w");

    // check if its open
    if (fichier == NULL) {
        printf("Erreur: you cant create this fichier %s\n",fichier_logement);
        return; // Sortir de la fonction en cas d'�chec
    }

    // fill the fichier with the infos about the logement
    fprintf(fichier, "1 F2 50 Bab_Ezzouar 10 4delay0 1\n");
    fprintf(fichier, "2 Studio 18 El_Harrach 5 20000 0\n");
    fprintf(fichier, "3 F3 70 Kouba 8 60000 1\n");
    fprintf(fichier, "4 F4 90 Hydra 12 7delay0 1\n");
    fprintf(fichier, "5 F2 45 Ain_Benian 15 40000 0\n");
    fprintf(fichier, "6 Studio 20 Bordj_El_Kiffan 7 22000 1\n");
    fprintf(fichier, "7 F3 75 El_Mouradia 9 62000 1\n");
    fprintf(fichier, "8 Studio 22 Ain_Taya 6 2delay0 0\n");
    fprintf(fichier, "9 F4 95 Dely_Brahim 14 80000 1\n");
    fprintf(fichier, "10 F2 48 Bab_El_Oued 4 42000 1\n");
    fprintf(fichier, "11 Studio 19 Hussein_Dey 8 23000 0\n");
    fprintf(fichier, "12 F3 68 Cheraga 10 58000 1\n");
    fprintf(fichier, "13 F4 88 Ben_Aknoun 12 72000 1\n");
    fprintf(fichier, "14 F2 46 Hydra 7 41000 0\n");
    fprintf(fichier, "15 Studio 21 Bir_Mourad_Rais 5 24000 1\n");
    fprintf(fichier, "16 F3 72 Kouba 11 59000 0\n");
    fprintf(fichier, "17 F4 85 Dely_Brahim 13 74000 1\n");
    fprintf(fichier, "18 Studio 23 Alger_Centre 3 26000 1\n");
    fprintf(fichier, "19 F2 47 Bab_Ezzouar 8 43000 0\n");
    fprintf(fichier, "20 F3 77 Birkhadem 9 61000 1\n");
    fprintf(fichier, "21 F2 49 El_Madania 6 44000 1\n");
    fprintf(fichier, "22 Studio 20 Oued_Koriche 4 21000 0\n");
    fprintf(fichier, "23 F3 74 Birkhadem 10 60000 1\n");
    fprintf(fichier, "24 F4 92 Kouba 11 77000 1\n");
    fprintf(fichier, "25 F2 44 Bab_Ezzouar 9 39000 0\n");
    fprintf(fichier, "26 Studio 18 Birkhadem 5 19000 1\n");
    fprintf(fichier, "27 F3 78 El_Harrach 7 62000 0\n");
    fprintf(fichier, "28 F4 89 Cheraga 12 73000 1\n");
    fprintf(fichier, "29 F2 50 Hydra 10 4delay0 1\n");
    fprintf(fichier, "30 Studio 22 Bab_El_Oued 6 2delay0 0\n");

    // Fermer le fichier
    fclose(fichier);
}
// a function to create a list based on this info of the fichier

 ptr1 create_list1(){
      ptr1 head1 = NULL;// the head of the list
      ptr1 temp = NULL;// a temporary node for the transformations
      char check[256]; // to store the line in check
      FILE* fichier=fopen("fichier_logement","r");//open fichier in read mode
           while (fgets(check,sizeof(check),fichier))
          {

              if (strlen(check)<=1)
              {
                  continue;//if the line is empty continue
              }
                  ptr1 new_node;
                  allocate1(&new_node);

                  sscanf(check,"%d %s %f %s %f",&new_node->id,new_node->type,&new_node->superficie,new_node->quartier,&new_node->distance);
                  new_node->next=NULL;
                  ass_loyer(new_node);

              if (head1==NULL)
                {
                  head1=new_node;
                 temp=new_node;
                }
             else{
                 temp->next=new_node;
                 next1(&temp);
                 //temp=new_node;
                 }

                }
             fclose(fichier);
         return head1;
};
// a function to create the list of the locataire
void create_fichier_locataire(const char *fichier_locataire) {
    // Open the file in write mode
    FILE *fichier2 = fopen("fichier_locataire", "w");

    // check if its open
    if (fichier2 == NULL) {
        printf("Erreur: you cant create this fichier %s\n",fichier_locataire);
        return; // you can't create this file
    }

    // fill the fichier with the infos about the logement
    fprintf(fichier2, "1 Benali Ahmed 0556123456\n");
    fprintf(fichier2, "2 Touati Samira 0666987456\n");
    fprintf(fichier2, "3 Haddad Yassine 0777234567\n");
    fprintf(fichier2, "4 Bensalem Nadia 0556789123\n");
    fprintf(fichier2, "5 Mecheri Karim 0666345789\n");
    fprintf(fichier2, "6 Zerrouki Amina 0777891234\n");
    fprintf(fichier2, "7 Ounissi Fares 0556432987\n");
    fprintf(fichier2, "8 Boulifa Nora 0666456732\n");
    fprintf(fichier2, "9 Meddour Sofiane 0777564321\n");
    fprintf(fichier2, "10 Khelifa Amira 0556873456\n");
    fprintf(fichier2, "11 Saadi Rachid 0666123987\n");
    fprintf(fichier2, "12 Lounis Farida 0777345891\n");
    fprintf(fichier2, "13 Maouche Hichem 0556987123\n");
    fprintf(fichier2, "14 Nehari Leila 0666654321\n");
    fprintf(fichier2, "15 Merabet Reda 0777234895\n");
    fprintf(fichier2, "16 Boukhalfa Samia 0556456789\n");
    fprintf(fichier2, "17 Gherbi Adel 0666789123\n");
    fprintf(fichier2, "18 Zerguine Nacim 0777654321\n");
    fprintf(fichier2, "19 Belaid Yasmine 0556987345\n");
    fprintf(fichier2, "20 Berrouane Salim 0666345897\n");



    // close trhe fille
    fclose(fichier2);
}
// a function to create the second list containing the locataire
ptr2 create_list2(){
    ptr2 head2 = NULL;// the head of the list
    ptr2 temp = NULL;// a temporary node for the transformations
    char check[256]; // to store the line in check
    FILE* fichier2=fopen("fichier_locataire","r");//open fichier in read mode
         while (fgets(check,sizeof(check),fichier2))
        {

            if (strlen(check)<=1)
            {
                continue;//if the line is empty continue
            }
                ptr2 new_node;
                allocate2(&new_node);

                sscanf(check,"%d %s %s %d ",&new_node->id,new_node->nom,new_node->prenom,&new_node->telephone);
                new_node->next=NULL;

            if (head2==NULL)
              {
                head2=new_node;
               temp=new_node;
              }
           else{
               temp->next=new_node;
               next2(&temp);
               //temp=new_node;
               }

              }
           fclose(fichier2);
       return head2;
};
void create_fichier_location(const char *fichier_location) {
    // Open the file in write mode
    FILE *fichier3 = fopen("fichier_location", "w");

    // check if its open
    if (fichier3 == NULL) {
        printf("Erreur: you cant create this fichier %s\n",fichier_location);
        return; // you can't create this file
    }

    // fill the fichier with the infos about the logement
    fprintf(fichier3, "1 1 2024-01-10 2025-01-10\n");
    fprintf(fichier3, "2 3 2023-05-20 2024-05-20\n");
    fprintf(fichier3, "3 5 2024-07-15 2025-07-15\n");
    fprintf(fichier3, "4 2 2023-09-01 2024-09-01\n");
    fprintf(fichier3, "5 6 2024-02-28 2025-02-28\n");
    fprintf(fichier3, "6 4 2023-11-10 2024-11-10\n");
    fprintf(fichier3, "7 7 2024-01-15 2025-01-15\n");
    fprintf(fichier3, "8 9 2023-06-30 2024-06-30\n");
    fprintf(fichier3, "9 8 2024-09-10 2025-09-10\n");
    fprintf(fichier3, "10 10 2023-12-05 2024-12-05\n");
    fprintf(fichier3, "11 12 2024-03-12 2025-03-12\n");
    fprintf(fichier3, "12 11 2023-10-20 2024-10-20\n");
    fprintf(fichier3, "13 14 2024-05-25 2025-05-25\n");
    fprintf(fichier3, "14 15 2023-08-18 2024-08-18\n");
    fprintf(fichier3, "15 13 2024-07-07 2025-07-07\n");
    fprintf(fichier3, "16 16 2023-09-29 2024-09-29\n");
    fprintf(fichier3, "17 18 2024-04-10 2025-04-10\n");
    fprintf(fichier3, "18 17 2023-11-11 2024-11-11\n");
    fprintf(fichier3, "19 19 2024-02-14 2025-02-14\n");
    fprintf(fichier3, "20 20 2023-10-01 2024-10-01\n");



    // close trhe fille
    fclose(fichier3);
}
// a function to create the third list that contains the location
ptr3 creat_list3(){
    ptr3 head3=NULL;
    ptr3 temp=NULL;
    char check[256];
    FILE* fichier3=fopen("fichier_location","r");
    while (fgets(check,sizeof(check),fichier3))
    {
         if (strlen(check)<=1)
         {
            continue;
         }
         ptr3 new_node;
         allocate3(&new_node);
         sscanf(check,"%d %d %s %s",&new_node->id_logement,&new_node->id_locataire,&new_node->date_debut,new_node->date_fin);
         new_node->next=NULL;
         if (head3==NULL)
         {
            head3=new_node;
            temp=new_node;
         }
         else{
         temp->next=new_node;
        next3(&temp);
        }
    }
    fclose(fichier3);
    return head3;
}
void display_logements(ptr1 head1) {
    printf("\n List of Logements:\n");
    if (head1 == NULL) {
        printf("No logements available.\n");
        return;
    }

    ptr1 temp = head1;
    while (temp != NULL) {
        printf("ID: %d | Type: %s | Superficie: %.2f | Quartier: %s | Distance: %.2f km | Loyer: %.2f\n",
               temp->id, temp->type, temp->superficie, temp->quartier, temp->distance, temp->loyer);
        temp = temp->next;
    }
}
void display_locataires(ptr2 head2) {
    printf("\n List of Locataires:\n");
    if (head2 == NULL) {
        printf("No locataires available.\n");
        return;
    }

    ptr2 temp = head2;
    while (temp != NULL) {
        printf("ID: %d | Name: %s %s | Phone: %d\n",
               temp->id, temp->nom, temp->prenom, temp->telephone);
        temp = temp->next;
    }
}
void display_locations(ptr3 head3) {
    printf("\n List of Locations:\n");
    if (head3 == NULL) {
        printf("No locations available.\n");
        return;
    }

    ptr3 temp = head3;
    while (temp != NULL) {
        printf(" Logement ID: %d |  Locataire ID: %d |  Start: %s |  End: %s\n",
               temp->id_logement, temp->id_locataire, temp->date_debut, temp->date_fin);
        temp = temp->next;
    }
}
// add a logement to the list
void add_logement(ptr1* head1) {
    ptr1 new_logement;
    allocate1(&new_logement);  //  Allocate memory

    // Find the max ID in the current list
    int max_id = 0;
    ptr1 temp = *head1;
    while (temp != NULL) {
        if (temp->id > max_id) {
            max_id = temp->id;
        }
        temp = temp->next;
    }
    new_logement->id = max_id + 1;  // Assign new ID

    // Ask the user for input
    char type[10], quartier[100];
    float superficie, distance;

    printf("Enter logement type (Studio, F2, F3, F4): ");
    scanf("%s", type);
    ass_type(new_logement, type);  //  Assign type

    printf("Enter superficie: ");
    scanf("%f", &superficie);
    ass_superficie(new_logement, superficie);  //  Assign superficie

    printf("Enter quartier: ");
    scanf("%s", quartier);
    ass_quartier(new_logement, quartier);  //  Assign quartier

    printf("Enter distance: ");
    scanf("%f", &distance);
    ass_distance(new_logement, distance);  //  Assign distance

    // Assign loyer automatically
    ass_loyer(new_logement);  // Calculate and assign loyer

    // Insert at the beginning of the list to make it easier when adding a location
    new_logement->next = *head1;
    *head1 = new_logement;  // Update head pointer

}
void add_locataire(ptr2* head2) {
     ptr2 new_locataire;
     allocate2(&new_locataire);  //  Allocate memory
     // Find the max ID in the current list
     int max_id = 0;
     ptr2 temp = *head2;
     while (temp != NULL) {
        if (temp->id > max_id) {
            max_id = temp->id;
        }
        temp = temp->next;
    }
     new_locataire->id = max_id + 1;  // Assign new ID
     // Ask the user for input
     printf("Enter name of this locataire:\n");
     char name[100];
     scanf("%s", name);
     ass_nom(new_locataire,name);
     printf("Enter the prenon of this locataie : \n");
     char prenom[100];
     scanf("%s", prenom);
     ass_prenom(new_locataire,prenom);
     printf("please enter the phone number of this locataire  :\n");
     int num;
     scanf("%d", &num);
     ass_num(new_locataire,num);
     // Insert at the beginning of the list to make it easier when adding a location
     new_locataire->next = *head2;
    *head2 = new_locataire;  // Update head pointer

}

// add a location to the list
void add_location(ptr3* head3, ptr1 logement_head, ptr2 locataire_head) {
    ptr3 new_location = NULL;
    allocate3(&new_location);

    printf("Please enter the logement type that you want to rent: ");
    char type[10];
    scanf(" %9s", type);  // Space before %9s to ignore leading whitespace

    ptr1 try1 = logement_head;
    bool found = false;  // Flag to check if any available logement was found

    // First pass: display all available logements of the requested type
    while (try1 != NULL) {
        // Check if the logement is available and matches the type
        if (try1->status == 1 && strcmp(try1->type, type) == 0) {
            found = true;  // At least one available logement was found
            printf("ID: %d | Type: %s | Superficie: %.2f | Quartier: %s | Distance: %.2f km | Loyer: %f \n",
                   try1->id, try1->type, try1->superficie, try1->quartier, try1->distance, try1->loyer);
        }
        try1 = try1->next;
    }

    if (!found) {
        printf("\nNo available logements of type %s were found.\n", type);
        return;  // Exit function if no matching logements found
    }

    printf("\nplease enter yes if you want to rent any of these places or no if not ");
    char choix[50];
    scanf(" %49s", choix);

    if (strcmp(choix, "yes") == 0) {
        printf("\nplease enter the ID of the logement you want to rent: ");
        int logement_id;
        scanf("%d", &logement_id);

        // Find the selected logement to mark as occupied later
        ptr1 selected_logement = logement_head;
        while (selected_logement != NULL) {
            if (selected_logement->id == logement_id) {
                break;  // Found the selected logement
            }
            selected_logement = selected_logement->next;
        }

        if (selected_logement == NULL) {
            printf("\nLogement ID not found!\n");
            return;
        }

        // Assign the selected logement ID to the new location
        new_location->id_logement = logement_id;

        printf("\nDo you want to add an existing locataire or a new one? (1 = existing, 0 = new): ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nEnter the ID of the locataire: ");
                int id;
                scanf("%d", &id);

                ptr2 try2 = locataire_head;
                while (try2 != NULL) {
                    if (try2->id == id) {
                        new_location->id_locataire = try2->id;

                        printf("\nEnter the start date (YYYY-MM-DD): ");
                        char d_debut[100];
                        scanf("%s", d_debut);
                        strcpy(new_location->date_debut, d_debut);

                        printf("\nEnter the end date (YYYY-MM-DD): ");
                        char d_fin[100];
                        scanf("%s", d_fin);
                        strcpy(new_location->date_fin, d_fin);

                        // Mark the logement as occupied
                        selected_logement->status = 0;

                        // Add the new location to the list
                        new_location->next = *head3;
                        *head3 = new_location;

                        printf("\nLocation added successfully!\n");
                        return;  // Exit function after adding location
                    }
                    try2 = try2->next;
                }
                printf("\nLocataire ID not found!\n");
                break;

            case 0:
                add_locataire(&locataire_head);
                new_location->id_locataire = locataire_head->id;

                printf("\nEnter the start date (YYYY-MM-DD): ");
                char d_debut2[100];
                scanf("%s", d_debut2);
                strcpy(new_location->date_debut, d_debut2);

                printf("\nEnter the end date (YYYY-MM-DD): ");
                char d_fin2[100];
                scanf("%s", d_fin2);
                strcpy(new_location->date_fin, d_fin2);

                // Mark the logement as occupied
                selected_logement->status = 0;

                // Add the new location to the list
                new_location->next = *head3;
                *head3 = new_location;

                printf("\nLocation added successfully!\n");
                break;
        }
    } else {
        printf("\nOperation cancelled.\n");
    }
}
void display_occupe(ptr3 head3 ){
         if (head3==NULL)
         {
            printf("\nno location are occupied\n");
         }
         printf("\n the list of the logement occupied is\n");
         while (head3!=NULL)
         {
            printf("Logement ID: %d | Locataire ID: %d | Start Date: %s | End Date: %s\n",
               head3->id_logement, head3->id_locataire, head3->date_debut, head3->date_fin);
               head3=head3->next;
         }

}

void display_free(ptr3 head3){
    char date[100];
       printf("please enter a date to check if any location are availble under it (format: YYYY-MM-DD)\n");
       scanf("\n%s",date);

       if (head3 == NULL) {
        printf("No available housing found before the given date.\n");
        return 0;
    }

    int found = 0;  // Pour v�rifier s'il y a des r�sultats

    while (head3 != NULL) {
        if (strcmp(head3->date_fin, date) < 0) {
            printf("Logement ID: %d | Locataire ID: %d | Start Date: %s | End Date: %s\n",
                   head3->id_logement, head3->id_locataire, head3->date_debut, head3->date_fin);
            found = 1;
        }
        head3 = head3->next;
    }

    if (!found) {
        printf("No available housing found before the given date.\n");
    }
}
 ptr3 display_locataire_superficie(ptr3 head3,ptr2 head2,ptr1 head1){
           printf("please enter the your logement type");// input of the type to create its list
           char type[10];
           int i=0;
           scanf("%s",type);
            // Find the index of the logement type
            for (int j = 0; j < 4; j++) {
            if (strcmp(logement_type[j].type, type) == 0) {
            i = j;
            break;
        }
        }

           ptr3 new_head=NULL;//the head of the list created
           while (head3!=NULL)//run through all the logement occupied
           {
             ptr1 temp = head1; // Use a temp pointer to traverse logements
               while (temp!=NULL)//now run throuh list of logement
               {
                if ((head3->id_logement == temp->id)&&(strcmp(temp->type,type)==0)&&(temp->superficie>logement_type[i].SM))//check they have the same type and they depasse the superficie moyenne
                {
                     ptr3 new_node;
                     allocate3(&new_node);//if so create a new node
                     ass_idlog(new_node,head3->id_logement);//assign its info
                     ass_idloc(new_node,head3->id_locataire);
                     ass_debut(new_node,head3->date_debut);
                     ass_fin(new_node,head3->date_fin);
                     new_node->next = new_head; // Insert at the beginning
                     new_head = new_node;
                }
                   temp=temp->next; //move to the next node
               }

              head3=head3->next;//move to the next node
           }
           return new_head;
}
void logement_proche(ptr1 head1, ptr1 proche_array[12]) {
    //ptr1 proche_array an array that we will store in the 12 appartements les plus proches
    ptr1 temp = head1;
    float max_distance = 0; // we will also keep track of the maximum distance in the array so that we will replace it later to get only the closest
    int i = 0;  // Start from index 0

    while (temp != NULL && i < 12) // to check all logements
    {
        proche_array[i] = temp;
        if (max_distance < temp->distance) {
            max_distance = temp->distance; // update the maximum distance to replace later
        }
        i++;
        temp = temp->next;  // Move to the next logement
    }

    // now we need to check the other logements starting from 13
    while (temp != NULL) {
        if (temp->distance < max_distance) {
            // if this current logement is closer, then we need to replace it with the farthest but first we need to look for the new farthest
            int max_index = 0; // the index that contains the max distance that we will replace later, we keep track of it so that we can update it

            for (int j = 1; j < 12; j++) { // Find the logement with max distance in the array so that we replace it
                if (proche_array[j]->distance > proche_array[max_index]->distance) {
                    max_index = j;
                }
            }

            // now we have the index of the logement that has the farthest distance, we replace it
            proche_array[max_index] = temp;

            // now we need to find the new max distance and update
            max_distance = 0;
            for (int j = 0; j < 12; j++) {
                if (proche_array[j]->distance > max_distance) {
                    max_distance = proche_array[j]->distance;
                }
            }
        }
        temp = temp->next;  // Move to the next logement
    }
}

ptr1 close_cheap(ptr1 head1,ptr1 proche_array[12]){
     logement_proche(head1, proche_array);  // Step 1: Get 12 closest logements
     float min_loyer = loyer_minimal(proche_array); // Step 2: Find min loyer
      ptr1 head_cheapclose=NULL;// Step 3: Initialize new list
      ptr1 new_node;
     for (int i = 0; i < 12; i++)
     {
        if (proche_array[i] != NULL && proche_array[i]->loyer <= min_loyer + 15000) {
            allocate1(&new_node);  // Allocate a new node
            // Assign logement info using machine abstraite functions
            ass_id1(new_node, proche_array[i]->id);
            ass_type(new_node, proche_array[i]->type);
            ass_superficie(new_node, proche_array[i]->superficie);
            ass_quartier(new_node, proche_array[i]->quartier);
            ass_distance(new_node, proche_array[i]->distance);
            ass_loyer(new_node);  // calculate the loyer
            // Insert at the beginning of the new list
            new_node->next = head_cheapclose;
            head_cheapclose = new_node;
        }
    }

    return head_cheapclose; // Return the final list
}
//************A function that creates a list depending on each type and organize them directly based on the price********** */
//firt we need a function that returns the loyer using only the ID of the logement
float find_loyer(int logement_id, ptr1 head1) {
    while (head1 != NULL) {
        if (head1->id == logement_id) {
            return head1->loyer; // Return the loyer of the logement with matching ID
        }
        head1 = head1->next; //if not move on to the next node
    }
}

ptr3 list_type (ptr3 head3, ptr1 head1, char type[10]) {
    ptr3 new_head = NULL;  // Head of sorted list
    ptr3 temp3 = head3;    // Traverse location list
    while (temp3 != NULL) {
        ptr1 temp1 = head1; // traverse through logemet list

        while (temp1 != NULL) {
            if ((strcmp(temp1->type, type) == 0) && temp1->id == temp3->id_logement) //if we have a matching type
            {
                ptr3 new_node;
                allocate3(&new_node); // Create a new node

                //assigment of the new node
                ass_idlog(new_node, temp3->id_logement);
                ass_idloc(new_node, temp3->id_locataire);
                ass_debut(new_node, temp3->date_debut);
                ass_fin(new_node, temp3->date_fin);

                // Get loyer for sorting and the to fusionne them
                float loyer_current = find_loyer(temp3->id_logement, head1);

                if (new_head == NULL || loyer_current < find_loyer(new_head->id_logement, head1)) //we will be inserting at the beggening if the loyer is smaller than the previous
                {
                    new_node->next = new_head;
                    new_head = new_node;
                }
                else
                {
                    //if the loyer is smaller than the one we had we will look for its right position to insert it
                    ptr3 current = new_head; //to traverse the new list so that we could get the position to insert
                    while ((current->next != NULL) && (loyer_current > find_loyer(current->next->id_logement, head1))) //as long as we have the loyer is bigger than the ones in the sorted list
                    {
                        current = current->next; //we will keep moving until we find the correct position (loyer of this node is smaller) then we exit while
                    }
                    //now we insert it at its correct position
                    new_node->next = current->next;
                    current->next = new_node;
                }
            }
            temp1 = temp1->next;
        }
        temp3 = temp3->next;
    }

   return new_head;
}
void generate_sorted_lists(ptr3 head3, ptr1 head1, ptr3* list_F2, ptr3* list_F3, ptr3* list_F4, ptr3* list_Studio) {
    *list_F2 = list_type(head3, head1, "F2");
    *list_F3 = list_type(head3, head1, "F3");
    *list_F4 = list_type(head3, head1, "F4");
    *list_Studio = list_type(head3, head1, "Studio");
}
void N_bytype(ptr3 head3,ptr1 head1){
       printf("please enter the year you want to check in the format (YYYY)");//to check the total number in that year
       char year[5];
       scanf("%4s",year);
       // we will kep track of the totzl number in an array of 1D that has 4 elements
       int track_type[4]={0,0,0,0};
       //we will loop through the location list
       ptr3 temp3 =head3;
       while (temp3!=NULL)
       {
          // we need first to check if its the same year
          if (strncmp(year,temp3->date_debut,4)==0)
          {
             // if we have the same year now we will acced the list of logement to the history of each type
             ptr1 temp1=head1;
             while (temp1!=NULL)
             {
                 if (temp1->id == temp3->id_logement) { // Only count matching logements
                 if (strcmp(temp1->type,"Studio")==0){track_type[0]++;}
                 if (strcmp(temp1->type,"F2")==0){track_type[1]++; }
                 if (strcmp(temp1->type,"F3")==0){track_type[2]++; }
                 if (strcmp(temp1->type,"F4")==0){track_type[3]++; }
                 break;// w dont recheck the ones that has been checked
             }
             temp1=temp1->next;
            }

          }
          temp3=temp3->next;
       }
        // Display results
       printf("\nTotal Locations in %s:\n", year);
       printf("Studio: %d\n", track_type[0]);
       printf("F2: %d\n", track_type[1]);
       printf("F3: %d\n", track_type[2]);
       printf("F4: %d\n", track_type[3]);
}
void N_loue(ptr3 head3){
     printf("please enter the year that you want to check the number of logement that has been rented at it");
     char year[5];
     scanf("%s",year);
     ptr3 temp3=head3;
     int cpt=0;
     while (temp3!=NULL)
     {
         if (strncmp(temp3->date_debut,year,4)==0)
         {
             cpt++;
         }
         temp3=temp3->next;
     }
     printf("the number of the logement hata has been rented at %s is %d",year,cpt);
}
// Function to Add a Quartier (or return if it exists)
quartier* add_quartier(quartier** head_quartier, char quartier_name[100]) {
    quartier* temp = *head_quartier;
    while (temp != NULL) {
        if (strcmp(temp->nom, quartier_name) == 0) {
            return temp; // Quartier already exists, return it
        }
        temp = temp->next;
    }

    // If not found, create a new quartier
    quartier* new_quartier = (quartier*)malloc(sizeof(quartier));
    strcpy(new_quartier->nom, quartier_name);
    new_quartier->count = 0;
    new_quartier->logements = NULL;
    new_quartier->next = *head_quartier;
    *head_quartier = new_quartier;  // Update head to new quartier

    return new_quartier;
}

// Function to Generate Quartier List Based on Rented Logements
quartier* generate_quartier_list(ptr3 head3, ptr1 head1) {
    char year[5];
    printf("Please enter the year you want to check in the format (YYYY): ");
    scanf("%s", year);

    quartier* head_quartier = NULL;

    ptr3 temp3 = head3;
    while (temp3 != NULL) {
        if (strncmp(year, temp3->date_debut, 4) == 0) {
            ptr1 temp1 = head1;
            while (temp1 != NULL) {
                if (temp1->id == temp3->id_logement) {
                    quartier* q = add_quartier(&head_quartier, temp1->quartier);
                    q->count++;

                    // Create a copy of logement before linking
                    ptr1 logement_copy = (ptr1)malloc(sizeof(logement));
                    *logement_copy = *temp1;
                    logement_copy->next = q->logements;
                    q->logements = logement_copy;
                    break;
                }
                temp1 = temp1->next;
            }
        }
        temp3 = temp3->next;
    }
    return head_quartier;
}

// Function to Display the Quartier List
void display_quartier_list(quartier* head_quartier) {
    if (head_quartier == NULL) {
        printf("\nNo rented logements found for the given year.\n");
        return;
    }

    printf("\nQuartier-wise List of Rented Logements:\n");
    quartier* temp_q = head_quartier;

    while (temp_q != NULL) {
        printf("\nQuartier: %s | Total Logements Rented: %d\n", temp_q->nom, temp_q->count);

        ptr1 temp_logement = temp_q->logements;
        while (temp_logement != NULL) {
            printf("ID: %d | Type: %s | Superficie: %.2f | Distance: %.2f km | Loyer: %.2f\n",
                   temp_logement->id, temp_logement->type, temp_logement->superficie,
                   temp_logement->distance, temp_logement->loyer);
            temp_logement = temp_logement->next;
        }

        temp_q = temp_q->next;
    }
}
ptr2 delete_locataire(ptr2 head2, ptr3 head3, ptr2 archive_headlocataire) {
    ptr2 temp2 = head2;
    ptr3 temp3 = head3;
    ptr2 prev = NULL;

    printf("Please enter the locataire ID to delete: "); // We will delete a locataire by ID
    int ID;
    scanf("%d", &ID);

    // Check if this locataire exists in the location list before deleting
    while (temp3 != NULL) {
        if (temp3->id_locataire == ID) {
            printf("You can't delete this locataire because they exist in the list of locations.\n");
            return archive_headlocataire; // No changes to the archive, return old head
        }
        temp3 = temp3->next;
    }

    // If the locataire does not exist in the location list, we proceed with deletion
    while (temp2 != NULL) {
        if (temp2->id == ID) {
            ptr2 new_node;
            allocate2(&new_node); // Create a node for the archive list

            // Assign the deleted locataire's data to the archive node
            ass_nom(new_node, temp2->nom);
            ass_prenom(new_node, temp2->prenom);
            ass_num(new_node, temp2->telephone);
            ass_id2(new_node,temp2->id);

            // Insert the deleted locataire at the beginning of the archive list
            new_node->next = archive_headlocataire;
            archive_headlocataire = new_node;

            if (prev == NULL) {
                // If the locataire being deleted is the head
                head2 = temp2->next; // Update the head of the original list
            } else {
                // If the locataire being deleted is in the middle or end of the list
                prev->next = temp2->next;
            }

            free(temp2); // Delete the locataire from the original list
            printf("Locataire deleted and moved to archive successfully.\n");
            return archive_headlocataire; // Return updated archive list head
        }
        prev = temp2;
        temp2 = temp2->next;
    }

    printf("Locataire ID not found!\n");
    return archive_headlocataire; // Return the archive list unchanged if not found
}
//delete a logement function
ptr1 delete_logement(ptr1 head1,ptr3 head3,ptr1 archive_headlogement ){
     ptr1 temp1=head1;
     ptr3 temp3=head3;
     ptr1 prev=NULL;
     printf("please enter the logement you want to delete");// We will delete a locataire by ID
     int ID;
     scanf("%d",&ID);
     //now we will check if this logement exist in the location list so that we dont delete it
     while (temp3!=NULL)
     {
         if (temp3->id_logement==ID)
         {
             printf("you can't delete this loemenet because it being rented(exists in the location list)");
             return archive_headlogement;
         }
         temp3=temp3->next;
     }
     //if this logement does not exist in the location list we will delete it
     while (temp1!=NULL)
     {
         if (temp1->id==ID)
         {
              ptr1 new_node;
              allocate1(&new_node);// Create a node for the archive list
              //now we assign this logement infos
              ass_distance(new_node,temp1->distance);
              ass_id1(new_node,temp1->id);
              ass_superficie(new_node,temp1->superficie);
              ass_quartier(new_node,temp1->quartier);
              ass_type(new_node,temp1->type);
              ass_loyer(new_node);
              // Insert the deleted locataire at the beginning of the archive list
               new_node->next = archive_headlogement;
              archive_headlogement = new_node;
              //now we will delete it from the list of logement
              if (prev==NULL)//if the node that has been deleted is the first node
              {
                 head1=head1->next;//we move the head pointer
              }
              //if not the node is in the middle of the list
              else{
               prev->next=temp1->next;

              }
              free(temp1);
          printf("this logement has been deleted ");
          return archive_headlogement;
         }
        prev=temp1;
       temp1=temp1->next;
     }
     printf("Locataire ID not found!\n");
    return archive_headlogement; // Return the archive list unchanged if not found
}
ptr3 delete_location(ptr3 *head3,ptr3 archive_headlocation){
    ptr3 temp3=*head3;//a pointer to traverse the list of locataion
    ptr3 prev=NULL;//pointer that point to the previos node
    printf("To delete a location you have to enter the ID of the logement and ID of locataire\n");
    printf("please enter the ID of the locataire");//get the ID of the locataire
    int IDlocataire;
    scanf("%d",&IDlocataire);
    printf("please enter the ID of the logemenet");//get the ID of the logement
    int IDlogement;
    scanf("%d",&IDlogement);
    while (temp3!=NULL)//traverse the list of location
    {
         if ((temp3->id_logement==IDlogement) && (temp3->id_locataire==IDlocataire))//if we found a location with the same ID logement and ID locataire
         {
               ptr3 new_node;
               allocate3(&new_node);
               ass_idlog(new_node,temp3->id_logement);
               ass_idloc(new_node,temp3->id_locataire);
               ass_debut(new_node,temp3->date_debut);
               ass_fin(new_node,temp3->date_fin);
               new_node->next = archive_headlocation; //insert the deleted node into the archive list
               archive_headlocation = new_node;
               if (prev==NULL)//if the node that has been deleted is the first node
               {
                 *head3=temp3->next;//we move the head pointer
               }
               else{
                   prev->next=temp3->next;//we link the previos with the next of the node that will be deleted
               }
               free(temp3);
              printf("the node has been deleted succefully");
              return archive_headlocation;
        }
          prev=temp3;
          temp3=temp3->next;
    }
    printf("the location is not found");
    return archive_headlocation;
}
// Function to delete all logements of a given type (e.g., "F2", "Studio")
// If the logement is rented (exists in the location list), we do not delete it
// Otherwise, we move it to the archive list before removing it from head1
ptr1 delete_logement_by_type(ptr1 *head1, ptr3 head3, ptr1 archive_headlogement) {
    char type[10]; // Variable to store the logement type the user wants to delete

    // Prompt the user to enter the type of logement they want to delete
    printf("Please enter the logement type you want to delete (F2, F3, F4, Studio): ");
    scanf("%s", type);

    ptr1 temp1 = *head1;  // Pointer to traverse the list of logements
    ptr1 prev = NULL;  // Pointer to track the previous logement while traversing
    int found = 0; // Flag to check if any logements of this type exist

    printf("\nChecking logements of type '%s':\n", type);

    while (temp1 != NULL) {
        // Check if this logement matches the type entered by the user
        if (strcmp(temp1->type, type) == 0) {
            found = 1; // Mark that at least one logement of this type exists
            int is_rented = 0;  // Flag to check if the logement is currently rented

            // Traverse head3 (location list) to check if this logement is currently rented
            ptr3 temp3 = head3;
            while (temp3 != NULL) {
                if (temp3->id_logement == temp1->id) {
                    is_rented = 1;
                    break;
                }
                temp3 = temp3->next;
            }

            // If the logement is rented, display a message and continue
            if (is_rented) {
                printf("Logement ID %d | Quartier: %s | Loyer: %.2f -  Cannot be deleted (Currently rented)\n",
                        temp1->id, temp1->quartier, temp1->loyer);
                prev = temp1;
                temp1 = temp1->next;
                continue;
            }

            // If the logement can be deleted, move it to the archive list
            printf(" Deleting logement ID %d (Type: %s, Quartier: %s)...\n", temp1->id, temp1->type, temp1->quartier);

            // Allocate memory for a new node in the archive list
            ptr1 new_node;
            allocate1(&new_node);

            // Copy logement details to the archive list
            new_node->id = temp1->id; // Fix: Copy the ID
            strcpy(new_node->type, temp1->type); // Fix: Copy the type
            new_node->superficie = temp1->superficie; // Fix: Copy the superficie
            strcpy(new_node->quartier, temp1->quartier); // Fix: Copy the quartier
            new_node->distance = temp1->distance; // Fix: Copy the distance
            new_node->loyer = temp1->loyer; // Fix: Copy the loyer

            // Insert into the archive list
            new_node->next = archive_headlogement;
            archive_headlogement = new_node;

            // Debug message: Check if it's being moved
            printf(" Logement ID %d moved to archive.\n", new_node->id);

            // Now remove the logement from head1
            if (prev == NULL) {
                // If the logement to delete is the head of the list
                *head1 = temp1->next;
            } else {
                prev->next = temp1->next;
            }

            // Free memory correctly
            ptr1 to_free = temp1;  // Store node to free
            temp1 = temp1->next;  // Move forward before freeing
            free(to_free);  // Now free safely
        } else {
            prev = temp1;
            temp1 = temp1->next;
        }
    }

    // If no logements of the given type were found
    if (!found) {
        printf("No logements of type '%s' found.\n", type);
    } else {
        printf(" All deletable logements of type '%s' were moved to the archive.\n", type);
    }

    return archive_headlogement;
}

