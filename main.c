
#include "LOG_LLC_BIBLIO.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_ENTER 13
#define KEY_ESC 27
#define MAX_OPTIONS 10

int main() {
    ptr1 try1;
    try1 = create_list1();
    ptr2 try2;
    create_fichier_locataire("fichierlocataire.txt");
    try2 = create_list2();
    create_fichier_location("fichier_location.txt");
    ptr3 try3;
    try3 = creat_list3();
    ptr3 result_list;
    ptr1 result_list2;
    ptr1 closecheap[12];
    ptr2 deleted_locataire;
    ptr2 archive_locataire = NULL;
    ptr1 archive_logement = NULL;
    ptr3 archive_location = NULL;
    ptr2 deleted;
  welcome();
    // Generate sorted lists for each logement type
    ptr3 list_F2, list_F3, list_F4, list_Studio;
    generate_sorted_lists(try3, try1, &list_F2, &list_F3, &list_F4, &list_Studio);
    // Declare quartier list
    quartier* head_quartier = NULL;

    int choix;
 char attente;
    do {
clearScreen();
    displayMenu();

    scanf("%d", &choix);
    while ((attente = getchar()) != '\n' && attente != EOF);
    switch (choix) {

        case 1:
            add_logement(&try1);
            display_logements(try1);
            break;

        case 2:
            add_locataire(&try2);
            display_locataires(try2);
            break;

        case 3:
            add_location(&try3, try1, try2);
            display_locations(try3);
            break;


        case 4:
            archive_logement = delete_logement(try1, try3, archive_logement);
            display_logements(try1);
            printf("\nArchived Logement:\n");
            display_logements(archive_logement);
            break;

        case 5:
            archive_location = delete_location(&try3, archive_location);
            display_locations(try3);
            printf("\nArchived Locations:\n");
            display_locations(archive_location);
            break;

        case 6:
            archive_locataire = delete_locataire(try2, try3, archive_locataire);
            display_locataires(try2);
            printf("\nArchived Locataires:\n");
            display_locataires(archive_locataire);
            break;

        case 7:
            archive_logement = delete_logement_by_type(&try1, try3, archive_logement);
            display_logements(try1);
            printf("\nArchived Logements by Type:\n");
            display_logements(archive_logement);
            break;


        case 8:
            printf("Which type of logement do you want to display? (F2, F3, F4, Studio): ");
            char type[10];
            scanf("%s", type);

            ptr3 selected_list = NULL;
            if (strcmp(type, "F2") == 0) {
                selected_list = list_F2;
            } else if (strcmp(type, "F3") == 0) {
                selected_list = list_F3;
            } else if (strcmp(type, "F4") == 0) {
                selected_list = list_F4;
            } else if (strcmp(type, "Studio") == 0) {
                selected_list = list_Studio;
            } else {
                printf("Invalid type entered!\n");
                break;
            }

            if (selected_list == NULL) {
                printf("\nNo logements found for type: %s\n", type);
                break;
            }

            printf("\nLogements sorted by price for type: %s\n", type);
            display_locations(selected_list);
            break;

        case 9:
            display_occupe(try3);
            break;

        case 10:
            display_free(try3);
            break;

        case 11:
            result_list = display_locataire_superficie(try3, try2, try1);
            printf("\nOccupied logements surpassing the average surface area:\n");
            display_locations(result_list);
            break;

        case 12:
            result_list2 = close_cheap(try1, closecheap);
            if (result_list2 == NULL) {
                printf("\nNo logements found that are both close and cheap.\n");
                break;
            }
            printf("\n Logements Proches et Abordables \n");
            display_logements(result_list2);
            break;

        case 13:
            N_bytype(try3, try1);
            break;

        case 14:
            N_loue(try3);
            break;

        case 15:
            head_quartier = generate_quartier_list(try3, try1);
            display_quartier_list(head_quartier);
            break;

        default:
            printf("Invalid choice!\n");
            break;}
            if (choix != 3) {
        bg_yellow();
            printf("\n Appuyez sur Entree pour revenir au menu...\n");

              while ((attente = getchar()) != '\n' && attente != EOF);
            getchar();  // Attend que l'utilisateur appuie sur une touche
            white();
        }
    }while (choix != 16);

    return 0;

}


