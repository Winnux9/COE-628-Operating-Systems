#include <stdlib.h>
#include <stdio.h>
#include "pri_queue.h"
/** @file pri_queue.c */
static Node_ptr_t head = NULL;
/**
 * Insert a Node into a priority queue.
 * @param priority
 * @param data
 * @author Winnux Ocampo
 */
void PQ_insert(int priority, char * data) {
 //FIX THIS
    
    Node_ptr_t new_node, tmp;
    new_node = malloc(sizeof(Node_t));
    new_node->priority = priority;
    new_node->data = data;
            
    if (head == NULL){
        new_node->next = NULL;
        head = new_node;
    }
    else if (new_node->priority > head->priority) {
        new_node->next = head;
        head = new_node;
    }
    else if (new_node->priority < head->priority) {
        tmp = head;
        
        while (tmp->next != NULL && tmp->next->priority > new_node->priority){
            tmp = tmp->next;
        }
        
        new_node->next = tmp->next;
        tmp->next = new_node;
    }
    
}
/**
 * Delete and return the node with the highest priority.
 * @return The highest priority Node.
 */
Node_ptr_t PQ_delete() {
  //FIX THIS
    
    Node_ptr_t return_node = head;
    head = head->next;
    return return_node;
}

/**
 * Do NOT modify this function.
 * @return A pointer to the head of the list.  (NULL if list is empty.)
 */
Node_ptr_t PQ_get_head() {
    return head;
}

/**
 * Do NOT modify this function.
 * @return the number of items in the queue
 */
int PQ_get_size() {
    int size = 0;
    Node_ptr_t tmp;
    for(tmp = head; tmp != NULL; tmp = tmp->next, size++)
        ;
    return size;
}
