#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>  // Pour usleep
#include <conio.h>   // Pour getch (Windows)


// Fonctions pour les couleurs
void Cyan() {
    printf("\033[1;36m");
}

void Red() {
    printf("\033[1;31m");
}

void Reset() {
    printf("\033[0m");
}

// Effacer l'écran
void Clear_Screen() {
    system("cls||clear");
}

// Fonction pour animer le texte
void Animate_str(const char *str, int delay) {
    while (*str) {
        putchar(*str++);
        fflush(stdout);
        usleep(delay);  // Délai entre chaque caractère
    }
}
// Fonction pour déplacer le curseur vers le haut
void Go_up(int times) {
    for (int i = 0; i < times; i++) {
        printf("\033[A");  // Déplacer le curseur vers le haut
    }
}
// Fonction pour afficher le menu avec ou sans animation
void Display_Menu(bool animate) {
    Clear_Screen();
    printf("\t\t\t\t\t ");
    Cyan();

    if (animate) {
        Animate_str("=== MENU ===", 100000);  // Animation du titre
    } else {
        printf("=== MENU ===");  // Affichage statique
    }

    printf("\n\n\n");
    printf("\t__________________________________________________________________________________________________\n");

    for (int i = 1; i <= 8; i++) {
        printf("\t|                                                                                                |\n");
    }

    printf("\t|________________________________________________________________________________________________|\n");

    Reset();

    // Animation ou affichage statique des options du menu
    Go_up(11);  // Remonter le curseur pour placer les options au bon endroit
    printf("\n\t\t ");
    Red();

    if (animate) {
        Animate_str("1 --- Create a Polynomial", 100000);  // Animation de l'option 1
        printf("\n\t\t ");
        Animate_str("2 --- Calculate the polynomial at a given point x.", 100000);  // Animation de l'option 2
        printf("\n\t\t ");
        Animate_str("3 --- Derivative of a polynomial.", 100000);  // Animation de l'option 3
        printf("\n\t\t ");
        Animate_str("4 --- Sum of two polynomials.", 100000);  // Animation de l'option 4
        printf("\n\t\t ");
        Animate_str("5 --- Product of two polynomials.", 100000);  // Animation de l'option 5
        printf("\n\t\t ");
        Animate_str("6 --- Quit", 100000);  // Animation de l'option 6
    } else {
        printf("1 --- Create a Polynomial\n");
        printf("\t\t ");
        printf("2 --- Calculate the polynomial at a given point x.\n");
        printf("\t\t ");
        printf("3 --- Derivative of a polynomial.\n");
        printf("\t\t ");
        printf("4 --- Sum of two polynomials.\n");
        printf("\t\t ");
        printf("5 --- Product of two polynomials.\n");
        printf("\t\t ");
        printf("6 --- Quit\n");
    }

    Reset();
    printf("\n\n\n\n");
}



// Fonction principale
int main() {
    int choix;
    bool first_display = true;  // Flag pour vérifier si c'est la première fois que le menu est affiché

    do {
        // Afficher le menu avec ou sans animation
        Display_Menu(first_display);
        first_display = false;  // Désactiver l'animation après la première affichage

        // Demander à l'utilisateur de faire un choix
        printf("Entrez votre choix (1-6): ");
        scanf("%d", &choix);

        // Traiter le choix de l'utilisateur
        switch (choix) {
            case 1:
                printf("Vous avez choisi : Créer un polynôme\n");
                break;
            case 2:
                printf("Vous avez choisi : Calculer le polynôme à un point donné\n");
                break;
            case 3:
                printf("Vous avez choisi : Dérivée d'un polynôme\n");
                break;
            case 4:
                printf("Vous avez choisi : Somme de deux polynômes\n");
                break;
            case 5:
                printf("Vous avez choisi : Produit de deux polynômes\n");
                break;
            case 6:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
        }

        // Pause pour permettre à l'utilisateur de voir le résultat avant de revenir au menu
        printf("Appuyez sur une touche pour continuer...");
        getch();
    } while (choix != 6);

    return 0;
}
