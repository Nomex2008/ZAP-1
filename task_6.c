#include <superkarel.h>

void e() {
    while (!facing_east()){
        turn_left();
    }
}

void go() {
    while (front_is_clear() && !beepers_present()) {
        step();
    }
}

bool pick(bool f) {
    if (beepers_present()) {
        pick_beeper();
        turn_left();
        if (f) {
            return true;
        }
    }

    return false;
}

bool b_pick() {
    e();

    pick(false);
    pick(false);
    pick(false);
    pick(false);

    return pick(true);
}

void find() {
    go();

    if(!b_pick()){
        find();
    }
}

int main() {
    turn_on("task_6.kw");
    set_step_delay(50);

    //test
    turn_left();
    turn_left();
    turn_left();
    turn_left();

    find();

    while (facing_east()){
        turn_left();
        turn_left();
        turn_left();
    }

    turn_off();
    return 0;
}