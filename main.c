#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct node
{
    float cost;                 //Transaction linked list
    char item[100];
    struct node *next;

}trans;

typedef struct person
{
    char name[100];            //User struct will serve as a head node for transactions made by that user
    float available_money;
    trans* trans_history;

}user;



user* open_user(char name[]){               //Load user info from text file
    
    
    FILE* current_user = fopen(name, "r");          
    user* u = malloc(sizeof(user));         //Make user struct and assign the respective values
    
    fscanf(current_user, "%f", &u -> available_money);
    strcpy(u -> name, name);
    u -> trans_history = NULL;

    trans* prev_transaction = NULL;         

    while(1){

        trans* transaction = malloc(sizeof(trans));
        if(fscanf(current_user, "%s %f", transaction->item, &transaction->cost) != 2){
            free(transaction);          //End condition
            break;
        }
        if (u -> trans_history == NULL){        //Initial condition
            u -> trans_history = transaction;
            transaction -> next = NULL;
            prev_transaction = transaction;
            continue;
        }
        prev_transaction->next = transaction;       //Link the nodes
        transaction->next = NULL;
        prev_transaction = transaction;
        
    }fclose(current_user);
    return u;

}



trans* transaction(char item[], float cost){        //Allocate memory for a new transaction node
    trans* new_trans = malloc(sizeof(trans));
    strcpy(new_trans->item, item);
    new_trans -> cost = cost;
    new_trans -> next = NULL;
    return new_trans;
}

user* add(user* u, trans* new_trans){       //Link a transaction node
    if (u -> trans_history == NULL){        //No history case
        u -> trans_history = new_trans;
        return u;
    }
    trans* temp = u -> trans_history;
    while(temp -> next != NULL){
        temp = temp -> next;
    }
    temp -> next = new_trans;
    return u;
}

void print_history(user* u){        
    printf("\nAvailible money = %f\n", u->available_money);
    trans* temp = u->trans_history;             //Access history from user struct
    while(temp != NULL){
        printf("%s %f\n", temp->item, temp -> cost);
        temp = temp->next;
    }
}

void free_memory(user* u){
    
    trans* temp = u -> trans_history;
    trans* temp2;
    while(temp != NULL){
        temp2 = temp -> next;
        free(temp);
        temp = temp2;
    }
    free(u);
}

void create_user()
{
    char temp[100], all_user_read[100]; // temp-> Name scanned , all_user_read -> text from all_users_ptr
    printf("Enter a username (No Spaces): ");
    scanf("%s", temp);

    FILE *all_users_ptr = fopen("all_users.txt", "a"); // in case file doesnt exist
    fclose(all_users_ptr);
    
    all_users_ptr = fopen("all_users.txt", "r");            // all_users.txt -> file containing all user names
    while (fscanf(all_users_ptr, "%s", all_user_read) == 1) // till there are names left in the file
    {
        if (strcmp(temp, all_user_read) == 0)
        { // if temp scanned exists in all_users.txt then print
            printf("User already exists\n");
            return;
        }
    }

    fclose(all_users_ptr);


    float money;

    printf("Enter availible money: ");
    scanf("%f", &money);

    FILE *user_file = fopen(temp, "w"); // create new file
    fprintf(user_file, "%f\n", money);

    all_users_ptr = fopen("all_users.txt", "a"); // store user name in all users
    fprintf(all_users_ptr, "%s\n", temp);

    fclose(user_file);
    fclose(all_users_ptr);
}

void delete_user()
{
    FILE *all_users_ptr = fopen("all_users.txt", "a"); // in case file doesnt exist
    fclose(all_users_ptr);
    all_users_ptr = fopen("all_users.txt", "r"); // read from all_users.txt
    char all_user_read[100];
    if (fscanf(all_users_ptr, "%s", all_user_read) != 1)
    {
        printf("Please create a user first\n"); // file empty condition
        fclose(all_users_ptr);
        return;
    }
    fclose(all_users_ptr);
    all_users_ptr = fopen("all_users.txt", "r"); // start reading from top again

    while (1)
    {
        if (fscanf(all_users_ptr, "%s", all_user_read) != 1) // print all users until none left in file to scan
            break;
        printf("\n- %s", all_user_read);
    }
    printf("\n");

    fclose(all_users_ptr);

    char user_to_delete[100];
    printf("Which user would you like to delete: ");        
    scanf("%s", user_to_delete);
    all_users_ptr = fopen("all_users.txt", "r");
    while (fscanf(all_users_ptr, "%s", all_user_read) == 1)
    {
        if (strcmp(user_to_delete, all_user_read) == 0)
        { // user found in all_users.txt
            fclose(all_users_ptr);
            all_users_ptr = fopen("all_users.txt", "r");
            FILE *temp = fopen("temp.txt", "w");
            char word_to_copy[100];
            while (fscanf(all_users_ptr, "%s", word_to_copy) == 1)
            { // copy the remaining names to a temp file
                if (strcmp(word_to_copy, user_to_delete) == 0)
                    continue; // leave the user to delete
                fprintf(temp, "%s\n", word_to_copy);
            }
            fclose(temp);
            fclose(all_users_ptr);
            remove("all_users.txt");                //Delete all_users and rename temp
            rename("temp.txt", "all_users.txt");
            remove(all_user_read);
            printf("\n%s deleted\n", user_to_delete);
            return;
        }
    }
    printf("\nEnter a valid user!\n");
    fclose(all_users_ptr);
}

