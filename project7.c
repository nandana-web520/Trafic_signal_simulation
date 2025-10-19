#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define constants for simplicity
#define MAX_QUEUE_SIZE 100  // Maximum number of vehicles in one queue
#define MAX_ID_LEN 10       // Maximum length of vehicle ID (e.g., "KA01")
#define NUM_DIRECTIONS 4    // Fixed to 4 directions: North, East, South, West
#define VEHICLES_PER_GREEN 2  // Number of vehicles that can pass when green

// Struct for Circular Queue
typedef struct {
    char vehicles[MAX_QUEUE_SIZE][MAX_ID_LEN];  // Array to hold vehicle IDs
    int front;                                  // Front pointer
    int rear;                                   // Rear pointer
    int size;                                   // Current number of vehicles
    int capacity;                               // Max capacity
} CircularQueue;

// Array of direction names for easy printing
const char *directions[NUM_DIRECTIONS] = {"North", "East", "South", "West"};

// Function to initialize the queue
void initQueue(CircularQueue *q, int capacity) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
    q->capacity = capacity;
}

// Check if queue is empty
int isEmpty(CircularQueue *q) {
    return q->size == 0;
}

// Check if queue is full
int isFull(CircularQueue *q) {
    return q->size == q->capacity;
}

// Enqueue (add) a vehicle to the rear
void enqueue(CircularQueue *q, const char *vehicleID) {
    if (isFull(q)) {
        printf("Queue is full! Cannot add %s\n", vehicleID);
        return;
    }
    q->rear = (q->rear + 1) % q->capacity;  // Circular wrap-around
    strncpy(q->vehicles[q->rear], vehicleID, MAX_ID_LEN - 1);
    q->vehicles[q->rear][MAX_ID_LEN - 1] = '\0';  // Ensure null-terminated
    q->size++;
}

// Dequeue (remove) a vehicle from the front
char* dequeue(CircularQueue *q) {
    if (isEmpty(q)) {
        return NULL;  // Should not happen if checked before
    }
    char *dequeuedID = (char*)malloc(MAX_ID_LEN * sizeof(char));  // Allocate memory
    strncpy(dequeuedID, q->vehicles[q->front], MAX_ID_LEN);
    q->front = (q->front + 1) % q->capacity;  // Circular wrap-around
    q->size--;
    return dequeuedID;
}

// Display the queue contents
void displayQueue(CircularQueue *q, const char *direction) {
    if (direction) {
        printf("%s: ", direction);
    }
    if (isEmpty(q)) {
        printf("[ ]\n");
        return;
    }
    printf("[");
    int i = q->front;
    int count = 0;
    while (count < q->size) {
        printf("%s", q->vehicles[i]);
        count++;
        if (count < q->size) {
            printf(", ");
        }
        i = (i + 1) % q->capacity;
    }
    printf("]\n");
}

int main() {
    // Array of queues, one for each direction
    CircularQueue queues[NUM_DIRECTIONS];
    int i;

    // Initialize all queues
    for (i = 0; i < NUM_DIRECTIONS; i++) {
        initQueue(&queues[i], MAX_QUEUE_SIZE);
    }

    // Simulation starts
    printf("--- Traffic Signal Simulation ---\n");
    printf("Enter number of directions: 4\n");  // As per sample, fixed but printed
    printf("Directions: North, East, South, West\n\n");

    // Allow user to add initial vehicles instead of hardcoding
    char addChoice;
    printf("Do you want to add initial vehicles? (y/n): ");
    scanf(" %c", &addChoice);
    while (addChoice == 'y' || addChoice == 'Y') {
        int dirIndex;
        char vehicleID[MAX_ID_LEN];
        
        printf("Enter direction (0: North, 1: East, 2: South, 3: West): ");
        scanf("%d", &dirIndex);
        if (dirIndex < 0 || dirIndex >= NUM_DIRECTIONS) {
            printf("Invalid direction! Try again.\n");
            continue;
        }
        
        printf("Enter vehicle ID (e.g., KA01): ");
        scanf("%s", vehicleID);
        
        enqueue(&queues[dirIndex], vehicleID);
        
        printf("Add another vehicle? (y/n): ");
        scanf(" %c", &addChoice);
    }
    printf("\n");

    // Display initial queues
    printf("Initial Vehicle Queues:\n");
    for (i = 0; i < NUM_DIRECTIONS; i++) {
        displayQueue(&queues[i], directions[i]);
    }
    printf("\n");

    // Start the simulation loop
    int currentDirection = 0;  // Start with North (0)
    char choice;
    do {
        // Show which direction is green
        printf("Signal Green for: %s\n", directions[currentDirection]);

        // If queue is empty, no vehicles to pass
        if (isEmpty(&queues[currentDirection])) {
            printf("No vehicles waiting.\n");
        } else {
            // Dequeue up to VEHICLES_PER_GREEN vehicles
            printf("Vehicles passed: ");
            int passed = 0;
            while (passed < VEHICLES_PER_GREEN && !isEmpty(&queues[currentDirection])) {
                char *passedID = dequeue(&queues[currentDirection]);
                printf("%s", passedID);
                if (passed < VEHICLES_PER_GREEN - 1 && !isEmpty(&queues[currentDirection])) {
                    printf(", ");
                }
                free(passedID);  // Free the allocated memory
                passed++;
            }
            printf("\n");

            // Display remaining vehicles in this queue
            printf("Vehicles remaining in %s: ", directions[currentDirection]);
            if (isEmpty(&queues[currentDirection])) {
                printf("[ ]\n");
            } else {
                displayQueue(&queues[currentDirection], NULL);  // NULL to skip direction name
            }
        }

        // Switch to next direction
        currentDirection = (currentDirection + 1) % NUM_DIRECTIONS;
        printf("Next Signal: %s\n", directions[currentDirection]);

        // Ask user if they want to continue or exit
        printf("\nContinue simulation? (y/n): ");
        scanf(" %c", &choice);  // Space before %c to ignore whitespace
        printf("\n");

    } while (choice == 'y' || choice == 'Y');

    printf("--- Simulation Ended ---\n");
    return 0;
}
