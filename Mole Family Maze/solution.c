/* Parent links and the lowest common ancestor. O(n) time and O(n) space. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100000

int main(void) {
    int start, destination;
    if (scanf("%d %d", &start, &destination) != 2) return 1;

    int *parent = calloc(MAX_ROOMS + 1, sizeof(*parent));
    int *distance = malloc((MAX_ROOMS + 1) * sizeof(*distance));
    int *queue = malloc(MAX_ROOMS * sizeof(*queue));
    char *direction = calloc(MAX_ROOMS + 1, sizeof(*direction));
    char *down = malloc(MAX_ROOMS * sizeof(*down));
    if (!parent || !distance || !queue || !direction || !down) {
        free(parent);
        free(distance);
        free(queue);
        free(direction);
        free(down);
        return 1;
    }

    char token[16];
    int head = 0, tail = 0;
    if (scanf("%15s", token) != 1 || strcmp(token, "null") == 0) {
        free(parent);
        free(distance);
        free(queue);
        free(direction);
        free(down);
        return 1;
    }
    queue[tail++] = atoi(token);
    while (head < tail) {
        int room = queue[head++];
        for (int side = 0; side < 2; ++side) {
            if (scanf("%15s", token) != 1) break;
            if (strcmp(token, "null") == 0) continue;
            int child = atoi(token);
            parent[child] = room;
            direction[child] = side == 0 ? 'L' : 'R';
            queue[tail++] = child;
        }
    }

    for (int room = 0; room <= MAX_ROOMS; ++room) distance[room] = -1;
    int steps = 0;
    for (int room = start; room != 0; room = parent[room]) {
        distance[room] = steps++;
    }
    int length = 0, common = destination;
    while (distance[common] == -1) {
        down[length++] = direction[common];
        common = parent[common];
    }
    for (int i = 0; i < distance[common]; ++i) putchar('U');
    while (length > 0) putchar(down[--length]);
    putchar('\n');

    free(parent);
    free(distance);
    free(queue);
    free(direction);
    free(down);
    return 0;
}
