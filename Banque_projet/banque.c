#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIENTS 100
#define MAX_NAME_LENGTH 50
#define FILENAME "clients.txt"
#define contenuNAME "contenu.txt"
    // ------------------------  typdef pour clients -----------------------
typedef struct Client {
    char name[MAX_NAME_LENGTH];
    int account_number;
    char last_transaction_type; 
    float old_balance;
    float new_balance;
}Client;

    // ------------------------ Les fonction principale -----------------------
void saveClientsToFile();
void loadClientsFromFile();
void addClient();
void displayClient();
void retrait();
void depot();
void soldeNegatif();
void displayClientall();
void virement();



Client clients[MAX_CLIENTS];
int num_clients = 0;





int main(void){
    loadClientsFromFile();
    // ------------------------ Les options (MENU) -----------------------
    int choix;
    while(1){
        printf("----------------------------------------------------\n");
        printf("----------- BIENVENUE CHEZ BANQUE BNP --------------\n");
        printf("----------------------------------------------------\n");
        printf("\n");
        printf("1. Ajouter de nouveaux clients \n");
        printf("2. Chercher un compte d'un client \n");
        printf("3. Dêpot \n");
        printf("4. Retrait \n");
        printf("5. Virement \n");
        printf("6. Voir les client ayant un solde négatif\n");
        printf("7. Afficher tous les clients\n");
        printf("8. Quitter\n");
        printf("\n");
        printf("----------------------------------------------------\n");

        printf("Votre choix : ");
        scanf("%d", &choix);
        printf("\n");
        switch (choix)
        {
        case 1 :
        addClient();
        break;
        case 2 : 
        displayClient();
        break;
        case 3 : 
        depot();
        break;
        case 4 : 
        retrait();
        break;
        case 5 : 
        virement();
        break;
        case 6 : 
        soldeNegatif();
        break;
        case 7 : 
        displayClientall();
        break;
        case 8 : 
        printf("Au-revoir. Vous êtes déconnecté");
        exit(0);
        break;
        default:
        printf("----------------------------------------------------- \n");
        printf("Choix invalide \n");
        printf("----------------------------------------------------- \n");
        printf("\n");

        }
    }
    return 0;
}







//---------------- Mise a jour les donnés direct sur le fichier clients.txt ----------------------------

void saveClientsToFile() {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Fichier non trouve\n");
        return;
    }
    for (int i = 0; i < num_clients; i++) {
        fprintf(file, "%s\t\t %d\t\t %c\t\t %.2f\t\t %.2f\n",
        clients[i].name, clients[i].account_number,
        clients[i].last_transaction_type, 
        clients[i].old_balance,
        clients[i].new_balance);
    }
    fclose(file);
}



void loadClientsFromFile() {
    FILE *file = fopen(FILENAME, "r");
    if (file == NULL) {
        printf("Fichier non trouve\n");
        return;
    }
    while (fscanf(file, "%s %d %c %f %f", 
    clients[num_clients].name, 
    &clients[num_clients].account_number,
    &clients[num_clients].last_transaction_type,
    &clients[num_clients].old_balance,
    &clients[num_clients].new_balance) != EOF) {
    num_clients++;
    }
    fclose(file);
}









//---------------- Ajouter des nouveau clients ----------------------------



void addClient() {
    FILE *cfile = fopen(contenuNAME, "a");
    int nombre_clients;
    if (cfile == NULL) {
        printf("Fichier non trouve\n");
        return;
    }
        printf("Combien de clients vous voulez ajouter ? :");
        scanf("%d",&nombre_clients);
        for (int i = 0; i < nombre_clients; i++){
        printf("---- CLIENTS %d ----- \n",i +1);
        printf("Entrez nom du client : ");
        scanf("%s", clients[num_clients].name);
        printf("Entrez le Numero de compte : ");
        scanf("%d", &clients[num_clients].account_number);
        clients[num_clients].old_balance = 0.0;
        clients[num_clients].new_balance = 0.0;
        num_clients++;
        printf("Vous avez ajouter %d cliets.\n",nombre_clients);
        saveClientsToFile();
        fprintf(cfile, "Vous avez ajouter un nouveau client : %s \n", clients[num_clients - 1].name);
        fclose(cfile);
        }

}




//---------------- Chercher les information des clients par nom ----------------------------

