#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <map>

/**
 * @class FloydWarshall
 * @brief Клас для реалізації алгоритму Флойда-Воршелла для пошуку найкоротших шляхів між усіма парами вершин.
 */
class FloydWarshall {
public:
    static constexpr int INF = std::numeric_limits<int>::max() / 2;

    /**
     * @brief Конструктор графа.
     * @param vertices_count Кількість вершин у графі.
     */
    explicit FloydWarshall(int vertices_count)
        : size(vertices_count), 
          dist(vertices_count, std::vector<int>(vertices_count, INF)),
          next(vertices_count, std::vector<int>(vertices_count, -1)) {
        for (int i = 0; i < size; ++i) {
            dist[i][i] = 0;
        }
    }

    /**
     * @brief Додає ребро до графа.
     * @param u Початкова вершина.
     * @param v Кінцева вершина.
     * @param weight Вага ребра.
     * @param undirected Якщо true, додає ребро в обидва боки.
     */
    void addEdge(int u, int v, int weight, bool undirected = true) {
        if (u < 0 || u >= size || v < 0 || v >= size) return;
        dist[u][v] = weight;
        next[u][v] = v;
        if (undirected) {
            dist[v][u] = weight;
            next[v][u] = u;
        }
    }

    /**
     * @brief Запускає алгоритм Флойда-Воршелла.
     */
    void solve() {
        for (int k = 0; k < size; ++k) {
            for (int i = 0; i < size; ++i) {
                for (int j = 0; j < size; ++j) {
                    if (dist[i][k] != INF && dist[k][j] != INF && 
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];
                    }
                }
            }
        }
    }

    /**
     * @brief Виводить матрицю найкоротших відстаней.
     * @param vertex_names Мапа імен вершин для зручного виводу.
     */
    void printDistances(const std::map<int, std::string>& vertex_names) const {
        std::cout << "Матриця найкоротших відстаней:\n";
        std::cout << "    ";
        for (int i = 0; i < size; ++i) {
            std::cout << std::setw(5) << vertex_names.at(i);
        }
        std::cout << "\n";

        for (int i = 0; i < size; ++i) {
            std::cout << std::setw(3) << vertex_names.at(i) << ":";
            for (int j = 0; j < size; ++j) {
                if (dist[i][j] == INF) {
                    std::cout << std::setw(5) << "INF";
                } else {
                    std::cout << std::setw(5) << dist[i][j];
                }
            }
            std::cout << "\n";
        }
    }

    /**
     * @brief Виводить шлях між двома вершинами.
     */
    void printPath(int start, int end, const std::map<int, std::string>& vertex_names) const {
        if (next[start][end] == -1) {
            std::cout << "Шлях від " << vertex_names.at(start) << " до " << vertex_names.at(end) << " не існує.\n";
            return;
        }
        std::cout << "Шлях від " << vertex_names.at(start) << " до " << vertex_names.at(end) << ": " << vertex_names.at(start);
        int current = start;
        while (current != end) {
            current = next[current][end];
            std::cout << " -> " << vertex_names.at(current);
        }
        std::cout << " (Вага: " << dist[start][end] << ")\n";
    }

private:
    int size;
    std::vector<std::vector<int>> dist;
    std::vector<std::vector<int>> next; // Для відновлення шляху
};

int main() {
    // Вершини: A=0, B=1, C=2, D=3, E=4, F=5, G=6, H=7, I=8
    const int vertices_count = 9;
    std::map<int, std::string> names = {
        {0, "A"}, {1, "B"}, {2, "C"}, {3, "D"}, {4, "E"},
        {5, "F"}, {6, "G"}, {7, "H"}, {8, "I"}
    };

    FloydWarshall fw(vertices_count);

    // Додаємо ребра згідно з варіантом (варіант 2)
    fw.addEdge(0, 1, 7);  // A - B
    fw.addEdge(0, 2, 10); // A - C
    fw.addEdge(1, 6, 27); // B - G
    fw.addEdge(1, 5, 9);  // B - F
    fw.addEdge(2, 5, 8);  // C - F
    fw.addEdge(2, 4, 31); // C - E
    fw.addEdge(5, 7, 11); // F - H
    fw.addEdge(4, 3, 32); // E - D
    fw.addEdge(7, 3, 17); // H - D
    fw.addEdge(7, 8, 15); // H - I
    fw.addEdge(3, 8, 21); // D - I
    fw.addEdge(6, 8, 15); // G - I

    fw.solve();

    fw.printDistances(names);
    std::cout << "\nПриклади найкоротших шляхів:\n";
    fw.printPath(0, 8, names); // A -> I
    fw.printPath(4, 6, names); // E -> G
    fw.printPath(2, 3, names); // C -> D

    return 0;
}
