from collections import deque

class Solution:
    def canVisitAllRooms(self, rooms: list[list[int]]) -> bool:
        search_queue = deque([0])
        used = set()
        while search_queue:
            room = search_queue.popleft()
            if room not in used:
                search_queue += rooms[room]
                used.add(room)
        return len(used) == len(rooms)