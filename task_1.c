#include <superkarel.h>

void turn(bool isr) {
    turn_left();
    if (isr) {
        turn_left();
        turn_left();
    }
}

void go() {
    while (front_is_clear() && no_beepers_present())
        step();
}

void move(bool find) {
    go();
    turn(find);

    step();
    turn(find);

    go();
    turn_left();
    turn_left();
    if (no_beepers_present())
        move(find);
    else {
        pick_beeper();
        if (find)
            move(false);
        else
            turn(true);
    }
}

int main() {
    turn_on("task_1.kw");
    set_step_delay(50);

    put_beeper(); // for end move in future

    //test
    turn_left();
    turn_left();
    turn_left();
    turn_left();
    
    turn_left();
    step();
    move(true);
    turn_left();
    turn_left();

    turn_off();
}