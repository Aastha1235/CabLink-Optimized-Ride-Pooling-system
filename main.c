#include "header.h"

int main() {
    create_tables();
    insert_default_data();

    RideRequest *queue = NULL;
    int choice, user_id = 0;

    while (1) {
        printf("\n=== Smart Cab Pooling System ===\n");
        printf("1. Signup\n2. Login\n3. Request Ride\n4. Process Ride Queue\n5. View Ride History\n6. Cancel Ride\n7. Exit\nChoice: ");


        scanf("%d", &choice);

        if (choice == 1) signup_user();
        else if (choice == 2) user_id = login_user();
        
           else if (choice == 3) {
     if (!user_id) {
        printf("Please login first!\n");
        continue;
    }

    char pickup[50], dest[50];
    printf("Pickup: "); scanf("%s", pickup);
    printf("Destination: "); scanf("%s", dest);

    // Step 1: Create a temporary ride request
    RideRequest temp;
    temp.user_id = user_id;
    strcpy(temp.pickup, pickup);
    strcpy(temp.destination, dest);
    temp.next = NULL;

    // Step 2: Check for smart ride share
    if (check_smart_share(&temp, queue))
        printf("Ride sharing opportunity found!\n");
    else
        printf("No ride sharing possible. Booking as a solo ride.\n");

    // Step 3: Add to queue
    queue = enqueue_request(queue, user_id, pickup, dest);
    printf("Ride request added to queue.\n");
}

        
        else if (choice == 4) 
        {
            if (!queue) { printf("No requests.\n"); continue; }
            RideRequest *req = dequeue_request(&queue);
            printf("Processing ride for User %d...\n", req->user_id);
            int cab_id = allocate_cab(req);

            if (cab_id > 0)
                save_ride_history(req->user_id, cab_id, req->pickup, req->destination);

            free(req);
        }

        else if (choice == 5) {
            if (!user_id) {
                printf("Please login first!\n");
                continue;
            }
            view_ride_history(user_id);
        }
        else if (choice == 6) 
        {
            if (!user_id) 
            {
                printf("Please login first to cancel a ride!\n");
                continue;
            }
            queue = cancel_ride(queue, user_id);
        }

        else if (choice == 7) {
            printf("Exiting system. Goodbye!\n");
            break;
        }

        else printf("Invalid choice.\n");
    }

    return 0;
}
