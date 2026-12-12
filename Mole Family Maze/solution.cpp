// Parent links and the lowest common ancestor. O(n) time and O(n) space.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int start, destination;
    if (!(std::cin >> start >> destination)) return 1;

    const int maxRooms = 100000;
    std::vector<int> parent(maxRooms + 1, 0);
    std::vector<char> direction(maxRooms + 1);
    std::vector<int> queue;
    std::string token;
    if (!(std::cin >> token) || token == "null") return 1;
    queue.push_back(std::stoi(token));

    // Each non-null room consumes its left and right child tokens in order.
    for (std::size_t head = 0; head < queue.size(); ++head) {
        int room = queue[head];
        for (char move : {'L', 'R'}) {
            if (!(std::cin >> token)) break;
            if (token == "null") continue;
            int child = std::stoi(token);
            parent[child] = room;
            direction[child] = move;
            queue.push_back(child);
        }
    }

    std::vector<int> distance(maxRooms + 1, -1);
    int steps = 0;
    for (int room = start; room != 0; room = parent[room]) {
        distance[room] = steps++;
    }

    std::string down;
    int common = destination;
    while (distance[common] == -1) {
        down += direction[common];
        common = parent[common];
    }
    std::reverse(down.begin(), down.end());
    std::cout << std::string(distance[common], 'U') << down << '\n';
}
