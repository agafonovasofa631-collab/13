#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
#include <random>
#include <string>
#include <map>

using namespace std;

const int INF = INT_MAX; // Бесконечность для алгоритма Прима

// Часть 1: АЛГОРИТМ ПРИМА (O(V^2))
// Реализация без приоритетной очереди, на матрице смежности.
// Сложность O(V^2) достигается за счет линейного поиска 
// минимального ребра на каждом шаге.
void run_prim() {
    cout << "\n Часть 1: Алгоритм Прима " << endl;

    int V = 6;
    // Матрица смежности для графа из примера (0 означает отсутствие ребра)
    // A=0, B=1, C=2, D=3, E=4, F=5
    vector<vector<int>> graph = {
        {0, 4, 3, 0, 0, 0}, // A
        {4, 0, 2, 2, 0, 0}, // B
        {3, 2, 0, 0, 3, 0}, // C
        {0, 2, 0, 0, 5, 0}, // D
        {0, 0, 3, 5, 0, 5}, // E
        {0, 0, 0, 0, 5, 0}  // F
    };

    vector<int> min_edge(V, INF);  // Вес минимального ребра от вершины до текущего дерева
    vector<int> parent(V, -1);     // Родитель вершины в дереве (для восстановления ответа)
    vector<bool> in_mst(V, false); // Флаг: включена ли вершина в дерево

    min_edge[0] = 0; // Стартуем с вершины A (индекс 0)
    int total_weight = 0;

    cout << "Ребра в порядке добавления:" << endl;

    // Основной цикл: добавляем V вершин
    for (int i = 0; i < V; ++i) {
        // 1. Линейный поиск непосещенной вершины с минимальным ребром до дерева
        int u = -1;
        for (int j = 0; j < V; ++j) {
            if (!in_mst[j] && (u == -1 || min_edge[j] < min_edge[u])) {
                u = j;
            }
        }

        // Если min_edge[u] == INF, значит оставшиеся вершины недостижимы (граф несвязный)
        if (min_edge[u] == INF) {
            cout << "Граф несвязный!" << endl;
            break;
        }

        // 2. Добавляем найденную вершину в дерево
        in_mst[u] = true;
        total_weight += min_edge[u];

        // Вывод ребра в порядке добавления (пропускаем самую первую вершину)
        if (parent[u] != -1) {
            cout << char('A' + parent[u]) << " - " << char('A' + u)
                << " (" << min_edge[u] << ")" << endl;
        }

        // 3. Обновляем минимальные ребра для соседей добавленной вершины
        for (int v = 0; v < V; ++v) {
            if (graph[u][v] != 0 && !in_mst[v] && graph[u][v] < min_edge[v]) {
                min_edge[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "Минимальная стоимость: " << total_weight << endl;
}


// Часть 2: АЛГОРИТМ КРАСКАЛА (V=1000)

// Структура для хранения ребра (используется в частях 2 и 3)
struct Edge {
    int u, v, weight;
    // Перегрузка оператора для работы std::sort (сортировка по возрастанию веса)
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// Система непересекающихся множеств (DSU) с оптимизациями
struct DSU {
    vector<int> parent, rank;

    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; ++i) parent[i] = i;
    }

    // Поиск корня с сжатием путей (path compression)
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }

    // Объединение множеств по рангу (union by rank)
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (rank[root_i] < rank[root_j]) swap(root_i, root_j);
            parent[root_j] = root_i;
            if (rank[root_i] == rank[root_j]) rank[root_i]++;
            return true; // Объединение произошло
        }
        return false; // Вершины уже в одном множестве (ребро образует цикл)
    }
};

