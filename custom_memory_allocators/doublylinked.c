#include <stdio.h>

typedef struct dnode {
    int data;
    struct dnode* prev;
    struct dnode* next;
} dnode;

// assume my_malloc and my_free exist

void insert_end(dnode** head, int val){
    dnode* newnode = (dnode*)my_malloc(sizeof(dnode));
    newnode->data = val;
    newnode->next = NULL;
    newnode->prev = NULL;

    if(*head == NULL){
        *head = newnode;
        return;
    }

    dnode* temp = *head;
    while(temp->next) temp = temp->next;

    temp->next = newnode;
    newnode->prev = temp;
}

void delete_value(dnode** head, int val){
    dnode* temp = *head;

    while(temp){
        if(temp->data == val){
            if(temp->prev) temp->prev->next = temp->next;
            else *head = temp->next;

            if(temp->next) temp->next->prev = temp->prev;

            my_free(temp);
            return;
        }
        temp = temp->next;
    }
}

void print_list(dnode* head){
    while(head){
        printf("%d <-> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

void free_list(dnode** head){
    dnode* temp = *head;
    while(temp){
        dnode* next = temp->next;
        my_free(temp);
        temp = next;
    }
    *head = NULL;
}