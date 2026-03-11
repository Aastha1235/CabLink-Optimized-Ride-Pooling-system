#include "header.h"

RideRequest *enqueue_request(RideRequest *head, int user_id, char pickup[], char destination[]) {
    RideRequest *node = malloc(sizeof(RideRequest));
    node->user_id = user_id;
    strcpy(node->pickup, pickup);
    strcpy(node->destination, destination);
    node->next = NULL;

    if (head==NULL) return node;
    RideRequest *temp = head;
    while (temp->next){ temp = temp->next;}
    temp->next = node;
    return head;
}

RideRequest *dequeue_request(RideRequest **head) {
    if (!*head) return NULL;
    RideRequest *temp = *head;
    *head = (*head)->next;
    return temp;
}

RideRequest *cancel_ride(RideRequest *head, int user_id) {
    if (!head) {
        printf("No ride requests in queue.\n");
        return head;
    }

    RideRequest *temp = head, *prev = NULL;
    int found = 0;

    while (temp) {
        if (temp->user_id == user_id) {
            found = 1;
            if (prev == NULL)
                head = temp->next;  // cancel first request
            else
                prev->next = temp->next;

            printf("Ride request for User %d has been canceled.\n", user_id);
            free(temp);
            break;
        }
        prev = temp;
        temp = temp->next;
    }

    if (found==0)
        printf("No pending ride request found for User %d.\n", user_id);

    return head;
}
