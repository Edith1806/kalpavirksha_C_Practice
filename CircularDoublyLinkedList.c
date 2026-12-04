#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

typedef struct Node
{
    int data;
    struct Node *prev;
    struct Node * next;
}Node;

Node * createNode(int val)
{
    Node *newNode = malloc(sizeof(*newNode));
    if(newNode == NULL)
        return NULL;
    newNode->data = val;
    newNode->next = newNode;
    newNode->prev = newNode;
    return newNode;
}

void insertAtbeg(Node **head, int val)
{
    Node *newNode = createNode(val);
    if(newNode == NULL)
        return;
    if(*head == NULL)
    {
        *head = newNode;
        return;
    }

    (*head)->prev->next = newNode;
    newNode->prev = (*head)->prev;
    (*head)->prev = newNode;
    newNode->next = *head;
    *head = newNode;
}

void insertAtEnd(Node **head, int val)
{
    Node *newNode = createNode(val);
    if(newNode == NULL)
        return;
    if(*head == NULL)
    {
        *head = newNode;
        return;
    }

    newNode->prev = (*head)->prev;
    (*head)->prev->next = newNode;
    (*head)->prev = newNode;
    newNode->next = *head;
}

void insertAtPos(Node **head, int val, int pos)
{

    if(pos <= 0 || *head == NULL)
        return;
    
    if(pos == 1)
    {
        insertAtBeg(head, val);
        return;
    }

    Node *newNode = createNode(val);
    if(newNode == NULL)
        return;
    
    Node *current = *head;
    for(int i = 1; i < pos - 1; i++)
    {
        current = current->next;
        if(current == *head)
        {
            free(newNode);
            return;
        }
    }
    newNode->next = current->next;
    current->next->prev = newNode;
    newNode->prev = current;
    current->next = newNode;
}

void deleteAtBeg(Node **head)
{
    if(*head == NULL)
        return;
    
    if(*head == (*head)->next)
    {
        Node *temp = *head;
        *head = NULL;
        free(temp);
        return;
    }

    (*head)->prev->next = (*head)->next;
    (*head)->next->prev = (*head)->prev;
    Node *temp = *head;
    *head = (*head)->next;
    free(temp);
}

void deleteAtEnd(Node **head)
{
    if(*head == NULL)
        return;
    
    if(*head == (*head)->next)
    {
        Node *temp = *head;
        *head = NULL;
        free(temp);
        return;
    }

    Node *temp = (*head)->prev;
    (*head)->prev->prev->next = *head;
    (*head)->prev = (*head)->prev->prev;
    free(temp);
}

void deleteAtPos(Node **head, int pos)
{
    if(*head == NULL || pos <= 0)
        return;
    
    if(pos == 1){
        deleteAtBeg(head);
        return;
    }
    
    Node *temp = *head;
    do
    {
        temp = temp->next;
        pos--;
    } while (temp != *head && pos > 1);
    
    
    if(temp == *head) return;

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    free(temp);
}

void forwardTraversal(Node *head)
{
    if(head == NULL)
        return;
    
    Node *current = head;
    do
    {
        printf("%d <-> ", current->data);
        current = current->next; 
    } while (current != head);
    
}

/*void backwardTraversal(Node *head)
{
    if(head == NULL)
        return;
    
    Node *last = head->prev;
    do{
        printf("%d <-> ", last->data);
        last = last->prev;
    }while(last != head);
}*/

void backwardTraversal(Node *head)
{
    if(head == NULL)
        return;

    Node *last = head->prev;
    Node *current = last;

    do
    {
        printf("%d <-> ", current->data);
        current = current->prev;
    } while(current != last);

    printf("(back to tail)\n");
}

int main(void)
{
    Node *head = NULL;
}