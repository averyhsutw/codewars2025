// Iterative DFS finds both root paths; remove their common prefix.
// O(n) time and O(n) space, without recursion or parent links.
#include <iostream>
#include <string>
#include <vector>

struct Room {
    int left = 0;
    int right = 0;
};

struct Frame {
    int room;
    int nextChild;
};

std::string rootPath(const std::vector<Room>& rooms, int root, int target) {
    std::vector<Frame> stack{{root, 0}};
    std::string path;
    while (!stack.empty()) {
        Frame& frame = stack.back();
        if (frame.room == target) return path;
        if (frame.nextChild == 2) {
            stack.pop_back();
            if (!path.empty()) path.pop_back();
            continue;
        }
        bool left = frame.nextChild++ == 0;
        int child = left ? rooms[frame.room].left : rooms[frame.room].right;
        if (child != 0) {
            path += left ? 'L' : 'R';
            stack.push_back({child, 0});
        }
    }
    return "";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int start, destination;
    if (!(std::cin >> start >> destination)) return 1;
    std::string token;
    if (!(std::cin >> token) || token == "null") return 1;
    int root = std::stoi(token);

    std::vector<Room> rooms(100001);
    std::vector<int> queue{root};
    for (std::size_t head = 0; head < queue.size(); ++head) {
        int room = queue[head];
        for (int side = 0; side < 2; ++side) {
            if (!(std::cin >> token)) break;
            if (token == "null") continue;
            int child = std::stoi(token);
            if (side == 0) rooms[room].left = child;
            else rooms[room].right = child;
            queue.push_back(child);
        }
    }

    std::string from = rootPath(rooms, root, start);
    std::string to = rootPath(rooms, root, destination);
    std::size_t common = 0;
    while (common < from.size() && common < to.size()
           && from[common] == to[common]) {
        ++common;
    }
    std::cout << std::string(from.size() - common, 'U')
              << to.substr(common) << '\n';
}