void displayClient() {
    char name[MAX_NAME_LENGTH];
    printf("Entrez le nom du client: ");
    scanf("%s", name);
    printf("----------------------------- Client trouvé ----------------------------------\n");
    printf("\n");
    printf("Nom\t\t N°compte \tTrasaction \tAncien Solde \tNouveau Solde\n");
    printf("------------------------------------------------------------------------------\n");
    int found = 0;
    for (int i = 0; i < num_clients; i++) {
        if (strcmp(clients[i].name, name) == 0) {
            printf("%s\t\t %d\t\t %c\t\t %.2f\t\t %.2f\n",
            clients[i].name,
            clients[i].account_number,
            clients[i].last_transaction_type,
            clients[i].old_balance,
            clients[i].new_balance);
            printf("------------------------------------------------------------------------------\n");
            printf("\n");
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Client non trouvee.\n");
    }
}





//---------------- Faire un Retrait----------------------------
void retrait() {
    FILE *cfile = fopen(contenuNAME, "a");
    if (cfile == NULL) {
        printf("Fichier non trouve\n");
        return;
    }
    char name[MAX_NAME_LENGTH];
    float amount;
    printf("Entrez le nom du client: ");
    scanf("%s", name);
    printf("Entrez le montant du retrait: ");
    scanf("%f", &amount);
    int found = 0;
    for (int i = 0; i < num_clients; i++) {
        if (strcmp(clients[i].name, name) == 0) {
            if (clients[i].new_balance - amount >= -300) {
                clients[i].last_transaction_type = 'R';
                clients[i].old_balance = clients[i].new_balance;
                clients[i].new_balance -= amount;
                printf("----------------------------------- \n");
                printf("Retrait réussi : %.2f euro. \n", amount);
                printf("-----------------------------------\n");
                printf("\n");
                saveClientsToFile();
                fprintf(cfile, "%s : retrait un montant de %.2f\n", name, amount);
            } else {
                printf("----------------------------------------------------------------- \n");
                printf("Solde insuffisant. Vous ne pouvez pas depasser -300 euros. \n");
                printf("----------------------------------------------------------------- \n");
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Client non trouve.\n");
    }
    fclose(cfile);
}






//-------------------------- Faire un Dêpot ----------------------------

void depot() {
    FILE *cfile = fopen(contenuNAME, "a");
    if (cfile == NULL) {
        printf("Fichier non trouve\n");
        return;
    }
    char name[MAX_NAME_LENGTH];
    float amount;
    printf("Entrez le nom du client: ");
    scanf("%s", name);
    printf("Entrez le montant de dêpot : ");
    scanf("%f", &amount);
    int found = 0;
    for (int i = 0; i < num_clients; i++) {
        if (strcmp(clients[i].name, name) == 0) {
            clients[i].last_transaction_type = 'D';
            clients[i].old_balance = clients[i].new_balance;
            clients[i].new_balance += amount;
            printf("----------------------------------- \n");
            printf("Dêpot réussi : %.2f euro. \n", amount);
            printf("-----------------------------------\n");
            printf("\n");
            saveClientsToFile();
            fprintf(cfile, "%s : Dêpot un montant de %.2f\n", name, amount);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Client nan trouve.\n");
    }
    fclose(cfile);
}







//---------------- Negatif Solde ----------------------------
void soldeNegatif() {
    int found = 0;
    printf("----------------------- Clients avec Solde Negatif ---------------------------\n");
    printf("\n");
    printf("Nom\t\t N°compte \tTrasaction \tAncien Solde \tNouveau Solde\n");
    printf("------------------------------------------------------------------------------\n");
    for (int i = 0; i < num_clients; i++) {
        if (clients[i].new_balance < 0) {
            printf("%s\t\t %d\t\t %c\t\t %.2f\t\t %.2f\n",
            clients[i].name,
            clients[i].account_number,
            clients[i].last_transaction_type,
            clients[i].old_balance,
            clients[i].new_balance);
            printf("------------------------------------------------------------------------------\n");
            printf("\n");
            found = 1;
        }
    }
    if (!found) {
        printf("Aucune client avec un solde negatif.\n");
    }
}






//---------------- Afficher tous les information des clients ----------------------------

void displayClientall() {
    int found = 0;
            printf("---------------------------- Tous les Clients --------------------------------\n");
            printf("\n");
            printf("Nom\t\t N°compte \tTrasaction \tAncien Solde \tNouveau Solde\n");
            printf("------------------------------------------------------------------------------\n");
    for (int i = 0; i < num_clients; i++) {
            printf("%s\t\t %d\t\t %c\t\t %.2f\t\t %.2f\n",
            clients[i].name,
            clients[i].account_number,
            clients[i].last_transaction_type,
            clients[i].old_balance,
            clients[i].new_balance);
            printf("------------------------------------------------------------------------------\n");
            found = 1;
    }
    printf("\n");
}






//---------------- Faire un Virement  ----------------------------

void virement() {
    char e_nom[MAX_NAME_LENGTH];
    char r_nom[MAX_NAME_LENGTH];
    float montant;

    printf("Entrez le nom de l'expéditeur: ");
    scanf("%s", e_nom);
    printf("Entrez le nom du destinataire: ");
    scanf("%s", r_nom);
    printf("Saisir le montant : ");
    scanf("%f", &montant);

    int e_trouve = 0;
    int r_trouve = 0;

    for (int i = 0; i < num_clients; i++) {
        if (strcmp(clients[i].name, e_nom) == 0) {
            e_trouve = 1;


            if (clients[i].new_balance >= montant - 300) {
                for (int j = 0; j < num_clients; j++) {
                    if (strcmp(clients[j].name, r_nom) == 0) {
                        r_trouve = 1;
                        clients[i].last_transaction_type = 'V';
                        clients[i].old_balance = clients[i].new_balance;
                        clients[j].old_balance = clients[j].new_balance;
                        clients[i].new_balance -= montant;
                        clients[j].new_balance += montant;

                        printf("------------------------------------------------------------ \n");
                        printf("Virement reussi d'un montant de %.2f euros.\n", montant);
                        printf("------------------------------------------------------------ \n");
                        saveClientsToFile();
                        printf("\n");
                        break;
                    }
                }

                if (!r_trouve) {
                    printf("Destinataire non trouvé.\n");
                }


            } else {
                printf("\n");
                printf("----------------------------------------------------------------- \n");
                printf("Solde insuffisant. Vous ne pouvez pas depasser -300 euros. \n");
                printf("----------------------------------------------------------------- \n");
                printf("\n");

            }
            break;
        }
    }
    if (!e_trouve) {
        printf("Expedeateur non trouvé.\n");
    }
}










