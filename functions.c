#include "header.h"

// Validating the inputs given in command line arguments.
int validate_inputs(int argc,char *argv[],ip_list **ip_head)
{
    // checking command line arguments passed or not.
    if(argc < 2)
    {
        printf(RED"    ===== ERROR =====    \n");
        printf("Please enter the File names.\n"RESET);
    }
    int i;
    // Running Loop up to the NULL.
    for(i=1;argv[i] != NULL;i++)
    {
        char * ptr;
        // checking extention is .txt or not 
        if(ptr = strstr(argv[i],".txt") )
        {
            if(*(ptr+4)!='\0')
            {
                printf(RED"    ===== ERROR =====    \n");
                printf("Please enter the .txt Files\n"RESET);
                continue;
            }
        }
        else
        {
            printf(RED"    ===== ERROR =====    \n");
            printf("Please enter the .txt Files.\n"RESET);   
            continue;
        }
        // Ckecking file is present or not.
        FILE *fptr = fopen(argv[i],"r");
        if(fptr == NULL)
        {
            printf(RED"    ===== ERROR =====    \n");
            printf("Please enter the existing Files.\n"RESET); 
            continue;
        }
        fseek(fptr,0,SEEK_END);
        // checking File contains data or not.
        if(ftell(fptr) == 0)
        {
            printf(RED"          ===== ERROR =====    \n");
            printf("Please enter the Files that contain Data.\n"RESET); 
            continue;
        }  
        fclose(fptr);
        // if Everything goes good then add filename to the list.
        if(search_list(ip_head,argv[i]) == FAILURE)
        {
            insert_fname_in_list(ip_head,argv[i]);
        }  
    } 
    return SUCCESS;
}

// Function for Searching element(Filename) in List.
int search_list(ip_list **ip_head, char *name)
{
    // checking List is Empty or Not.
    if(*ip_head == NULL)
    return FAILURE;
    ip_list *temp = *ip_head;
    // Running Loop till End.
    while(temp != NULL)
    {
        if(strcmp(temp->str,name) == 0)
        {
            // if the filename matches return Success.
            return SUCCESS;
        }
        // Treversing the temp.
        temp = temp->link;
    }
    // Filename Does not found.
    return FAILURE;
}

// Function for Inserting Filename in the List.
int insert_fname_in_list(ip_list **ip_head,char *str)
{
    // Creating the node.
    ip_list* new = malloc(sizeof(ip_list));
    if(new == NULL) // Memory allocated or not
    {
        return FAILURE;
    }
    strcpy(new->str,str);
    new ->link = NULL;
    // If list is empty.
    if(*ip_head == NULL)
    {
        *ip_head = new;
        return SUCCESS;
    }
    // if List not empty.
    else
    {
        ip_list *temp = *ip_head;
        while(temp -> link != NULL)
        {
            // Treversing temp till end.
            temp = temp -> link;
        }
        // Updating last node link with new node address.
        temp -> link = new;
        return SUCCESS;
    }
}

// Function To print the List.
void print_list(ip_list **head)
{
    ip_list *temp = *head; 
    // If List ie Empty.
	if (temp == NULL)
	{
		printf("INFO : List is empty\n");
	}
    else
    {
        // printing till last //
	    while (temp)		
	    {
		    printf("%s -> ", temp -> str);
            // Traversing the temp.
		    temp = temp -> link;
	    }
    }
}

// Initilizing the Hash Table Link with NULL.
void initilize_hash_table(hash *hash_t)
{
    for(int i=0;i<28;i++)
    {
        hash_t[i].link = NULL;
    }
}

