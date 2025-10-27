//
// Implementation for linked list.
//
// <Bryce Ly>


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "list.h"


list_t *list_alloc() {
    list_t* mylist = (list_t *) malloc(sizeof(list_t));
    mylist->head = NULL;
    return mylist;
}


void list_free(list_t *l) {
    if (l == NULL) return;
    
    node_t *curr_node = l->head;
    node_t *next_node;
    
    while(curr_node != NULL){
        next_node = curr_node->next;
        free(curr_node);
        curr_node = next_node;
    }
    free(l);
}


void list_print(list_t *l) {
    printf("list:\n");
    node_t *curr_node = l->head;
    while(curr_node != NULL){
        printf("%d\n",curr_node->value);
        curr_node = curr_node->next;
    }
}


char * listToString(list_t *l) {
    char* buf = (char *) malloc(sizeof(char) * 10024);
    char tbuf[20];

    buf[0] = '\0';  // Initialize buffer
    
    node_t* curr = l->head;
    while (curr != NULL) {
        sprintf(tbuf, "%d->", curr->value);
        curr = curr->next;
        strcat(buf, tbuf);
    }
    strcat(buf, "NULL");
    return buf;
}


int list_length(list_t *l) {
    if (l == NULL){return -1;}
    int size = 0;
    node_t *curr_node = l->head;
    while (curr_node != NULL){
        size++;
        curr_node = curr_node->next;
    }
    return size;
}


void list_add_to_back(list_t *l, elem value) {
    node_t *new_node = malloc(sizeof(node_t));
    new_node->value = value;
    new_node->next = NULL;
    if(l->head == NULL){
        l->head = new_node;
    }
    else {
        node_t *curr_node = l->head;
        while(curr_node->next != NULL){
            curr_node = curr_node->next;
        }
        curr_node->next = new_node;
    }
}

void list_add_to_front(list_t *l, elem value) {
    node_t *cur_node = (node_t *) getNode(value);

    /* Insert to front */
    node_t *head = l->head; // get head of list

    cur_node->next = head;
    l->head = cur_node;
}


node_t * getNode(elem value) {
    node_t *mynode;

    mynode = (node_t *) malloc(sizeof(node_t));
    mynode->value = value;
    mynode->next = NULL;

    return mynode;
}


void list_add_at_index(list_t *l, elem value, int index) {
    if (index == 0){list_add_to_front(l,value);return;}
    int traversed = 0;
    node_t *curr_node = l->head;
    node_t *prev_node = NULL;
    while(curr_node != NULL){
        if(traversed == index){
            node_t *new_node = malloc(sizeof(node_t));
            new_node->value = value;
            new_node->next = curr_node;
            prev_node->next = new_node;
            return;
        }
        prev_node = curr_node;
        curr_node = curr_node->next;
        traversed++;
    }
    if (traversed == index) {
        list_add_to_back(l,value);
    }
}


elem list_remove_from_back(list_t *l) {
    if (l->head == NULL){ return -1; }
    if (l->head->next == NULL){
        int val = l->head->value;
        free(l->head);
        l->head = NULL;
        return val;
    }
    node_t *curr_node = l->head;
    node_t *next_node = curr_node->next;
    while(next_node->next != NULL){
        curr_node = next_node;
        next_node = next_node->next;
    }
    curr_node->next = NULL;
    int val = next_node->value;
    free(next_node);
    return val;
}

elem list_remove_from_front(list_t *l) {
    if(l->head == NULL){return -1;}
    node_t *removed = l->head;
    int val = removed->value;
    l->head = l->head->next;
    free(removed);
    return val;
}

elem list_remove_at_index(list_t *l, int index) {
    if(l->head == NULL){return -1;}
    int output;
    if (index == 0){ output = list_remove_from_front(l); return output; }
    int traversed = 0;
    node_t *curr_node = l->head;
    node_t *prev_node = NULL;
    while (curr_node != NULL){
        if (traversed == index){
            output = curr_node->value;
            prev_node->next = curr_node->next;
            free(curr_node);
            return output;
        }
        prev_node = curr_node;
        curr_node = curr_node->next;
        traversed++;
    }
    return -1;
}


bool list_is_in(list_t *l, elem value) {
    node_t *curr_node = l->head;
    while (curr_node != NULL){
        if (curr_node->value == value){
            return true;
        }
        curr_node = curr_node->next;
    }
    return false;
}

elem list_get_elem_at(list_t *l, int index) {
    int traversed = 0;
    node_t *curr_node = l->head;
    while(curr_node != NULL){
        if (traversed == index){
            return curr_node->value;
        }
        curr_node = curr_node->next;
        traversed++;
    }
    return -1;
}

int list_get_index_of(list_t *l, elem value) {
    int traversed = 0;
    node_t *curr_node = l->head;
    while (curr_node != NULL){
        if (curr_node->value == value){
            return traversed;
        }
        curr_node = curr_node->next;
        traversed++;
    }
    return -1;
}