void run_kruskal_large() {
    cout << "\n Часть 2: Алгоритм Краскала (большой граф) " << endl;

    int V = 1000;
    int E = 5000;

    vector<Edge> edges;
    // Генератор случайных чисел с фиксированным seed для воспроизводимости
    mt19937 rng(42);
    uniform_int_distribution<int> dist_weight(1, 100);
    uniform_int_distribution<int> dist_vertex(0, V - 1);

    // Генерация E случайных рёбер
    for (int i = 0; i < E; ++i) {
        int u = dist_vertex(rng);
        int v = dist_vertex(rng);
        if (u != v) { // Исключаем петли
            edges.push_back({ u, v, dist_weight(rng) });
        }
    }

    // Простая сортировка по весу (O(E log E))
    sort(edges.begin(), edges.end());

    DSU dsu(V);
    int total_weight = 0;
    int edges_added = 0;

    // Перебираем отсортированные ребра
    for (const auto& edge : edges) {
        // Если ребро соединяет разные компоненты, добавляем его в MST
        if (dsu.unite(edge.u, edge.v)) {
            total_weight += edge.weight;
            edges_added++;
            // В MST должно быть ровно V-1 ребро, дальше можно не искать
            if (edges_added == V - 1) break;
        }
    }

    // Если добавили меньше V-1 рёбер, граф был несвязным
    if (edges_added == V - 1) {
        cout << "MST для графа с " << V << " вершинами построено." << endl;
        cout << "Суммарный вес: " << total_weight << endl;
    }
    else {
        cout << "Граф несвязный." << endl;
    }
}


// Часть 3: ПРИМЕНЕНИЕ MST (СЕТИ ГОРОДОВ)
// Структура для ребра с символьными именами городов
struct CityEdge {
    char u, v;
    int weight;
    bool operator<(const CityEdge& other) const {
        return weight < other.weight;
    }
};

void run_network_task() {
    cout << "\n--- ЧАСТЬ 3: Прокладка сетей (MST) ---" << endl;

    // Входные данные из задания (N=6 городов)
    int N = 6;
    string city_names = "ABCDEF";
    vector<CityEdge> edges = {
        {'A', 'B', 4}, {'A', 'C', 3}, {'B', 'C', 2},
        {'B', 'D', 2}, {'C', 'E', 3}, {'D', 'E', 5}, {'E', 'F', 5}
    };

    // Сопоставляем символы городов с числовыми индексами (A=0, B=1 и т.д.) для DSU
    map<char, int> city_to_idx;
    for (int i = 0; i < N; ++i) city_to_idx[city_names[i]] = i;

    // Сортируем дороги по стоимости (для алгоритма Краскала)
    sort(edges.begin(), edges.end());

    DSU dsu(N);
    int total_cost = 0;
    vector<CityEdge> mst_edges; // Сюда сохраняем выбранные дороги

    // Алгоритм Краскала
    for (const auto& edge : edges) {
        if (dsu.unite(city_to_idx[edge.u], city_to_idx[edge.v])) {
            total_cost += edge.weight;
            mst_edges.push_back(edge);
        }
    }

    // Проверка на связность: если ребер в MST меньше, чем N-1, граф несвязный
    if (mst_edges.size() == N - 1) {
        cout << "Минимальная стоимость: " << total_cost << endl;
        cout << "Дороги для строительства:" << endl;
        for (const auto& e : mst_edges) {
            cout << e.u << "-" << e.v << " (" << e.weight << ")" << endl;
        }
    }
    else {
        cout << "Граф несвязный. Компоненты связности:" << endl;

        // Группируем города по их корневым предкам в DSU
        map<int, vector<char>> components;
        for (int i = 0; i < N; ++i) {
            components[dsu.find(i)].push_back(city_names[i]);
        }

        // Выводим каждую компоненту связности в фигурных скобках
        for (const auto& comp : components) {
            cout << "{ ";
            for (char c : comp.second) cout << c << " ";
            cout << "}" << endl;
        }
    }
}

int main() {
    int choice;
    do {
        cout << "1. Часть 1: Алгоритм Прима O(V^2)" << endl;
        cout << "2. Часть 2: Алгоритм Краскала (V=1000)" << endl;
        cout << "3. Часть 3: Применение MST (прокладка сетей)" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите пункт: ";
        cin >> choice;

        switch (choice) {
        case 1: run_prim(); break;           // Запуск Прима
        case 2: run_kruskal_large(); break;  // Запуск Краскала для 1000 вершин
        case 3: run_network_task(); break;   // Запуск задачи о сетях
        case 0: cout << "Выход..." << endl; break;
        default: cout << "Неверный ввод! Попробуйте снова." << endl;
        }
    } while (choice != 0);

    return 0;
}