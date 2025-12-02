#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

typedef struct {
    int items[SIZE];
    int front, rear;
} Queue;

void initQueue(Queue* q) {
    q->front = q->rear = -1;
}

int isEmpty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, int value) {
    if (q->rear == SIZE - 1) {
        printf(" Queue Overflow!\n");
        return;
    }
    if (isEmpty(q)) {
        q->front = 0;
    }
    q->items[++q->rear] = value;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) {
        printf(" Queue Underflow!\n");
        return -1;
    }
    int item = q->items[q->front++];
    if (q->front > q->rear) {
        q->front = q->rear = -1;
    }
    return item;
}

int front(Queue* q) {
    if (!isEmpty(q))
        return q->items[q->front];
    return -1;
}

typedef struct {
    Queue q1, q2;
} Stack;

void initStack(Stack* s) {
    initQueue(&s->q1);
    initQueue(&s->q2);
}

void push(Stack* s, int value) {
    enqueue(&s->q2, value);
    while (!isEmpty(&s->q1)) {
        enqueue(&s->q2, dequeue(&s->q1));
    }
    Queue temp = s->q1;
    s->q1 = s->q2;
    s->q2 = temp;
    printf(" %d pushed to stack.\n", value);
}

int pop(Stack* s) {
    int val = dequeue(&s->q1);
    if (val != -1)
        printf(" Popped: %d\n", val);
    return val;
}

int peek(Stack* s) {
    int val = front(&s->q1);
    if (val != -1)
        printf(" Top element: %d\n", val);
    else
        printf(" Stack is empty.\n");
    return val;
}

void display(Stack* s) {
    if (isEmpty(&s->q1)) {
        printf(" Stack is empty.\n");
        return;
    }
    printf(" Stack elements (top to bottom): ");
    for (int i = s->q1.front; i <= s->q1.rear; i++) {
        printf("%d ", s->q1.items[i]);
    }
    printf("\n");
}

int main() {
    Stack s;
    initStack(&s);
    int choice, value;

    printf(" Stack using Two Queues\n");

    while (1) {
        printf("\n----- Menu:----\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &value);
                push(&s, value);
                break;
            case 2:
                pop(&s);
                break;
            case 3:
                peek(&s);
                break;
            case 4:
                display(&s);
                break;
            case 5:
                printf(" Exiting program. Goodbye!\n");
                exit(0);
            default:
                printf(" Invalid choice. Try again.\n");
        }
    }

    return 0;
}