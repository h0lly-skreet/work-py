# Граф моделирует набор связей (узлы, ребра), структура FIFO (First In, First Out)
# Время выполнения O(V + E) (V - количество вершин, E - количество ребер)
# 1. Существует ли путь от узла А у узлу B?
# 2. Как выглядит кратчайший путь от узла A у узлу B?

# Реализация графа
graph = {}
graph["you"] = ["alice", "bob", "claire"]
graph["bob"] = ["anuj", "peggy"]
graph["alice"] = ["peggy"]
graph["claire"] = ["thom", "jonny"]
graph["anuj"] = []
graph["peggy"] = []
graph["thom"] = []
graph["jonny"] = []

# Реализация BFS (поиск в ширину)
def person_is_seller(name: str) -> bool:    # как пример (эта проверка глупая)
    return name[-1] == "m"

from collections import deque
def BFS(name: str) -> bool:
    search_queue = deque()      # создание новой очереди
    search_queue += graph.get(name, [])    # все соседи добавляются в очередь списка (вернет список всех соседей)
    searched = set()   # это множество используеться для отслеживания уже проверенных людей 
    while search_queue:     # пока очередь не пуста...
        person = search_queue.popleft()     # из очереди извлекается первый человеу
        if person not in searched:      # человек проверяется только в том случае, если он не проверялся ранее
            if person_is_seller(person):     # проверяем, является ли человек продавцом манго
                print(person, "is a mango seller!")     # да, это продавец манго
                return True
            else:
                search_queue += graph[person]   # нет, не является. все друзья этого человека добавляются в очередь поиска
                searched.add(person)     # человек помечается как уже проверенный
    return False    # если выполнение дошло до этой строки, значит, в очереди нет продавца манго

print(BFS("you"))