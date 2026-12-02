#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *WAYPOINTS = "roygbv";
const int N_WAYPOINTS = 6;

#define MAX_PROGRAM_LEN 2048

const char *get_robot_program(const char *path) {

    FILE *file = fopen(path, "r");

    char *buff = malloc(MAX_PROGRAM_LEN * sizeof(char));

    fgets(buff, MAX_PROGRAM_LEN, file);

    // remove potential newline
    int len = strlen(buff);
    if (buff[len - 1] == '\n') {
        buff[len - 1] = '\0';
    }

    return buff;
}

long travel(long robot_pos, char next) {

    do {
        robot_pos++;
    } while (WAYPOINTS[robot_pos % N_WAYPOINTS] != next);

    return robot_pos;
}

int main(int argc, char **argv) {

    if (argc != 2) {
        fprintf(stderr, "path to robot program must be given as a parameter\n");
    }

    const char *path = argv[1];

    const char *program = get_robot_program(path);

    long robot_pos = 0;

    int idx = 0;
    const char *c = program;
    while ((*c) != '\0') {
        robot_pos = travel(robot_pos, *c);
        c++;
    }

    printf("distance travelled: %li\n", robot_pos);

    return 0;
}
