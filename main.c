#include <stdio.h>   
#include <stdlib.h>  
#include <string.h>  

typedef struct Node {
    char *data;
    struct Node *next;
} Node;

typedef struct 
{
    Node *top;
    int size;
} Stack;

Stack *stack_create();
void stack_push(Stack *s, const char *str);
char *stack_pop(Stack *s);   
char *stack_peek(Stack *s);  
void stack_free(Stack *s);  
void stack_reverse(Stack *s);

void print_stack(Stack* s) {
    printf("Stack (size=%d):\n", s->size);
    Node* current = s->top;
    int i = 0;
    while(current != NULL) {
        printf("  [%d] %s\n", i, current->data);
        current = current->next;
        i++;
    }
    printf("  ---\n");
}

int main() {
   
    Stack* s = stack_create();
    printf("=== Stack erstellt ===\n");
    print_stack(s);

    printf("=== Push: Hallo, Welt, ! ===\n");
    stack_push(s, "Hallo");
    stack_push(s, "Welt");
    stack_push(s, "!");
    print_stack(s);

    printf("=== Peek ===\n");
    printf("  oberster: %s\n", stack_peek(s));
    printf("  (stack unveraendert)\n");
    print_stack(s);

    printf("=== Pop ===\n");
    char* popped = stack_pop(s);
    printf("  popped: %s\n", popped);
    free(popped);
    print_stack(s);

    printf("=== Reverse ===\n");
    stack_reverse(s);
    print_stack(s);

    printf("=== Free ===\n");
    stack_free(s);
    printf("  Stack geloescht!\n");

    return 0;
}

Stack* stack_create()
{
    Stack* newStack = malloc(sizeof(Stack));
    newStack->top = NULL;
    newStack->size = 0;
    return newStack;
}

void stack_push(Stack *s, const char *str)
{
    Node* newNode = malloc(sizeof(Node));
    newNode->data = strdup(str);
    newNode->next = s->top;
    s->top = newNode;
    s->size++;
}

char *stack_pop(Stack *s)
{
    if(s->top == NULL) return NULL;
    Node* top = s->top;
    s->top = top->next;
    char* data = top->data;
    free(top);           
    s->size--;           
    return data; 
}

char *stack_peek(Stack *s)
{
    if(s->top != NULL)
    {
        Node* top = s->top;
        return top->data;
    }
    return NULL;
}

void stack_free(Stack *s)
{
    Node* nextBuffer;
    Node* current = s->top;
    while(current != NULL)    
    {
        nextBuffer = current->next;
        free(current->data);
        free(current);
        current = nextBuffer;
    }
    free(s);                  
}

void stack_reverse(Stack* s)
{
    Node* last = NULL;
    Node* current = s->top;
    Node* buffer;
    while(current != NULL)    
    {
        buffer = current->next;
        current->next = last;
        last = current;
        current = buffer;
    }
    s->top = last;             
}