// Function to create the Database.
int create_database(hash *hash_t,ip_list **ip_head)
{ 
    ip_list *ip_temp = *ip_head;
    int ind=0;
    // Running the loop to extract all the files data.
    for( ;ip_temp != NULL;ip_temp = ip_temp->link)
    { 
        // Opening the file in read mode.
        FILE *fptr = fopen(ip_temp->str,"r");
        if(fptr == NULL)
        {
            printf(RED"    ===== ERROR =====    \n");
            printf("Opening the Files Failed\n"RESET);
            return FAILURE;
        }
        // declaring the string to collect name.
        char name[20];
        while(fscanf(fptr,"%s",name) != EOF)
        {
            int stat = 1;
            // checking for index  
            if(name[0] >= 'A' && name[0] <= 'Z')
            ind = name[0] - 'A';
            else if(name[0] >= 'a' && name[0] <= 'z')
            ind = name[0] - 'a';
            else if(name[0] >= '0' && name[0] <= '9')
            ind = 26;
            else
            ind = 27;
            // if hash table index is NULL we are creating main node and Sub node.
            if(hash_t[ind].link == NULL)
            {
                // Creating a Main Node.
                m_list *m_new = malloc(sizeof(m_list));
                if(m_new == NULL) // Validate memory allocated or not.
                {
                    printf("memory not allocated\n");
                    return FAILURE;
                } 
                // Updating data of Main Node.
                strcpy(m_new -> word,name);
                m_new -> f_count = 1;
                // Creating Sub Node.
                s_list *s_new = malloc(sizeof(s_list));
                if(s_new == NULL)  // Validate memory allocated or not.
                {
                    printf("memory not allocated\n");
                    return FAILURE;
                } 
                // Updating data of the Sub Node.
                m_new -> s_link = s_new;
                s_new -> w_count = 1;
                strcpy(s_new -> filename, ip_temp->str);
                s_new -> s_link =  NULL;
                m_new -> m_link = NULL;
                // Updating Hash Table Link.
                hash_t[ind].link = m_new;
                stat = 0;
            }
            // if Hash table element is not null then traverse and add sub node and main node.
            else
            {
                // declring temp and previous pointers for main node. 
                m_list *m_temp = hash_t[ind].link;
                m_list *m_prev = NULL;
                while(m_temp != NULL)
                {  
                    // Checking if the Word is present or not.
                    if(strcmp(m_temp->word,name)==0)
                    {
                        s_list *s_temp = m_temp -> s_link;
                        s_list *s_prev = NULL;
                        while(s_temp != NULL)
                        {
                            // If same file name present then increment the word count.
                            if(strcmp(ip_temp->str,s_temp->filename) == 0)
                            {
                                s_temp->w_count = s_temp->w_count + 1;
                                stat = 0;
                                break;  
                            }
                            s_prev = s_temp;
                            s_temp = s_temp -> s_link;
                        }
                        // if filename not matched then add the subnode.
                        if(s_temp == NULL && stat)
                        {
                            // Creating Sub Node.
                            s_list *s_new = malloc(sizeof(s_list));
                            if(s_new == NULL) // Validate memory allocated or not.
                            {
                                printf("memory not allocated\n");
                                return FAILURE;
                            }
                            // Updating data of the Sub Node.
                            s_new -> w_count = 1;
                            strcpy(s_new -> filename, ip_temp->str);
                            s_prev -> s_link = s_new;
                            m_temp->f_count = m_temp->f_count+1;
                            stat = 0;
                        }
                    }
                    m_prev = m_temp;
                    m_temp = m_temp -> m_link;
                }
                // if word is not present then add the word using main node.
                if(m_temp == NULL && stat)
                {
                    // Creating a Main Node.
                    m_list *m_new = malloc(sizeof(m_list));
                    if(m_new == NULL)   // Validate memory allocated or not.
                    {
                        printf("memory not allocated\n");
                        return FAILURE;
                    } 
                    // Updating data of the Main Node.
                    strcpy(m_new -> word,name);
                    m_new -> f_count = 1;
                    // Creating Sub Node.
                    s_list *s_new = malloc(sizeof(s_list));
                    if(s_new == NULL)   // Validate memory allocated or not.
                    {
                        printf("memory not allocated\n");
                        return FAILURE;
                    } 
                    // Updating data of the Sub Node.
                    m_new -> s_link = s_new;
                    s_new -> w_count = 1;
                    strcpy(s_new -> filename, ip_temp->str);
                    s_new -> s_link =  NULL;
                    m_new -> m_link = NULL;
                    // Updating the previous Main link with new Main Node.
                    m_prev->m_link = m_new;
                }
            }
        }
    }
}


// Function for printing the database.
void print_database(hash *arr)
{
    printf("+===========+====================+================+====================+================+\n");
    printf("|%s|%s|%s|%s|%s|\n",YELLOW"   INDEX   "RESET,YELLOW"        WORD        "RESET,YELLOW "   FILE COUNT   "RESET,YELLOW"     FILE NAME      "RESET,YELLOW"   WORD COUNT   "RESET);
    printf("+===========+====================+================+====================+================+\n");
    // Running the loop till it reaches Last index.
    for(int i=0;i<28;i++)
    {
        // Taking temporary pointer to treverse till end of Main Node.
        m_list *temp = arr[i].link;
        while(temp != NULL)
        {
            int count = 0;
            printf(GREEN"|%6d     |%-20s|%8d        |",i,temp->word,temp->f_count);
            // Taking temporary pointer to treverse till end of Sub Node.
            s_list *stemp = temp ->s_link;
            while(stemp != NULL)
            {
                if(count == 0)
                printf("%-20s|%8d        |\n",stemp->filename,stemp->w_count);
                else
                printf("|%49s|%-20s|%8d        |\n"," ",stemp->filename,stemp->w_count);
                // Treversing the sub temp pointer.
                stemp = stemp ->s_link;
                count = 1;
            }
            // Traversing Main temp Pointer.
            temp = temp ->m_link;
            printf(RESET"+-----------+--------------------+----------------+--------------------+----------------+\n");
        } 
    } 
}

