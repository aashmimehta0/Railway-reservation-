
#include <stdio.h>
#include <string.h>
#define MAX_SEATS 5
#define MAX_WAITING 10
#define MAX_HISTORY 10
typedef struct {
    int pnr;
    char name[50];
    int age;
    int seatNo;
} Passenger;
typedef struct {
    Passenger items[MAX_WAITING];
    int front, rear, count;
} Queue;
typedef struct {
    Passenger items[MAX_HISTORY];
    int top;
} Stack;
Passenger confirmed[MAX_SEATS];
int seatOccupied[MAX_SEATS] = {0};
int nextPNR = 1001;
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}
int enqueue(Queue *q, Passenger p) {
    if (q->count == MAX_WAITING)
        return 0;
    q->rear = (q->rear + 1) % MAX_WAITING;
    q->items[q->rear] = p;
    q->count++;
    return 1;
}
int dequeue(Queue *q, Passenger *p) {
    if (q->count == 0)
        return 0;
    *p = q->items[q->front];
    q->front = (q->front + 1) % MAX_WAITING;
    q->count--;
    return 1;
}
void initStack(Stack *s) {
    s->top = -1;
}
int push(Stack *s, Passenger p) {
    if (s->top == MAX_HISTORY - 1)
        return 0;
    s->items[++s->top] = p;
    return 1;
}
int peek(Stack *s, Passenger *p) {
    if (s->top == -1)
        return 0;
    *p = s->items[s->top];
    return 1;
}
int findFreeSeat(void) {
    for (int i = 0; i < MAX_SEATS; i++) {
        if (!seatOccupied[i])
            return i;
    }
    return -1;
}
int findPNR(int pnr) {
    for (int i = 0; i < MAX_SEATS; i++) {
        if (seatOccupied[i] &&
            confirmed[i].pnr == pnr)
            return i;
    }
    return -1;
}
void displayPassenger(Passenger p) {
    printf("PNR: %d | Name: %s | Age: %d | Seat: %d\n",
           p.pnr, p.name, p.age, p.seatNo);
}
void allocateWaiting(Queue *q) {
    Passenger p;
    int seat = findFreeSeat();
    if (seat == -1) {
        printf("No free seats available.\n");
        return;
    }
    if (!dequeue(q, &p)) {
        printf("No passengers in waiting list.\n");
        return;
    }
    p.seatNo = seat + 1;
    confirmed[seat] = p;
    seatOccupied[seat] = 1;
    printf("Seat allocated successfully:\n");
    displayPassenger(p);
}
void bookTicket(Queue *q) {
    Passenger p;
    int seat;
    printf("Enter passenger name (one word): ");
    scanf("%49s", p.name);
    printf("Enter age: ");
    if (scanf("%d", &p.age) != 1 || p.age <= 0) {
        printf("Invalid age.\n");
        return;
    }
    p.pnr = nextPNR++;
    seat = findFreeSeat();
    if (seat != -1) {
        p.seatNo = seat + 1;
        confirmed[seat] = p;
        seatOccupied[seat] = 1;
        printf("Ticket confirmed!\n");
        displayPassenger(p);
    } else {
        p.seatNo = 0;
        if (enqueue(q, p))
            printf("All seats full. Added to waiting list. PNR: %d\n", p.pnr);
        else
            printf("Waiting list is full.\n");
    }
}
void cancelTicket(Queue *q, Stack *s) {
    int pnr, index;
    Passenger p;
    printf("Enter PNR to cancel: ");
    if (scanf("%d", &pnr) != 1) {
        printf("Invalid PNR.\n");
        return;
    }
    index = findPNR(pnr);
    if (index == -1) {
        printf("Confirmed ticket not found.\n");
        return;
    }
    p = confirmed[index];
    if (!push(s, p)) {
        printf("Cancellation history is full.\n");
        return;
    }
    seatOccupied[index] = 0;
    printf("Ticket cancelled successfully.\n");
    displayPassenger(p);
    if (q->count > 0)
        allocateWaiting(q);
}
void displayConfirmed(void) {
    int found = 0;
    printf("\n--- Confirmed Reservations ---\n");
    for (int i = 0; i < MAX_SEATS; i++) {
        if (seatOccupied[i]) {
            displayPassenger(confirmed[i]);
            found = 1;
        }
    }
    if (!found)
        printf("No confirmed reservations.\n");
}
void displayWaiting(Queue *q) {
    if (q->count == 0) {
        printf("Waiting list is empty.\n");
        return;
    }
    printf("\n Waiting List \n");
    for (int i = 0; i < q->count; i++) {
        int index = (q->front + i) % MAX_WAITING;
        Passenger p = q->items[index];
        printf("Position %d | PNR: %d | Name: %s | Age: %d\n",
               i + 1, p.pnr, p.name, p.age);
    }
}
void latestCancellation(Stack *s) {
    Passenger p;
    if (!peek(s, &p)) {
        printf("No cancellation history.\n");
        return;
    }
    printf("The recently cancelled ticket:\n");
    displayPassenger(p);
}
void displayHistory(Stack *s) {
    if (s->top == -1) {
        printf("No cancellation history.\n");
        return;
    }
    printf("\n Cancellation History \n");
    for (int i = s->top; i >= 0; i--)
        displayPassenger(s->items[i]);
}
int main(void) {
    Queue waiting;
    Stack history;
    int choice;
    initQueue(&waiting);
    initStack(&history);
    do {
        printf("\n RAILWAY RESERVATION SYSTEM \n");
        printf("1. Book ticket\n");
        printf("2. Allocate seat to waiting passenger\n");
        printf("3. Cancel confirmed ticket\n");
        printf("4. Display confirmed reservations\n");
        printf("5. Display waiting list\n");
        printf("6. View latest cancellation\n");
        printf("7. Display cancellation history\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }
        switch (choice) {
            case 1: bookTicket(&waiting); break;
            case 2: allocateWaiting(&waiting); break;
            case 3: cancelTicket(&waiting, &history); break;
            case 4: displayConfirmed(); break;
            case 5: displayWaiting(&waiting); break;
            case 6: latestCancellation(&history); break;
            case 7: displayHistory(&history); break;
            case 0: printf("Program ended.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
