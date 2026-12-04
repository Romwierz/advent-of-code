#include <stdio.h>
#include <string.h>

// Challenge:

const char* waypoints = "roygbv";
const char* program = "yggvgoyggrgovrgvvogyyvvryyggygvgvvogovyovoggrrvvrovgyvyovyooggyvrgvgvrggggvrrvoggvoyogvvgvygyvgvvgyvyrgggrvggovrgvogrvrovgroorgovgggyyvoygrovyroygogogryvvgrvrroyvovyoyvvovyyogyyogvgvogvvgvgyrgvooyryrgovyvygyyrrvvvyoygyoyovyvgoryyrggvyooovgyvyoggvovyyvgororrrygorgyogggvryyryvgoorgvoyryyovgyvygogogvyvrvygrryogryoyggggryrgroorvvgrygovyvyyvgrrygvorgvooygygovrvvyoggvrgryvvvgvvgvgrgrvoygogvvvyvgvrrygvovvyyvgggvvorgoogvgyggyvvrovygyyorgvgvyoyvyvrorgryyvvogygggovggovvvggyoggvvgvgvgvvoovvovryvvvovgovgrvgooyovgoggyogvrgvgrygyyooorgogoovvyovvvoygvygygoygovgoyogvgogygovgvyggvgvgooyrrvgvggrvvgyyyyygrggvovrvgoryooyrggovvgvoogrygygorvrrrgovvyvvvogygyvygrgrgoyrvgvvrygyyogvrrgoyryrvrvyoyggyrgggyvgorvgyoggvoyvrvvorygovvygovvovvogyovvrvyogvyyrogyvvggvvygooyvggvgvvyvgoovvoggvgrvrgoyoyyovyvyoyoyvyggorvogyogyvyyyyyoygvrgggyrvgvgovyrvgogoorovgvvvgvryovgyvyvyoryoyggogorygvyrgooyvvgryyyrvyvvrgvgoorggvvgrvvgovoyvgyogvoggovoovgvgygvrvovyyovogoyvrvvgoyyovgvygvogyvvvgyyvrrrgryoyvogvvgyovovygvgggvyrggrvvvovrrorvvrgovvoorygvvvrggvgrvrgogooryooggogvoyvy" ;

typedef struct {
    const char* program;
    long unsigned int dist_travelled;
    unsigned int next_instr_idx;
    char current_pos;
    char next_pos;
} robot_t;

size_t my_strlen(const char* s) {
    size_t size = 0;
    while (s[size] != '\0')
        size++;
    return size;
}

void init_robot(robot_t* r, const char starting_waypoint) {
    r->program = program;
    r->dist_travelled = 0;
    r->next_instr_idx = 0;
    r->current_pos = starting_waypoint;
    r->next_pos = r->program[r->next_instr_idx];
}

void go_to_next_waypoint(robot_t* r) {
    // Get waypoint_pattern index of current position
    unsigned int wp_idx;
    const size_t wp_nmb = my_strlen(waypoints);
    for (wp_idx = 0; wp_idx < wp_nmb; ++wp_idx) {
        if (waypoints[wp_idx] == r->current_pos)
            break;
    }

    do {
        r->dist_travelled++;
        wp_idx++;
        if (wp_idx >= wp_nmb)
            wp_idx = 0;
        r->current_pos = waypoints[wp_idx];
    } while (r->current_pos != r->next_pos);

    r->next_instr_idx++;
    r->next_pos = program[r->next_instr_idx];
}

int main(void) {
    robot_t robot;

    init_robot(&robot, 'r');

    while (robot.next_pos != '\0')
        go_to_next_waypoint(&robot);

    printf("------------- Advent of Code Day 2 -------------\n");
    printf("Part 1 solution is %lu (distance travelled by the robot)\n", robot.dist_travelled);

    return 0;
}
