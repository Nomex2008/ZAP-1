#include <superkarel.h>

void up(bool is_building_line);

void go() {
    turn_left();

    if(front_is_blocked()) {
        turn_off(); return;
    }
    step();
    turn_left();
    up(false);
}

void build_line() {
    turn_left();
    turn_left();

    while (front_is_clear()) {
        if (no_beepers_present())
            put_beeper();
        step();
    }

    if (no_beepers_present()){
        put_beeper();
    }
    go();
}

void down() {
    turn_left();
    turn_left();

    while (front_is_clear()){
        step();
    }
    go();
}

void up(bool a) {
    if(beepers_present() && !a)  {
        up(true);
    }
    if (front_is_clear()) {
        step(); up(a); 
} else if (a) {
    build_line();
} else {
    down();
}
    
}

int main() {
    turn_on("task_4.kw");
    set_step_delay(50);

    //test
    turn_left();
    turn_left();
    turn_left();
    turn_left();

    turn_left();
    up(false);

    //test2
    if(no_beepers_present()) {
        put_beeper();
        pick_beeper();
    }

    return 0;
}