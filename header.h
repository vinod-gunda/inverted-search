#ifndef HEAD
#define HEAD


// Header Files.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio_ext.h>

// Macros for Function Success of Failure.
#define SUCCESS 1
#define FAILURE 0

// Macros for Colors
#define RED         "\033[1;3;31m"
#define GREEN       "\033[1;32m"
#define YELLOW      "\033[0;3;33m"
#define BLUE        "\033[1;3;34m"
#define MAGENTA     "\033[1;3;35m"
#define CYAN        "\033[1;3;36m"
#define RESET       "\033[0m"

// Structure for Input Linked List.
typedef struct input_list
{
    char str[20];
    struct input_list *link;
}ip_list;

// Structure for Sub Node
typedef struct Sub_node
{
    int w_count;
    char filename[20]; 
    struct Sub_node *s_link;
}s_list;

// Structure for Main Node
typedef struct Main_node
{
    char word[20];
    int f_count;
    s_list *s_link;
    struct Main_node *m_link;
}m_list;

// Structure for Hash Table
typedef struct hash_table
{
    int ind;
    m_list * link;
}hash;

// ---------------- validate functions ------------//
int validate_inputs(int argc,char *argv[],ip_list **ip_head);
int search_list(ip_list **ip_head, char *name);
int insert_fname_in_list(ip_list **ip_head,char *str);
void print_list(ip_list **head);
void print_list(ip_list **head);

// --------------- create db functions --------------//
void initilize_hash_table(hash *hash_t);
int create_database(hash *hash_t,ip_list **ip_head);
// void print_ht(hash *arr);

// ----------display database -------------------//
void print_database(hash *arr);


// --------------search database --------------------//
void search_database(hash *hash_t);

// --------------Save Database ---------------------//
void save_database(hash *hash_t);

// -------------- Update Datebase ------------------//
int update_database(hash *hash_t,ip_list **head);
int insert_first(m_list **head,char* str,int f_count);
int insert_s_node(s_list **head,char *str,int num);
int delete_element(ip_list **head,char *data);

#endif