void update(char user_to_update[]){
    
    char choice;
    float cost;
    char item[100];

    user* u = open_user(user_to_update);        //u contains the user to be operated on

    while(1){
        printf("\nWould you like to: \nMake a New Transaction[n]\nPrint Transaction History[p]\nExit[e]\n");
        scanf(" %c", &choice);
        if (choice == 'n'){
            printf("\nEnter item name: ");
            scanf("%s", item);
            printf("Enter money spent(-)/recieved(+): ");
            scanf("%f", &cost);
            if (cost < 0 && -cost > u -> available_money){           //Greater cost than money
                printf("Not enough money!\n");
                continue;
            }
            trans* new_trans = transaction(item, cost);     //Create a new transaction node
            u = add(u, new_trans);

            FILE* current_user = fopen(user_to_update, "a");
            fprintf(current_user, "%s %f\n", item, cost);       //Save transaction to file
            fclose(current_user);

            u -> available_money = u->available_money + cost;       //Update money locally
            

        }else if(choice == 'p'){
            print_history(u);
        
        }else if(choice == 'e'){            //Update money in list then exitthe loop
            FILE* current_user = fopen(user_to_update, "r");
            FILE* temp = fopen("temp.txt", "w");
            float first_line;

            fscanf(current_user, "%f", &first_line);
            fprintf(temp, "%f\n",u -> available_money);
            char word_to_copy[100];
            float amount_to_copy;
            while(fscanf(current_user, "%s %f", word_to_copy, &amount_to_copy) == 2){
                fprintf(temp, "%s %f\n", word_to_copy, amount_to_copy);
            }

            fclose(current_user);
            fclose(temp);
            remove(user_to_update);
            rename("temp.txt", user_to_update);

            free_memory(u);

            break;
        }
        else{
            printf("Invalid Choice\n");
        }
    }
    return;

}

void check()
{
    FILE *all_users_ptr = fopen("all_users.txt", "r"); // read from all_users.txt
    char all_user_read[100];
    if (fscanf(all_users_ptr, "%s", all_user_read) != 1)
    {
        printf("Please create a user first\n"); // file empty condition
        fclose(all_users_ptr);
        return;
    }

    fclose(all_users_ptr);
    all_users_ptr = fopen("all_users.txt", "r");

    while (1)
    {
        if (fscanf(all_users_ptr, "%s", all_user_read) != 1) // print all users until none left in file to scan
            break;
        printf("\n- %s", all_user_read);
    }
    printf("\n");
    fclose(all_users_ptr);

    char user_to_update[100];
    printf("\nWhich user would you like to update: ");
    scanf("%s", user_to_update);

    all_users_ptr = fopen("all_users.txt", "r");

    while (fscanf(all_users_ptr, "%s", all_user_read) == 1)
    {
        if (strcmp(user_to_update, all_user_read) == 0){
            fclose(all_users_ptr);
            update(user_to_update);
            return;
        }

    }
    fclose(all_users_ptr);
    printf("\nEnter a valid user!\n");
}

int main()
{
    printf("\n==================================\n");
    printf("PERSONAL FINANCE MANAGEMENT SYSTEM\n");
    printf("==================================\n");
    char choice;
    while (1)
    {
        printf("\nWould you like to:\n\nCREATE [c]\nDELETE [d]\nUPDATE [u]\nEXIT [e]\n");
        scanf(" %c", &choice);
        if (choice == 'c')
        {
            create_user();
        }
        else if (choice == 'd')
        {
            delete_user();
        }
        else if (choice == 'u')
        {
            check();
        }
        else if (choice == 'e')
        {
            break;
        }
        else
        {
            printf("Invalid choice\n");
        }
    }
    return 0;
}