/*
Rice Cooker Simulation

Member Responsibilities:
1. Althaf Zayan Rosadi:2606778026
   check_condition(), turn_off()

2. Avram Elidad Wynardo Noenoehitoe:2606778285
   set_measure(), cook_time()

3. Rayyan Pradipa Hazali:2606897904
   set_menu(), print_status()

4. Xu Cheng Han:2606896302
   press_cook(), press_warm()
*/

#include <stdio.h>

typedef enum { Rice, Porridge, Steam } Menu;
typedef enum { Off, Cook, Warm, Finish, Safety } State;

typedef struct {
    State state;
    Menu menu;
    int cups;
    int water;
    int pot;
} Cooker;

typedef struct {
    Menu menu;
    int cups;
    int ok;
} Log;

int check_condition(const Cooker *c);
void turn_off(Cooker *c);
void set_menu(Cooker *c, Menu menu);
void set_measure(Cooker *c, int cups, int water, int pot);
int cook_time(const Cooker *c);
void press_cook(Cooker *c);
void press_warm(Cooker *c);
void print_status(const Cooker *c);
const char *menu_name(Menu menu);
const char *state_name(State state);

int main(void)
{
    Cooker cooker = {Off, Rice, 0, 0, 0};
    int choice, cups, water, pot;

    printf("Welcome to the Rice Cooker Simulation!\n");

    do {
        printf("\n========== RICE COOKER MENU ==========\n");
        printf("1. Select White Rice\n");
        printf("2. Select Porridge\n");
        printf("3. Select Steam\n");
        printf("4. Set cups, water match, and pot status\n");
        printf("5. Press Cook\n");
        printf("6. Complete cooking cycle (simulation)\n");
        printf("7. Press Warm\n");
        printf("8. Reset / clear safety fault\n");
        printf("9. Turn Off\n");
        printf("10. Show Status\n");
        printf("0. Exit\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1: set_menu(&cooker, Rice); break;
            case 2: set_menu(&cooker, Porridge); break;
            case 3: set_menu(&cooker, Steam); break;
            case 4:
                printf("Enter number of cups: ");
                if (scanf("%d", &cups) != 1) return 1;
                printf("Does the water match? (1 = yes, 0 = no): ");
                if (scanf("%d", &water) != 1) return 1;
                printf("Is the inner pot inserted? (1 = yes, 0 = no): ");
                if (scanf("%d", &pot) != 1) return 1;
                set_measure(&cooker, cups, water, pot);
                printf(cooker.state == Safety
                       ? "Safety mode: fix the pot or measurement problem.\n"
                       : "Measurements updated successfully.\n");
                break;
            case 5:
                press_cook(&cooker);
                break;
            case 6:
                if (cooker.state == Cook) {
                    cooker.state = Finish;
                    printf("Cooking cycle completed. Display: Finished.\n");
                    press_warm(&cooker);
                } else {
                    printf("There is no active cooking cycle to complete.\n");
                }
                break;
            case 7:
                press_warm(&cooker);
                break;
            case 8:
                if (check_condition(&cooker)) {
                    turn_off(&cooker);
                    printf("Safety fault cleared. Cooker is Off.\n");
                } else {
                    cooker.state = Safety;
                    printf("Cannot reset: insert the pot and correct measurements first.\n");
                }
                break;
            case 9:
                turn_off(&cooker);
                printf("Cooker turned Off.\n");
                break;
            case 10:
                print_status(&cooker);
                break;
            case 0:
                printf("Exiting Rice Cooker Simulation. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}

/* Althaf: safety-condition checking and turning the cooker off. */
int check_condition(const Cooker *c)
{
    return c != 0 && c->cups > 0 && c->pot == 1 && c->water == 1;
}

void turn_off(Cooker *c)
{
    if (c != 0) {
        c->state = Off;
    }
}

/* Avram: measurement validation and cooking-time calculation. */
void set_measure(Cooker *c, int cups, int water, int pot)
{
    if (c == NULL) return;

    if (c->state == Cook || c->state == Warm) {
        printf("Cannot change measurements while cooking or warming.\n");
        return;
    }

    c->cups = cups;
    c->water = (water == 1) ? 1 : 0;
    c->pot = (pot == 1) ? 1 : 0;

    if (c->cups <= 0 || c->water == 0 || c->pot == 0) {
        c->state = Safety;
    }
    else if (c->state == Safety) {
        c->state = Off;
    }
}

int cook_time(const Cooker *c)
{
    if (c == NULL || c->cups <= 0) return 0;

    switch (c->menu) {
        case Rice:     return 10 * c->cups;
        case Porridge: return 15 * c->cups;
        case Steam:    return 8 * c->cups;
        default:       return 0;
    }
}

/* Rayyan: menu selection, names, and status display. */
const char *menu_name(Menu menu)
{
    switch (menu) {
        case Rice: return "White Rice";
        case Porridge: return "Porridge";
        case Steam: return "Steam";
        default: return "Unknown";
    }
}

const char *state_name(State state)
{
    switch (state) {
        case Off: return "Off";
        case Cook: return "Cooking";
        case Warm: return "Keeping Warm";
        case Finish: return "Finished";
        case Safety: return "Safety";
        default: return "Unknown";
    }
}

void set_menu(Cooker *c, Menu menu)
{
    if (c == 0) return;

    if (c->state != Off) {
        printf("Menu can only be changed while the cooker is Off.\n");
        return;
    }

    c->menu = menu;
    printf("Selected menu: %s\n", menu_name(menu));
}

void print_status(const Cooker *c)
{
    if (c == 0) return;

    printf("\n========== RICE COOKER STATUS ==========\n");
    printf("State: %s\n", state_name(c->state));
    printf("Menu: %s\n", menu_name(c->menu));
    printf("Rice cups: %d\n", c->cups);
    printf("Water measurement: %s\n", c->water ? "Match" : "Mismatch");
    printf("Inner pot: %s\n", c->pot ? "Inserted" : "Missing");

    if (c->state == Safety) {
        printf("Display: %s\n", c->pot == 0 ? "No Pot" : "Water Mismatch / Invalid Measurement");
        printf("Heater: OFF (safety protection)\n");
    } else if (c->state == Cook) {
        printf("Display: Cooking %s\n", menu_name(c->menu));
    } else {
        printf("Display: %s\n", state_name(c->state));
    }
    printf("========================================\n");
}


/* Xu Cheng Han: cooking and warming control. */

void press_cook(Cooker *c)
{
    if (c == NULL) return;

    if (c->state != Off) {
        printf("Cooker must be Off before starting.\n");
        return;
    }

    if (!check_condition(c)) {
        c->state = Safety;
        printf("Cannot start cooking. Check the pot and water measurement.\n");
        return;
    }

    c->state = Cook;

    printf("Cooking %s started.\n", menu_name(c->menu));
    printf("Estimated cooking time: %d minutes.\n", cook_time(c));
}

void press_warm(Cooker *c)
{
    if (c == NULL) return;

    if (c->state == Warm) {
        printf("Cooker is already keeping warm.\n");
        return;
    }

    if (c->state != Off && c->state != Finish) {
        printf("Cannot enter warm mode in the current state.\n");
        return;
    }

    if (!check_condition(c)) {
        c->state = Safety;
        printf("Cannot keep warm. Check the pot and water measurement.\n");
        return;
    }

    c->state = Warm;

    printf("Keeping Warm mode activated.\n");
}