// Function To search Word from the Data base.
void search_database(hash *hash_t)
{
    printf("Enter the data to search:");
    char str[20];
    scanf("%s",str);
    int i;
    // Finding the Index to Search in that particular Index only.
    if(str[0] >= 'A' && str[0] <= 'Z')
    i = str[0] - 'A';
    else if(str[0] >= 'a' && str[0] <= 'z')
    i = str[0] - 'a';
    else if(str[0] >= '0' && str[0] <= '9')
    i = 26;
    else
    i = 27;
    // Temporary Pointer to Search till End of the Main node.
    m_list *temp = hash_t[i].link;
    while(temp != NULL)
    {
        // Comparing Each word with Given Word.
        if(strcmp(temp ->word,str) == 0)
        {
            printf(GREEN"index = %d   word = %s   file count = %d\n",i,temp->word,temp->f_count);
            // Temporary Pointer to Search till End of the Sub node to get the File names.
            s_list *stemp = temp ->s_link;
            while(stemp != NULL)
            {
                printf("        ----> file name: %s    word_count = %d\n",stemp->filename,stemp->w_count);
                // Traversing the Sub node Temp Pointer.
                stemp = stemp ->s_link;
            }
            printf(""RESET);
            break;  
        }
        // Traversing the Main node Temp Pointer.
        temp = temp ->m_link;
    }
    // Print the message that if the Word not present.
    if(temp == NULL)
    {
        printf(RED"The word '%s' in not found in database\n"RESET,str);
    }
}

// Function For Saving the Database to .txt File
void save_database(hash *hash_t)
{
    // String to collect the name.
    char str1[20];
    char ch = 'y';
    do
    {
        ch = 'y';
        printf("Enter the File name to store:");
        // reading the name.
        scanf("%s",str1);
        // checking the Extention is .txt or not.
        char *ptr = strstr(str1,".txt");
        if(ptr == NULL || *(ptr+4) != '\0')
        {
            printf(RED"‼️‼️ ERROR:Invalid extention ‼️‼️\n"RESET);
            printf(MAGENTA"----------------------------------------------------\n");
            printf("              🚫 SAVING DATABASE FAILED 🚫\n");
            printf("----------------------------------------------------\n"RESET);
            break;
        }
        // checking file is present or not.
        FILE *fptr = fopen(str1,"r");
        if(fptr != NULL)
        {
            fseek(fptr,0,SEEK_END);
            // Checking file contains data or not.
            // If the data is present we are asking to overwrite that file or not.
            if(ftell(fptr) != 0)
            {
                printf("Do you want to over write data that is present?\n");
                printf("Enter y/n:");
                scanf(" %c",&ch);
            }  
            if(ch == 'n')
            continue;
            fclose(fptr);
        }
        // Once the File is ready.
        // Opening the File in write Mode.
        FILE *fptr1 = fopen(str1,"w");
        for(int i=0;i<28;i++)
        {
            // Temporary Pointer to go till End of the Main node to get all words.
            m_list *temp = hash_t[i].link;
            while(temp != NULL)
            {
                fprintf(fptr1,"#%d;%s;%d;",i,temp->word,temp->f_count);
                // Temporary Pointer to go till End of the Sub node to get the File names and word count
                s_list *stemp = temp ->s_link;
                while(stemp != NULL)
                {
                    fprintf(fptr1,"%s;%d;",stemp->filename,stemp->w_count);
                    // Traversing the Sub node Temp Pointer.
                    stemp = stemp ->s_link;
                }
                fprintf(fptr1,"#\n");
                // Traversing the Main node Temp Pointer.
                temp = temp ->m_link;
            }
        }
        fclose(fptr1);
        printf(MAGENTA"----------------------------------------------------\n");
        printf("              DATABASE SAVED SUCCESSFULLY\n");
        printf("----------------------------------------------------\n"RESET);
    } while (ch != 'y' );
}

