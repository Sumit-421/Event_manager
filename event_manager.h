#define MAX_EVENT_NAME 50
#define MAX_MODULE_NAME 50

typedef struct Module {
    int id;
    char name[MAX_MODULE_NAME];
    void (*handler)(const char* eventName, const char* moduleName);
} Module;

typedef struct ModuleNode {
    Module* module;
    struct ModuleNode* next;
} ModuleNode;

typedef struct Event {
    int id;
    char name[MAX_EVENT_NAME];
    ModuleNode* subscribers; 
} Event;

typedef struct EventManager {
    Event* events;
    Module* modules;
    int numEvents;
    int numModules;
} EventManager;

// Function prototypes (Display Events/Modules removed)
EventManager* createEventManager(int numEvents, int numModules);
void initializeEvents(EventManager* em);
void initializeModules(EventManager* em);
void registerModule(EventManager* em, int moduleId, int eventId);
void unregisterModule(EventManager* em, int moduleId, int eventId);
void triggerEvent(EventManager* em, int eventId);
void displaySubscriptions(EventManager* em);
void defaultEventHandler(const char* eventName, const char* moduleName);
void freeEventManager(EventManager* em);
