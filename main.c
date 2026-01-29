#include <stdio.h>
#include <stdbool.h>
#include "event_manager.h"

int main() {
    int numEvents, numModules, choice;

    printf("Enter number of events: ");
    scanf("%d", &numEvents);
    printf("Enter number of modules: ");
    scanf("%d", &numModules);

    if (numEvents <= 0 || numModules <= 0) return 1;

    EventManager* em = createEventManager(numEvents, numModules);
    initializeEvents(em);
    initializeModules(em);

    while (true) {
        printf("\n            MAIN MENU                   \n");
        printf(" 1. Register Module to Event            \n");
        printf(" 2. Unregister Module from Event        \n");
        printf(" 3. Trigger Event                       \n");
        printf(" 4. Display Subscriptions               \n");
        printf(" 5. Exit                                \n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        int mId, eId;
        switch (choice) {
            case 1:
                printf("\nEnter Module ID (0-%d): ", numModules-1); scanf("%d", &mId);
                printf("Enter Event ID (0-%d): ", numEvents-1); scanf("%d", &eId);
                registerModule(em, mId, eId); break;
            case 2:
                printf("\nEnter Module ID (0-%d): ", numModules-1); scanf("%d", &mId);
                printf("Enter Event ID (0-%d): ", numEvents-1); scanf("%d", &eId);
                unregisterModule(em, mId, eId); break;
            case 3:
                printf("\nEnter Event ID to trigger (0-%d): ", numEvents-1); scanf("%d", &eId);
                triggerEvent(em, eId); break;
            case 4: 
                displaySubscriptions(em); break;
            default:
                printf("Invalid selection.\n");
        }
    }
    freeEventManager(em);
    return 0;
}