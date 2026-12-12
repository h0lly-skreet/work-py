from collections import defaultdict
from collections import deque

class Solution:
    def validPath(self, n: int, edges: list[list[int]], source: int, destination: int) -> bool:
        graph = defaultdict(list)   # построить граф 
        for a, b in edges:      # перебрать список списков, что б получить обе вершины ребра
            graph[a].append(b)  # добавить один путь (1 - 0) (граф неориентированный)
            graph[b].append(a)  # добавить второй путь (0 - 1)
        search_queue = deque([source])  # создать очередь начиная сразу с вершины source
        searched = set()    # создать множество для проверки на уже проверенный элементы
        while search_queue:
            node = search_queue.popleft()   # ребро проверяется
            if node not in searched:    # если оно еще не проверялось
                if node == destination:     # если ребро == конечной точке
                    return True
                else:   # если - нет
                    search_queue += graph[node] # добавить всех соседей ребра
                    searched.add(node)      # добавить в исключающее множество
        return False
        