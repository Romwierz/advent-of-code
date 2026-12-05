#include <stdio.h>
#include <stdlib.h>

// Challenge:

const char* waypoints = "roygbv";
char main_program[] = "yggvgoyggrgovrgvvogyyvvryyggygvgvvogovyovoggrrvvrovgyvyovyooggyvrgvgvrggggvrrvoggvoyogvvgvygyvgvvgyvyrgggrvggovrgvogrvrovgroorgovgggyyvoygrovyroygogogryvvgrvrroyvovyoyvvovyyogyyogvgvogvvgvgyrgvooyryrgovyvygyyrrvvvyoygyoyovyvgoryyrggvyooovgyvyoggvovyyvgororrrygorgyogggvryyryvgoorgvoyryyovgyvygogogvyvrvygrryogryoyggggryrgroorvvgrygovyvyyvgrrygvorgvooygygovrvvyoggvrgryvvvgvvgvgrgrvoygogvvvyvgvrrygvovvyyvgggvvorgoogvgyggyvvrovygyyorgvgvyoyvyvrorgryyvvogygggovggovvvggyoggvvgvgvgvvoovvovryvvvovgovgrvgooyovgoggyogvrgvgrygyyooorgogoovvyovvvoygvygygoygovgoyogvgogygovgvyggvgvgooyrrvgvggrvvgyyyyygrggvovrvgoryooyrggovvgvoogrygygorvrrrgovvyvvvogygyvygrgrgoyrvgvvrygyyogvrrgoyryrvrvyoyggyrgggyvgorvgyoggvoyvrvvorygovvygovvovvogyovvrvyogvyyrogyvvggvvygooyvggvgvvyvgoovvoggvgrvrgoyoyyovyvyoyoyvyggorvogyogyvyyyyyoygvrgggyrvgvgovyrvgogoorovgvvvgvryovgyvyvyoryoyggogorygvyrgooyvvgryyyrvyvvrgvgoorggvvgrvvgovoyvgyogvoggovoovgvgygvrvovyyovogoyvrvvgoyyovgvygvogyvvvgyyvrrrgryoyvogvvgyovovygvgggvyrggrvvvovrrorvvrgovvoorygvvvrggvgrvrgogooryooggogvoyvy";

char test_program1[] = "vrvbvg";
char test_program2[] = "groovyyoyo";
char test_program3[] = "roygbvroygbvroygbv";

