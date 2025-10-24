#include <superkarel.h>

void move() {
    while (front_is_clear() && no_beepers_present())
        step();
}

void run() {
    while (!beepers_present())
    {
        move();
        turn_left();
    }
}

void back() {
    while (true) {
        move();
        if (!front_is_clear() && !left_is_clear() && !right_is_clear()){
            return;
        }
        turn_left();
        turn_left();
        turn_left();
    }
}

int main() {
    turn_on("task_2.kw");
    set_step_delay(50);

    //test
    turn_left();
    turn_left();
    turn_left();
    turn_left();

    run();
    pick_beeper();
    turn_left();
    back();

    turn_left();
    turn_left();
    turn_left();

    //test2
    if(beepers_in_bag()) {
        put_beeper();
        pick_beeper();
    } else printf("Error: no beepers in bag!\n");

    turn_off();
    return 0;
}
