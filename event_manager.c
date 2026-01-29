#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "event_manager.h"

EventManager* createEventManager(int numEvents, int numModules) {
    EventManager* em = (EventManager*)malloc(sizeof(EventManager));
    if (!em) return NULL;
    
    em->numEvents = numEvents;
    em->numModules = numModules;
    em->events = (Event*)malloc(numEvents * sizeof(Event));
    em->modules = (Module*)malloc(numModules * sizeof(Module));
    
    for (int i = 0; i < numEvents; i++) {
        em->events[i].id = i;
        em->events[i].subscribers = NULL;
    }
    return em;
}

void defaultEventHandler(const char* eventName, const char* moduleName) {
    printf("  [%s] received event: %s\n", moduleName, eventName);
}

void initializeEvents(EventManager* em) {
    printf("\n=== Event Initialization ===\n");
    for (int i = 0; i < em->numEvents; i++) {
        printf("Enter name for Event %d: ", i + 1);
        scanf("%s", em->events[i].name);
    }
}

void initializeModules(EventManager* em) {
    printf("\n=== Module Initialization ===\n");
    for (int i = 0; i < em->numModules; i++) {
        em->modules[i].id = i;
        printf("Enter name for Module %d: ", i + 1);
        scanf("%s", em->modules[i].name);
        em->modules[i].handler = defaultEventHandler;
    }
}

void registerModule(EventManager* em, int moduleId, int eventId) {
    if (moduleId < 0 || moduleId >= em->numModules || eventId < 0 || eventId >= em->numEvents) {
        printf("Error: Invalid ID range!\n");
        return;
    }
    
    ModuleNode* current = em->events[eventId].subscribers;
    while (current != NULL) {
        if (current->module->id == moduleId) {
            printf("Module '%s' is already registered to event '%s'!\n", em->modules[moduleId].name, em->events[eventId].name);
            return;
        }
        current = current->next;
    }
    
    ModuleNode* newNode = (ModuleNode*)malloc(sizeof(ModuleNode));
    newNode->module = &em->modules[moduleId];
    newNode->next = em->events[eventId].subscribers;
    em->events[eventId].subscribers = newNode;
    printf("Module '%s' successfully registered to event '%s'\n", em->modules[moduleId].name, em->events[eventId].name);
}

void unregisterModule(EventManager* em, int moduleId, int eventId) {
    if (moduleId < 0 || moduleId >= em->numModules || eventId < 0 || eventId >= em->numEvents) return;

    ModuleNode *current = em->events[eventId].subscribers, *prev = NULL;
    while (current != NULL) {
        if (current->module->id == moduleId) {
            if (prev == NULL) em->events[eventId].subscribers = current->next;
            else prev->next = current->next;
            free(current);
            printf("Module '%s' successfully unregistered from event '%s'\n", em->modules[moduleId].name, em->events[eventId].name);
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("Module '%s' was not registered to event '%s'!\n", em->modules[moduleId].name, em->events[eventId].name);
}

void triggerEvent(EventManager* em, int eventId) {
    if (eventId < 0 || eventId >= em->numEvents) return;
    printf("\n*** Event '%s' triggered ***\n", em->events[eventId].name);
    ModuleNode* current = em->events[eventId].subscribers;
    if (!current) { printf("  No modules registered for this event.\n"); return; }
    while (current) {
        current->module->handler(em->events[eventId].name, current->module->name);
        current = current->next;
    }
}

void displaySubscriptions(EventManager* em) {
    printf("\n=== Current Subscriptions ===\n");
    for (int i = 0; i < em->numEvents; i++) {
        printf("Event '%s':\n", em->events[i].name);
        ModuleNode* current = em->events[i].subscribers;
        if (!current) printf("  No subscribers\n");
        else while (current) { printf("  - %s\n", current->module->name); current = current->next; }
    }
}

void freeEventManager(EventManager* em) {
    if (!em) return;
    for (int i = 0; i < em->numEvents; i++) {
        ModuleNode* current = em->events[i].subscribers;
        while (current) {
            ModuleNode* temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(em->events); free(em->modules); free(em);
}