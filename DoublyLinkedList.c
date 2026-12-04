#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
}Node;

Node * createNode(int val)
{
    Node *newNode = malloc(sizeof(*newNode));
    if(newNode == NULL)
        return NULL;
    newNode->data = val;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

bool insertAtBeg(Node **head, int data)
{
    Node *newNode = createNode(data);
    if(newNode == NULL)
        return false;
    
    if(*head == NULL){
        *head = newNode;
        return true;
    }
    newNode->next = *head;
    (*head)->prev = newNode;
    *head = newNode;
    return true;
}

bool insertAtEnd(Node **head, int val)
{ 
    if(*head == NULL)
    {
        insertAtBeg(head, val);
        return true;
    }
    Node *newNode = createNode(val);
    if(newNode == NULL)
        return false;
    Node *current  = *head;
    while(current->next != NULL)
    {
        current = current->next;
    }
    newNode->prev = current;
    current->next = newNode;
    return true;
}

bool insertAtPos(Node **head, int val, int pos)
{
    if(pos <= 0)
        return false;
    
    if(pos == 1)
    {
        insertAtBeg(head, val);
        return true;
    }

    Node *newNode = createNode(val);
    if(newNode == NULL){
        free(newNode);
        return false;
    }

    Node *current = *head;
    for(int i = 1; i < pos - 1 && current != NULL; i++)
    {
        current = current->next;
    }
    if(current == NULL)
        return false;
    newNode->prev = current;
    newNode->next = current->next;
    if(current->next != NULL)
    current->next->prev = newNode;
    current->next = newNode;
    return true;
}

void deleteAtBeg(Node **head)
{
    if(*head == NULL)
        return;
    Node *temp = *head;
    *head = (*head)->next;
    if(*head != NULL)
        (*head)->prev = NULL;
    free(temp);
}

void deleteAtEnd(Node **head)
{
    if(*head == NULL)
        return;
    
    Node *current = *head;
    while(current->next != NULL)
        current = current->next;
    
    if(current->prev == NULL)
    {
        *head = NULL;
        free(current);
        return;
    }
    current->prev->next = NULL;
    free(current);
}

void deleteAtPos(Node **head, int pos)
{
    if(pos <= 0)
        return;
    
    if(*head == NULL)  return;

    Node *current = *head;
    if(pos == 1)
    {
        deleteAtBeg(head);
        return;
    }
    for(int i = 1; i < pos && current != NULL; i++)
    {
        current = current->next;
    }
    if(current == NULL)
        return;

    current->prev->next = current->next;
    if(current->next != NULL)
    current->next->prev = current->prev;
    free(current);
}

void ForwardDisplay(Node *head)
{
    if(head == NULL)
        return;
    
    Node *curr = head;
    while(curr != NULL)
    {
        printf("%d <-> ", curr->data);
        curr = curr->next;
    }
    printf("NULL");
}

void backwardDisplay(Node *head)
{
    if(head == NULL)
        return;

    Node *curr =  head;
    while(curr->next != NULL)
        curr = curr->next;
    
    while(curr != NULL)
    {
        printf("%d <-> ", curr->data);
        curr = curr->prev;
    }
    printf("NULL");
}

void reverseLL(Node **head)
{
    if(*head == NULL)
        return;
    Node *current = *head;
    Node *temp = NULL;
    while(current != NULL)
    {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }
    if(temp != NULL)
        *head = temp->prev;
}

int main(void)
{
   Node *head = NULL;
}