typedef struct {
    char* program;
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

void init_robot(robot_t* r, const char start_waypoint, char* program) {
    r->program = program;
    r->dist_travelled = 0;
    r->next_instr_idx = 0;
    r->current_pos = start_waypoint;
    r->next_pos = r->program[r->next_instr_idx];
}

unsigned int calculate_distance(const char start_wp, const char end_wp) {
    unsigned int dist = 0;
    unsigned int wp_idx, start_wp_idx, end_wp_idx;
    const size_t wp_nmb = my_strlen(waypoints);

    for (wp_idx = 0; wp_idx < wp_nmb; ++wp_idx) {
        if (waypoints[wp_idx] == start_wp)
            start_wp_idx = wp_idx;
        if (waypoints[wp_idx] == end_wp)
            end_wp_idx = wp_idx;
    }

    do {
        dist++;
        start_wp_idx++;
        if (start_wp_idx >= wp_nmb)
            start_wp_idx = 0;
    } while (start_wp_idx != end_wp_idx);

    return dist;
}

void go_to_next_waypoint(robot_t* r) {
    // Get waypoint_pattern index of current position
    unsigned int wp_idx;
    const size_t wp_nmb = my_strlen(waypoints);
    for (wp_idx = 0; wp_idx < wp_nmb; ++wp_idx) {
        if (waypoints[wp_idx] == r->current_pos)
            break;
    }

    r->dist_travelled += calculate_distance(r->current_pos, r->next_pos);
    r->current_pos = r->next_pos;
    // do {
    //     r->dist_travelled++;
    //     wp_idx++;
    //     if (wp_idx >= wp_nmb)
    //         wp_idx = 0;
    //     r->current_pos = waypoints[wp_idx];
    // } while (r->current_pos != r->next_pos);

    r->next_instr_idx++;
    r->next_pos = r->program[r->next_instr_idx];
}


void rearrange_program(char* program, const char start_waypoint) {
    unsigned int instr1_idx, instr2_idx;
    const size_t instr_nmb = my_strlen(program);
    const size_t wp_nmb = my_strlen(waypoints);
    unsigned int dist1 = 0, dist2 = 0;
    char* most_distant_wps = calloc(wp_nmb, sizeof(waypoints[0]));

    // Get distances to every waypoint in a single array
    for (size_t i = 0; i < wp_nmb; ++i) {
        most_distant_wps[i] = waypoints[i];
    }

    // Sort the array from most distant to least distant waypoint
    for (size_t i = 0; i < wp_nmb - 1; ++i) {
        dist1 = calculate_distance(start_waypoint, most_distant_wps[i]);
        for (size_t j = i + 1; j < wp_nmb; ++j) {
            dist2 = calculate_distance(start_waypoint, most_distant_wps[j]);
            if (dist2 > dist1) {
                    char tmp = most_distant_wps[i];
                    most_distant_wps[i] = most_distant_wps[j];
                    most_distant_wps[j] = tmp;
            }
            if (instr2_idx == wp_nmb)
                continue;
        }
    }

    int start_idx = -1;
    for (size_t i = 0; i < wp_nmb; ++i) {
        char c = most_distant_wps[i];
        for (instr1_idx = start_idx + 1; instr1_idx < instr_nmb - 1; ++instr1_idx) {
            if (program[instr1_idx] == c) {
                start_idx = instr1_idx;
                continue;
            }
            for (instr2_idx = instr1_idx + 1; instr2_idx < instr_nmb; ++instr2_idx) {
                if (program[instr2_idx] == c) {
                    char tmp = program[instr1_idx];
                    program[instr1_idx] = program[instr2_idx];
                    program[instr2_idx] = tmp;
                    start_idx = instr1_idx;
                    break;
                }
            }
        }
    }

    free(most_distant_wps);
    return;
}

void exec_program(robot_t* r) {
    while (r->next_pos != '\0')
        go_to_next_waypoint(r);
}

void rearrange_and_exec_program(robot_t* r) {
    rearrange_program(r->program, r->current_pos);
    r->next_pos = r->program[r->next_instr_idx];
    exec_program(r);
    printf("%s\n", r->program);
}

int main(void) {
    robot_t robot;

    printf("------------- Advent of Code Day 2 -------------\n");
    init_robot(&robot, 'r', main_program);
    exec_program(&robot);
    printf("Part 1 solution is %lu (distance travelled by the robot)\n", robot.dist_travelled);

    init_robot(&robot, 'r', main_program);
    rearrange_and_exec_program(&robot);
    printf("Part 2 solution is %lu (distance travelled by the robot)\n", robot.dist_travelled);
    // printf("%s\n", program);

    init_robot(&robot, 'r', test_program1);
    rearrange_and_exec_program(&robot);
    printf("Executed program. Solution is %lu (distance travelled by the robot)\n", robot.dist_travelled);

    init_robot(&robot, 'r', test_program2);
    rearrange_and_exec_program(&robot);
    printf("Executed program. Solution is %lu (distance travelled by the robot)\n", robot.dist_travelled);

    init_robot(&robot, 'r', test_program3);
    rearrange_and_exec_program(&robot);
    printf("Executed program. Solution is %lu (distance travelled by the robot)\n", robot.dist_travelled);

    init_robot(&robot, 'r', "rrrvvvgggyyyooo");
    exec_program(&robot);
    printf("Executed program. Solution is %lu (distance travelled by the robot)\n", robot.dist_travelled);

    return 0;
}
