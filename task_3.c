#include <superkarel.h>

void left(bool mov) {
    turn_left();

    if (mov && front_is_clear())
        step();
}

void right(bool mov) {
    left(false);
    left(false);
    left(mov);
}

void back(bool mov) {
    left(false);
    left(mov);
}

void putt(bool put) {
    back(true);
    if (put)
        put_beeper();
}

void check() {
    if (right_is_blocked() && beepers_in_bag()){
        put_beeper();
    } else if (right_is_clear()) {
        right(true);
        putt(beepers_present() && beepers_in_bag());
        right(false);
    }
}

bool move_f(bool iP, bool P) {
    while (front_is_clear()) {
        if (beepers_present() && iP){
            pick_beeper();
        } else if (P && beepers_in_bag()){
            check();
        }

        step();
    }

    if (beepers_present() && iP){
        pick_beeper();
    }

    return true;
}

void finish() {
    move_f(false, false);
    back(false);
}

void run_back() {
    right(false);
    while (right_is_clear()) {
        if (front_is_blocked() && facing_west()) {
            right(true);
            right(false);
        } else if (front_is_blocked() && facing_east()) {
            left(true);
            left(false);
        } else if (front_is_clear()){
            step();
        }
        if (left_is_blocked() && facing_east()){
            back(false);
        }
    }
    finish();
}

void run_forward() {
    move_f(true, false);
    back(false);
    move_f(false, true);
    left(true);
    if (right_is_blocked() && front_is_blocked())
        run_back();
    else{
    left(false);
    
    run_forward();}
}

int main() {
    turn_on("task_3.kw");
    set_step_delay(50);

    //test
    turn_left();
    turn_left();
    turn_left();
    turn_left();

    while(!facing_east()) {
        turn_left();
    }
    run_forward();

    turn_off();
    return 0;
}