// Function to Update the database. //
int update_database(hash *hash_t,ip_list **head)
{
    char str[20];
    // Asking name form the User.
    printf("Enter the file name:");
    scanf("%s",str);
    char *ptr = strstr(str,".txt");
    // checking the Extention is .txt or not.
    if(ptr == NULL || *(ptr+4) != '\0')
    {
        printf(RED"‼️‼️ ERROR:Invalid extention ‼️‼️\n"RESET);
        return FAILURE;
    }
    // checking file is present or not.
    FILE *fptr = fopen(str,"r");
    if(fptr != NULL)
    {
        fseek(fptr,0,SEEK_END);
        if(ftell(fptr) != 0)
        {
            fseek(fptr,0,SEEK_SET);
            char ch = fgetc(fptr);
            // checking the File is Save File or Not.
            if(ch == '#')
            {
                fseek(fptr,-2,SEEK_END);
                ch = fgetc(fptr);
                if(ch == '#')
                {
                    printf(GREEN"File Validation Completed\n"RESET);
                }
                else // printing error message
                {
                    printf(RED"Invalid File.\nProvide the file that is saved\n"RESET);
                    return FAILURE;
                }     
            }
            else // printing reeor message
            {
                printf(RED"Invalid File.\nProvide the file that is saved\n"RESET);
                return FAILURE;
            }  
        }
        else // printig error message
        {
            printf(RED"Invalid File.\nPlease provide file that contain Data\n"RESET);
            return FAILURE;
        }  
    }
    else // printing Error message
    {
        printf(RED"Invalid File.\nPlease provide Existing Files\n"RESET);
        return FAILURE;
    }
    // If Everything goes Good the set the offet at the starting.
    int ind=0;
    fseek(fptr,0,SEEK_SET);
    // By extracting the Size we are running the loop up to the End of the File. 
    while(fscanf(fptr,"#%d;",&ind) != EOF)
    {
        // Declaring the variables.
        char word[20];
        int f_count,w_count;
        char f_name[20];
        // Extracting the Word and File count.
        fscanf(fptr,"%[^;];%d;",word,&f_count);
        // Inserting the Main node.
        if(insert_first(&(hash_t[ind].link),word,f_count)== FAILURE)
        return FAILURE;
        for(int i=0;i<f_count;i++)
        {
            // Extracting the File name and word count.
            fscanf(fptr,"%[^;];%d;",f_name,&w_count);
            // if same file present in linked list we are deleting it.
            delete_element(head,f_name);
            // Inserting the sub node. 
            if(insert_s_node(&((hash_t[ind].link)->s_link),f_name,w_count) == FAILURE)
            return FAILURE;
        }
        fscanf(fptr,"#\n");
    }
}

// Function for Inserting Main Node at first.
int insert_first(m_list **head,char* str,int f_count)
{
    // creating Main node
    m_list *new = malloc(sizeof(m_list));
    if(new == NULL) // Validating
    {
        printf("Memory not allocated\n");
        return FAILURE;
    }
    // assigning values to new node.
    strcpy(new -> word,str);
    new -> f_count = f_count;
    new -> m_link = NULL;
    new -> s_link = NULL;
    // No node is present.
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
    // if previously nodes are present.
    m_list *temp = *head;
    *head = new;
    new -> m_link = temp;
    return SUCCESS;
}

// Function for Inserting Sub Node at last.
int insert_s_node(s_list **head,char *str,int num)
{
    // creating Sub node
    s_list *new = malloc(sizeof(s_list));
    if(new == NULL)
    {
        printf("Memory not allocated\n");
        return FAILURE;
    }
    // assigning values to new node.
    strcpy(new -> filename, str);
    new -> w_count = num;
    new -> s_link = NULL;
    //If No node is present.
    if(*head ==   NULL)
    {
        *head = new;
        return SUCCESS;
    }
    // temporary pointer to traverse till last.
    s_list *temp = *head;
    while(temp -> s_link != NULL)
    {
        temp = temp->s_link; // Traversing
    }
    temp ->s_link = new;
    return SUCCESS;  
}

// Function for deleting the Element.
int delete_element(ip_list **head,char *data)
{
    // If No element present.
    if(*head == NULL)
    {
        return FAILURE;
    }
    // Taking temp and previous pointers.
    ip_list *temp = *head;
    ip_list *prev = NULL;
    // checking till NULL
    while(temp != NULL)
    {
        // Comparing given data with all nodes data.
        if(strcmp(temp->str,data)== 0)
        {
            if(*head == temp)
            *head = temp -> link;
            else
            prev -> link = temp -> link;
            // Freeing the node.
            free(temp);
        }
        prev  = temp;
        temp = temp -> link;
    }
    return FAILURE;
}

// ------------------------------------------ END --------------------------------------// 