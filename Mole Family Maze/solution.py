"""Parent links and the lowest common ancestor: O(n) time and O(n) space."""

import sys


def main():
    tokens = sys.stdin.buffer.read().split()
    if not tokens:
        return
    start, destination = map(int, tokens[:2])
    parent = [0] * 100001
    direction = [""] * 100001
    queue = [int(tokens[2])]
    head, index = 0, 3

    while head < len(queue) and index < len(tokens):
        room = queue[head]
        head += 1
        for move in ("L", "R"):
            if index == len(tokens):
                break
            token = tokens[index]
            index += 1
            if token == b"null":
                continue
            child = int(token)
            parent[child] = room
            direction[child] = move
            queue.append(child)

    distance = [-1] * 100001
    room, steps = start, 0
    while room:
        distance[room] = steps
        room = parent[room]
        steps += 1

    down = []
    common = destination
    while distance[common] == -1:
        down.append(direction[common])
        common = parent[common]
    print("U" * distance[common] + "".join(reversed(down)))


if __name__ == "__main__":
    main()
