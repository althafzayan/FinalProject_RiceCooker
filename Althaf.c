/* Althaf Zayan Rosadi: check_condition() and turn_off(). */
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
