#include <superkarel.h>

void need(bool M) {
    turn_left();

    if (front_is_clear() && M){
        step();
    }
}

void turn_right_and_move_if_need(bool isM) {
    need(false);
    need(false);
    need(isM);
}

void left_blocked() {
    while (front_is_clear() && left_is_blocked()){
        step();
    }
}

void movement_on_the_right() {
    while (!beepers_present())
    {
        if (right_is_blocked() && front_is_clear())
            step();
        else if (right_is_blocked() && front_is_blocked())
            need(false);
        else if (right_is_clear())
            turn_right_and_move_if_need(true);
    }
}

bool check_door() {
    pick_beeper();
    if (beepers_present()) {
        pick_beeper();
        return true;
    } else {
        return false;
    }
}
void check_room() {
    put_beeper();
    need(true);
    put_beeper();
    put_beeper();
    step();
    movement_on_the_right();
    if (check_door()) {
        step();
        pick_beeper();
    } else {
        turn_right_and_move_if_need(true);
        pick_beeper();
        need(false);
        need(true);
        need(true);
        left_blocked();
        need(true);
        put_beeper();
        need(false);
        need(true);
    }

    need(true);
}
void go() {
    while (front_is_clear()) {
        left_blocked();
        check_room();
    }
}
int main() {
    turn_on("task_7.kw");
    set_step_delay(50);

    //test
    turn_left();
    turn_left();
    turn_left();
    turn_left();

    //main
    go();

    turn_off();
    return 0;
}