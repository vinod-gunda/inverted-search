/*
NAME : GUNDA VINOD

DATE OF START: 01/12/2025
DATE OF COMPLETE: 05/12/2025

PROJECT NAME : INVERTED SEARCH.

*/

#include "header.h"

int main(int argc,char *argv[])
{
    struct input_list *ip_head = NULL;
    // Validating the inputs given in command line arguments.
    if(validate_inputs(argc,argv,&ip_head)== SUCCESS)
    {
        if(ip_head == NULL)
        {
            printf(RED"ERROR: There is no valid files to perform operations\n");
            printf("Please enter valid files\n"RESET);
            return 1;
        }
        printf(GREEN"Inputs Validated Successfully\n"RESET);
    }
    
    hash hash_t[28];
    // Initilizing the Hash Table Values.
    initilize_hash_table(hash_t);
    // initilizing the variables.
    int choice = 0;
    int create = 0,update = 0;
    do
    {
        choice = 0;
        printf(CYAN"========================================================\n");
        printf("              INVERTED SEARCH - MAIN MENU\n");
        printf("========================================================\n");
        printf(" 1️⃣  CREATE DATABASE\n");
        printf(" 2️⃣  DISPLAY DATABASE\n");
        printf(" 3️⃣  SEARCH DATABASE\n");
        printf(" 4️⃣  UPDATE DATABASE\n");
        printf(" 5️⃣  SAVE DATABASE\n");
        printf(" 6️⃣  EXIT DATABASE\n"RESET);
        printf("Enter the Choice:");
        __fpurge(stdin);
        scanf(" %d",&choice);
        switch(choice)
        {
            case 1:
            {
                if(create == 1 && update == 1)
                {
                    printf(MAGENTA"----------------------------------------------------\n");
                    printf("            DATABASE CREATED ALREADY\n");
                    printf("----------------------------------------------------\n"RESET);
                    break;
                }
                // Calling the create database function.
                create_database(hash_t,&ip_head);
                // updating the values of create and update.
                create = 1,update =1;
                printf(MAGENTA"----------------------------------------------------\n");
                printf("              STARTED CREATING DATABASE\n");
                printf("----------------------------------------------------\n"RESET);
                printf(GREEN"Creating.....🔄️🔄️\nCreated.....✅✅\n"RESET);
                printf(MAGENTA"----------------------------------------------------\n");
                printf("            DATABASE CREATED SUCCESSFULLY\n");
                printf("----------------------------------------------------\n"RESET);
                break;
            }
            case 2:
            {
                // Checking condition weather hash table created or not 
                if(create == 0 && update == 0)
                {
                    printf(MAGENTA"----------------------------------------------------\n");
                    printf("            DATABASE NOT YET CREATED\n");
                    printf("----------------------------------------------------\n"RESET);
                    break;
                }
                printf(MAGENTA"              ----------------------------------------------------\n");
                printf("                                  DISPLAYING DATABASE\n");
                printf("              ----------------------------------------------------\n"RESET);
                // Calling the Display Function.
                print_database(hash_t);
                break;
            }
            case 3:
            {
                // Checking condition weather hash table created or not 
                if(create == 0 && update == 0)
                {
                    printf(MAGENTA"----------------------------------------------------\n");
                    printf("            DATABASE NOT YET CREATED\n");
                    printf("----------------------------------------------------\n"RESET);
                    break;
                }
                printf(MAGENTA"----------------------------------------------------\n");
                printf("              SEARCH WORD IN DATABASE\n");
                printf("----------------------------------------------------\n"RESET);
                // Calling the Search database function.
                search_database(hash_t);
                printf(MAGENTA"----------------------------------------------------\n");
                printf("              SEARCH OPREATION COMPLETED\n");
                printf("----------------------------------------------------\n"RESET);
                break;
            }
            case 4:
            {
                // Checking condition weather hash table created or not 
                if(create == 1 || update == 1)
                {
                    printf(MAGENTA"----------------------------------------------------\n");
                    printf("            DATABASE CREATED ALREADY\n");
                    printf("----------------------------------------------------\n"RESET);
                    break;
                }
                // calling update data base function.
                // checking weather the data base updated or not.
                if(update_database(hash_t,&ip_head) == FAILURE)
                {
                    printf(MAGENTA"----------------------------------------------------\n");
                    printf("              🚫 SAVING DATABASE FAILED 🚫\n");
                    printf("----------------------------------------------------\n"RESET);
                }
                else
                {
                    printf(MAGENTA"----------------------------------------------------\n");
                    printf("            DATABASE UPDATED SUCCESSFULLY\n");
                    printf("----------------------------------------------------\n"RESET);  
                    update = 1;
                }
                break;
            }
            case 5:
            {
                // Checking condition weather hash table created or not 
                if(create == 0 && update == 0)
                {
                    printf(MAGENTA"----------------------------------------------------\n");
                    printf("            DATABASE NOT YET CREATED\n");
                    printf("----------------------------------------------------\n"RESET);
                    break;
                }
                // Calling the Save Data base Function.
                save_database(hash_t);
                break;
            }
            default:
            {
                printf("Invalid choice.\n");
                break;
            }
        }
    } while (choice != 6);   // Ckecking condition for Exiting the loop.
}