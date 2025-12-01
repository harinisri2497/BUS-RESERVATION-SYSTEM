#include <stdio.h>
#include <string.h>

#define SEATS 20


struct Seat {
    int seatNo;
    char name[50];
    int booked;
};

struct Seat seats[SEATS];

void initializeSeats() {
    for (int i = 0; i < SEATS; i++) {
        seats[i].seatNo = i + 1;
        seats[i].booked = 0;
        strcpy(seats[i].name, "");
    }
}

void displaySeats() {
    printf("\n SEAT STATUS \n");
    for (int i = 0; i < SEATS; i++) {
        if (seats[i].booked == 0)
            printf("Seat %d : FREE\n", seats[i].seatNo);
        else
            printf("Seat %d : BOOKED by %s\n", seats[i].seatNo, seats[i].name);
    }
}

void bookSeat() {
    int s;
    char pname[50];

    printf("Enter seat number (1-10): ");
    scanf("%d", &s);

    if (s < 1 || s > SEATS) {
        printf("Invalid Seat Number!\n");
        return;
    }

    if (seats[s-1].booked == 1) {
        printf("Seat already booked!\n");
        return;
    }

    printf("Enter passenger name: ");
    scanf(" %[^\n]", pname);

    strcpy(seats[s-1].name, pname);
    seats[s-1].booked = 1;

    printf("Seat %d booked successfully!\n", s);
}

void cancelSeat() {
    int s;
    printf("Enter seat number to cancel: ");
    scanf("%d", &s);

    if (s < 1 || s > SEATS) {
        printf("Invalid Seat Number!\n");
        return;
    }

    if (seats[s-1].booked == 0) {
        printf("Seat NOT booked!\n");
        return;
    }

    seats[s-1].booked = 0;
    strcpy(seats[s-1].name, "");
    printf("Seat %d cancelled successfully!\n", s);
}

void saveData() {
    FILE *fp = fopen("bus.txt", "w");

    for (int i = 0; i < SEATS; i++) {
        fprintf(fp, "%d %d %s\n",
            seats[i].seatNo,
            seats[i].booked,
            seats[i].name
        );
    }
    fclose(fp);
}

void loadData() {
    FILE *fp = fopen("bus.txt", "r");
    if (fp == NULL) return;

    for (int i = 0; i < SEATS; i++) {
        fscanf(fp, "%d %d %[^\n]",
            &seats[i].seatNo,
            &seats[i].booked,
            seats[i].name
        );
    }
    fclose(fp);
}

int main() {
    int choice;

    initializeSeats();
    loadData();

    while (1) {
        printf("\n BUS RESERVATION MENU \n");
        printf("1. Display Seats\n");
        printf("2. Book Seat\n");
        printf("3. Cancel Seat\n");
        printf("4. Save & Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: displaySeats(); break;
            case 2: bookSeat(); break;
            case 3: cancelSeat(); break;
            case 4: saveData();
                    printf("Data Saved! Exiting...\n");
                    return 0;
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}
