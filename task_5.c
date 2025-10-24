#include <superkarel.h>

bool go_build(bool build) {
    while (front_is_clear()) {
        if (build && !beepers_present())
            put_beeper();
        step();
    }
    return true;
}

bool turn_to_south() {
    while (!facing_south())
        turn_left();
    return true;
}

void add_wall() {
    go_build(true);

    turn_left();
    turn_left();
    turn_left();
}

void start_Build() {
    add_wall();
    add_wall();
    add_wall();
    add_wall();
}

void find_c() {
    step();
    step();
    if(front_is_clear())
        find_c();
    else{
        turn_left();
        turn_left();
    }
    step();
}
void go_ryight() {
    turn_left();
    turn_left();
    turn_left();
}

int main() {
    turn_on("task_5.kw");

    set_step_delay(50);

    turn_to_south(); 
    go_build(false);
    go_ryight();
    go_build(false);

    go_ryight();

    add_wall();
    add_wall();
    add_wall();
    add_wall();

    find_c();
    turn_left();

    find_c();
    go_ryight();

    turn_off();

    return 0;
}