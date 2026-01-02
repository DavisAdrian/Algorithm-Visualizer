#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <thread>
#include <random>
#include <functional>
#include <sstream>
#include <filesystem>
#include <cmath>
#include <queue>
#include <stack>
#include <map>
#include <set>
#include <fstream>
#include <iomanip>
#include <limits>
#include <memory>

using namespace std;

// Forward declarations
class TreeNode;
class BSTVisualizer;
class HashTableVisualizer;

// Enums for different modes and states
enum class VisualizationMode {
    ARRAY_SORT,
    ARRAY_SEARCH,
    GRAPH,
    BST,
    AVL_TREE,
    RED_BLACK_TREE,
    HASH_TABLE,
    HEAP
};

enum class DataPattern {
    RANDOM,
    SORTED,
    REVERSE_SORTED,
    NEARLY_SORTED,
    IDENTICAL,
    CUSTOM
};

// Algorithm information structure
struct AlgorithmInfo {
    string name;
    string description;
    string timeComplexity;
    string spaceComplexity;
    string bestCase;
    string worstCase;
    string stable;
    string pseudocode;
};

class AlgorithmVisualizer {
private:
    vector<int> data;
    vector<int> original_data;
    int max_value;
    int delay_ms;
    bool is_sorting;
    string current_algorithm;
    string status_message;

    int comparisons;
    int swaps;
    int array_accesses;
    chrono::high_resolution_clock::time_point start_time;

    int highlight1, highlight2, highlight3;
    vector<int> highlight_range;

    // Visualization mode
    VisualizationMode current_mode;
    bool show_code_panel;
    bool show_info_panel;
    bool step_by_step_mode;
    bool paused;

    // Sound effects
    bool sound_enabled;

    // Zoom and view
    float zoom_level;
    float pan_x, pan_y;

    // Color theme
    int current_theme;

    // Graph traversal data
    vector<vector<int>> graph;
    vector<vector<pair<int, int>>> weighted_graph; // neighbor, weight
    vector<bool> visited;
    vector<int> traversal_order;
    vector<int> distances; // For Dijkstra/A*
    vector<int> parent; // For path reconstruction
    int graph_size;
    bool is_graph_mode;
    bool is_weighted_graph;

    // MST data
    struct Edge {
        int u, v, weight;
        bool operator<(const Edge& other) const {
            return weight < other.weight;
        }
    };
    vector<Edge> mst_edges;
    vector<Edge> all_edges;

    // BST data
    shared_ptr<TreeNode> bst_root;
    vector<int> bst_traversal;

    // Hash table data
    static const int HASH_TABLE_SIZE = 10;
    vector<vector<int>> hash_table;

    // Heap data
    vector<int> heap_data;

    sf::RenderWindow window;
    sf::Font font;
    bool font_loaded;

    // Color themes
    struct ColorTheme {
        sf::Color background;
        sf::Color bar;
        sf::Color highlight;
        sf::Color comparing;
        sf::Color text;
        sf::Color button;
        sf::Color button_hover;
        sf::Color panel_bg;
    };

    vector<ColorTheme> themes;

    sf::Color background_color;
    sf::Color bar_color;
    sf::Color highlight_color;
    sf::Color comparing_color;
    sf::Color text_color;
    sf::Color button_color;
    sf::Color button_hover_color;
    sf::Color panel_bg_color;

    struct Button {
        sf::RectangleShape shape;
        sf::Text text;
        function<void()> action;
        bool enabled = true;
        bool visible = true;

        Button(const sf::Font& f, const string& buttonText = "") : text(f, buttonText), enabled(true), visible(true) {}

        bool isMouseOver(const sf::RenderWindow& window) const {
            if (!visible || !enabled) return false;
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
            return shape.getGlobalBounds().contains(mousePosF);
        }
    };

    vector<Button> buttons;
    vector<Button> dynamic_buttons;

public:
    AlgorithmVisualizer() : delay_ms(50), is_sorting(false), comparisons(0), swaps(0), array_accesses(0),
                           highlight1(-1), highlight2(-1), highlight3(-1), font_loaded(false),
                           graph_size(10), is_graph_mode(false), is_weighted_graph(false),
                           current_mode(VisualizationMode::ARRAY_SORT),
                           show_code_panel(false), show_info_panel(false),
                           step_by_step_mode(false), paused(false),
                           sound_enabled(false), zoom_level(1.0f), pan_x(0), pan_y(0),
                           current_theme(0), bst_root(nullptr) {
        setupThemes();
        applyTheme(0);
        setupWindow();
        generateRandomData(50);
        setupGraph();
        hash_table.resize(HASH_TABLE_SIZE);
        current_algorithm = "Ready";
        status_message = "Select an algorithm to begin";
        loadAlgorithmInfo();
    }

private:
    map<string, AlgorithmInfo> algorithm_info_map;

    void setupThemes() {
        // Dark Blue Theme (default)
        themes.push_back({
            sf::Color(20, 20, 30),      // background
            sf::Color(70, 130, 180),     // bar
            sf::Color(255, 100, 100),    // highlight
            sf::Color(255, 200, 50),     // comparing
            sf::Color(240, 240, 240),    // text
            sf::Color(50, 50, 70),       // button
            sf::Color(70, 70, 90),       // button_hover
            sf::Color(30, 30, 40)        // panel_bg
        });

        // Dark Green Theme
        themes.push_back({
            sf::Color(15, 25, 15),       // background
            sf::Color(50, 150, 80),      // bar
            sf::Color(255, 80, 120),     // highlight
            sf::Color(255, 200, 100),    // comparing
            sf::Color(220, 255, 220),    // text
            sf::Color(30, 50, 30),       // button
            sf::Color(50, 70, 50),       // button_hover
            sf::Color(20, 35, 20)        // panel_bg
        });

        // Purple Theme
        themes.push_back({
            sf::Color(25, 15, 30),       // background
            sf::Color(150, 80, 180),     // bar
            sf::Color(255, 120, 80),     // highlight
            sf::Color(80, 200, 255),     // comparing
            sf::Color(255, 240, 255),    // text
            sf::Color(50, 30, 60),       // button
            sf::Color(70, 50, 80),       // button_hover
            sf::Color(35, 25, 40)        // panel_bg
        });
    }

    void applyTheme(int theme_index) {
        if (theme_index < 0 || theme_index >= themes.size()) return;
        current_theme = theme_index;
        const auto& theme = themes[theme_index];
        background_color = theme.background;
        bar_color = theme.bar;
        highlight_color = theme.highlight;
        comparing_color = theme.comparing;
        text_color = theme.text;
        button_color = theme.button;
        button_hover_color = theme.button_hover;
        panel_bg_color = theme.panel_bg;
    }

    void loadAlgorithmInfo() {
        // Bubble Sort
        algorithm_info_map["Bubble Sort"] = {
            "Bubble Sort",
            "Repeatedly swaps adjacent elements if they are in wrong order",
            "O(n²)",
            "O(1)",
            "O(n) - already sorted",
            "O(n²) - reverse sorted",
            "Yes",
            "for i = 0 to n-1:\n  for j = 0 to n-i-2:\n    if arr[j] > arr[j+1]:\n      swap(arr[j], arr[j+1])"
        };

        // Selection Sort
        algorithm_info_map["Selection Sort"] = {
            "Selection Sort",
            "Finds minimum element and places it at beginning",
            "O(n²)",
            "O(1)",
            "O(n²)",
            "O(n²)",
            "No",
            "for i = 0 to n-1:\n  min_idx = i\n  for j = i+1 to n:\n    if arr[j] < arr[min_idx]:\n      min_idx = j\n  swap(arr[i], arr[min_idx])"
        };

        // Insertion Sort
        algorithm_info_map["Insertion Sort"] = {
            "Insertion Sort",
            "Builds sorted array one element at a time",
            "O(n²)",
            "O(1)",
            "O(n) - already sorted",
            "O(n²) - reverse sorted",
            "Yes",
            "for i = 1 to n-1:\n  key = arr[i]\n  j = i - 1\n  while j >= 0 and arr[j] > key:\n    arr[j+1] = arr[j]\n    j = j - 1\n  arr[j+1] = key"
        };

        // Quick Sort
        algorithm_info_map["Quick Sort"] = {
            "Quick Sort",
            "Divide and conquer using pivot partitioning",
            "O(n log n) average",
            "O(log n)",
            "O(n log n)",
            "O(n²) - poor pivot choices",
            "No",
            "quicksort(arr, low, high):\n  if low < high:\n    pi = partition(arr, low, high)\n    quicksort(arr, low, pi-1)\n    quicksort(arr, pi+1, high)"
        };

        // Merge Sort
        algorithm_info_map["Merge Sort"] = {
            "Merge Sort",
            "Divide and conquer with guaranteed O(n log n)",
            "O(n log n)",
            "O(n)",
            "O(n log n)",
            "O(n log n)",
            "Yes",
            "mergesort(arr, l, r):\n  if l < r:\n    m = (l+r)/2\n    mergesort(arr, l, m)\n    mergesort(arr, m+1, r)\n    merge(arr, l, m, r)"
        };

        // Heap Sort
        algorithm_info_map["Heap Sort"] = {
            "Heap Sort",
            "Uses binary heap data structure to sort",
            "O(n log n)",
            "O(1)",
            "O(n log n)",
            "O(n log n)",
            "No",
            "heapsort(arr, n):\n  build_max_heap(arr, n)\n  for i = n-1 to 1:\n    swap(arr[0], arr[i])\n    heapify(arr, i, 0)"
        };

        // Shell Sort
        algorithm_info_map["Shell Sort"] = {
            "Shell Sort",
            "Improved insertion sort with gap sequence",
            "O(n log² n)",
            "O(1)",
            "O(n log n)",
            "O(n²) - depends on gap",
            "No",
            "shellsort(arr, n):\n  gap = n/2\n  while gap > 0:\n    for i = gap to n-1:\n      temp = arr[i]\n      j = i\n      while j >= gap and arr[j-gap] > temp:\n        arr[j] = arr[j-gap]\n        j -= gap\n      arr[j] = temp\n    gap = gap/2"
        };

        // Counting Sort
        algorithm_info_map["Counting Sort"] = {
            "Counting Sort",
            "Non-comparison sort using count array",
            "O(n + k)",
            "O(k)",
            "O(n + k)",
            "O(n + k)",
            "Yes",
            "countingsort(arr, n, k):\n  count[k] = {0}\n  output[n]\n  for i = 0 to n-1:\n    count[arr[i]]++\n  for i = 1 to k-1:\n    count[i] += count[i-1]\n  for i = n-1 to 0:\n    output[count[arr[i]]-1] = arr[i]\n    count[arr[i]]--"
        };

        // Radix Sort
        algorithm_info_map["Radix Sort"] = {
            "Radix Sort",
            "Sorts digit by digit using counting sort",
            "O(d * n)",
            "O(n + k)",
            "O(d * n)",
            "O(d * n)",
            "Yes",
            "radixsort(arr, n):\n  max_val = max(arr)\n  exp = 1\n  while max_val/exp > 0:\n    counting_sort_by_digit(arr, n, exp)\n    exp *= 10"
        };

        // Add search algorithms info
        algorithm_info_map["Linear Search"] = {
            "Linear Search",
            "Sequentially checks each element",
            "O(n)",
            "O(1)",
            "O(1) - found at start",
            "O(n) - found at end",
            "N/A",
            "for i = 0 to n-1:\n  if arr[i] == target:\n    return i\nreturn -1"
        };

        algorithm_info_map["Binary Search"] = {
            "Binary Search",
            "Divides sorted array in half repeatedly",
            "O(log n)",
            "O(1)",
            "O(1) - found at middle",
            "O(log n)",
            "N/A",
            "while left <= right:\n  mid = (left + right) / 2\n  if arr[mid] == target:\n    return mid\n  else if arr[mid] < target:\n    left = mid + 1\n  else:\n    right = mid - 1\nreturn -1"
        };

        // Graph algorithms
        algorithm_info_map["BFS"] = {
            "Breadth-First Search",
            "Explores level by level using queue",
            "O(V + E)",
            "O(V)",
            "O(V + E)",
            "O(V + E)",
            "N/A",
            "bfs(graph, start):\n  queue.push(start)\n  visited[start] = true\n  while !queue.empty():\n    node = queue.pop()\n    for neighbor in graph[node]:\n      if !visited[neighbor]:\n        visited[neighbor] = true\n        queue.push(neighbor)"
        };

        algorithm_info_map["DFS"] = {
            "Depth-First Search",
            "Explores as far as possible using stack",
            "O(V + E)",
            "O(V)",
            "O(V + E)",
            "O(V + E)",
            "N/A",
            "dfs(graph, node, visited):\n  visited[node] = true\n  for neighbor in graph[node]:\n    if !visited[neighbor]:\n      dfs(graph, neighbor, visited)"
        };

        algorithm_info_map["Dijkstra"] = {
            "Dijkstra's Algorithm",
            "Finds shortest path in weighted graph",
            "O((V + E) log V)",
            "O(V)",
            "O((V + E) log V)",
            "O((V + E) log V)",
            "N/A",
            "dijkstra(graph, start):\n  dist[all] = INF\n  dist[start] = 0\n  pq.push(start, 0)\n  while !pq.empty():\n    u = pq.pop()\n    for (v, weight) in graph[u]:\n      if dist[u] + weight < dist[v]:\n        dist[v] = dist[u] + weight\n        pq.push(v, dist[v])"
        };

        algorithm_info_map["Kruskal's MST"] = {
            "Kruskal's Algorithm",
            "Finds minimum spanning tree using edges",
            "O(E log E)",
            "O(V)",
            "O(E log E)",
            "O(E log E)",
            "N/A",
            "kruskal(graph):\n  sort edges by weight\n  mst = []\n  for edge in sorted_edges:\n    if !creates_cycle(mst, edge):\n      mst.add(edge)\n  return mst"
        };

        algorithm_info_map["Prim's MST"] = {
            "Prim's Algorithm",
            "Finds minimum spanning tree using vertices",
            "O(E log V)",
            "O(V)",
            "O(E log V)",
            "O(E log V)",
            "N/A",
            "prim(graph, start):\n  mst = []\n  visited[start] = true\n  add_edges(pq, start)\n  while !pq.empty():\n    edge = pq.pop()\n    if !visited[edge.to]:\n      mst.add(edge)\n      visited[edge.to] = true\n      add_edges(pq, edge.to)"
        };
    }

    void setupWindow() {
        window.create(sf::VideoMode(sf::Vector2u(1600, 900)), "Algorithm Visualizer Pro", sf::Style::Default);
        window.setFramerateLimit(60);

        font_loaded = loadFont();

        if (!font_loaded) {
            cerr << "Warning: Could not load any font. Text may not display properly." << endl;
        }

        setupButtons();
    }

    bool loadFont() {
        vector<string> font_paths = {
            "/System/Library/Fonts/Helvetica.ttc",
            "/System/Library/Fonts/ArialHB.ttc",
            "/System/Library/Fonts/Monaco.ttf",
            "/System/Library/Fonts/Times.ttc",
            "/System/Library/Fonts/Courier.ttc",
            "/Library/Fonts/Arial.ttf",
            "arial.ttf",
            "./arial.ttf",
            "font.ttf",
            "./font.ttf",
            "DejaVuSans.ttf",
            "./DejaVuSans.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
            "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
            "/usr/share/fonts/truetype/ubuntu/Ubuntu-Regular.ttf",
            "/usr/share/fonts/TTF/DejaVuSans.ttf",
            "/usr/share/fonts/TTF/arial.ttf",
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/calibri.ttf",
            "C:/Windows/Fonts/tahoma.ttf"
        };

        for (const auto& path : font_paths) {
            if (filesystem::exists(path) && font.openFromFile(path)) {
                return true;
            }
        }

        return false;
    }

    void setupButtons() {
        buttons.clear();

        if (!font_loaded) return;

        float start_x = 10, start_y = 10;
        float btn_width = 140, btn_height = 35;
        float spacing = 5;

        // Top row - Mode selection
        createButton("Array Sort", start_x, start_y, btn_width, btn_height, [this]() {
            switchMode(VisualizationMode::ARRAY_SORT);
        });
        createButton("Array Search", start_x + (btn_width + spacing), start_y, btn_width, btn_height, [this]() {
            switchMode(VisualizationMode::ARRAY_SEARCH);
        });
        createButton("Graph", start_x + 2*(btn_width + spacing), start_y, btn_width, btn_height, [this]() {
            switchMode(VisualizationMode::GRAPH);
        });
        createButton("BST", start_x + 3*(btn_width + spacing), start_y, btn_width, btn_height, [this]() {
            switchMode(VisualizationMode::BST);
        });
        createButton("Hash Table", start_x + 4*(btn_width + spacing), start_y, btn_width, btn_height, [this]() {
            switchMode(VisualizationMode::HASH_TABLE);
        });

        // Second row - Controls
        start_y = 55;
        createButton("Generate Data", start_x, start_y, btn_width, btn_height, [this]() {
            if (!is_sorting) generateDataForMode();
        });
        createButton("Step Mode: OFF", start_x + (btn_width + spacing), start_y, btn_width, btn_height, [this]() {
            step_by_step_mode = !step_by_step_mode;
            updateButtonLabels();
        });
        createButton("Info Panel", start_x + 2*(btn_width + spacing), start_y, btn_width, btn_height, [this]() {
            show_info_panel = !show_info_panel;
        });
        createButton("Code Panel", start_x + 3*(btn_width + spacing), start_y, btn_width, btn_height, [this]() {
            show_code_panel = !show_code_panel;
        });
        createButton("Theme", start_x + 4*(btn_width + spacing), start_y, btn_width, btn_height, [this]() {
            applyTheme((current_theme + 1) % themes.size());
            setupButtons(); // Refresh button colors
        });

        // Algorithm buttons - will be dynamically updated based on mode
        updateDynamicButtons();
    }

    void updateDynamicButtons() {
        dynamic_buttons.clear();
        if (!font_loaded) return;

        float start_x = 10, start_y = 100;
        float btn_width = 140, btn_height = 35;
        float spacing = 5;
        int col = 0, row = 0;

        switch(current_mode) {
            case VisualizationMode::ARRAY_SORT:
                // Sorting algorithms
                createDynamicButton("Bubble Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Bubble Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Selection Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Selection Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Insertion Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Insertion Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Quick Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Quick Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Merge Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Merge Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Heap Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Heap Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Shell Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Shell Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Counting Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Counting Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Radix Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Radix Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                // Data patterns row
                row++;
                col = 0;
                createDynamicButton("Random", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) generatePattern(DataPattern::RANDOM); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Sorted", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) generatePattern(DataPattern::SORTED); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Reversed", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) generatePattern(DataPattern::REVERSE_SORTED); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Nearly Sorted", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) generatePattern(DataPattern::NEARLY_SORTED); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Identical", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) generatePattern(DataPattern::IDENTICAL); });
                break;

            case VisualizationMode::ARRAY_SEARCH:
                createDynamicButton("Linear Search", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Linear Search"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Binary Search", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Binary Search"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Jump Search", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Jump Search"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Interpolation", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Interpolation Search"); });
                break;

            case VisualizationMode::GRAPH:
                createDynamicButton("BFS", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("BFS"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("DFS", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("DFS"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Dijkstra", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) { ensureWeightedGraph(); startSort("Dijkstra"); } });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("A* Search", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) { ensureWeightedGraph(); startSort("A* Search"); } });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Kruskal MST", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) { ensureWeightedGraph(); startSort("Kruskal's MST"); } });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Prim MST", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) { ensureWeightedGraph(); startSort("Prim's MST"); } });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Topo Sort", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Topological Sort"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Cycle Detect", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Cycle Detection"); });
                break;

            case VisualizationMode::BST:
                createDynamicButton("Insert Node", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { bstInsert(rand() % 100); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Delete Node", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("BST Delete"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("In-Order", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("BST Inorder"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Pre-Order", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("BST Preorder"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Post-Order", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("BST Postorder"); });
                break;

            case VisualizationMode::HASH_TABLE:
                createDynamicButton("Insert Key", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { hashInsert(rand() % 100); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Search Key", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Hash Search"); });
                col++; if (col > 4) { col = 0; row++; }

                createDynamicButton("Delete Key", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                    [this]() { if (!is_sorting) startSort("Hash Delete"); });
                break;

            default:
                break;
        }

        // Common controls at bottom
        row += 2;
        col = 0;
        createDynamicButton("Stop", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
            [this]() { is_sorting = false; paused = false; });
        col++; if (col > 4) { col = 0; row++; }

        if (step_by_step_mode) {
            createDynamicButton("Next Step", start_x + col*(btn_width+spacing), start_y + row*btn_height, btn_width, btn_height,
                [this]() { paused = false; });
        }

        // Speed controls
        row++;
        col = 0;
        createDynamicButton("Slow", start_x + col*60, start_y + row*btn_height, 50, 30,
            [this]() { delay_ms = 100; });
        col++;
        createDynamicButton("Med", start_x + col*60, start_y + row*btn_height, 50, 30,
            [this]() { delay_ms = 50; });
        col++;
        createDynamicButton("Fast", start_x + col*60, start_y + row*btn_height, 50, 30,
            [this]() { delay_ms = 10; });
        col++;
        createDynamicButton("Ultra", start_x + col*60, start_y + row*btn_height, 50, 30,
            [this]() { delay_ms = 1; });

        // Size controls
        row++;
        col = 0;
        createDynamicButton("25", start_x + col*60, start_y + row*btn_height, 50, 30,
            [this]() { if (!is_sorting) resizeData(25); });
        col++;
        createDynamicButton("50", start_x + col*60, start_y + row*btn_height, 50, 30,
            [this]() { if (!is_sorting) resizeData(50); });
        col++;
        createDynamicButton("100", start_x + col*60, start_y + row*btn_height, 50, 30,
            [this]() { if (!is_sorting) resizeData(100); });
        col++;
        createDynamicButton("200", start_x + col*60, start_y + row*btn_height, 50, 30,
            [this]() { if (!is_sorting) resizeData(200); });
    }

    void createButton(const string& text, float x, float y, float width, float height,
                     function<void()> action) {
        Button button(font, text);
        button.shape.setPosition(sf::Vector2f(x, y));
        button.shape.setSize(sf::Vector2f(width, height));
        button.shape.setFillColor(button_color);
        button.shape.setOutlineThickness(1);
        button.shape.setOutlineColor(sf::Color(100, 100, 120));

        button.text.setCharacterSize(13);
        button.text.setFillColor(text_color);

        sf::FloatRect textBounds = button.text.getLocalBounds();
        float centerX = x + (width - textBounds.size.x) / 2.0f - textBounds.position.x;
        float centerY = y + (height - textBounds.size.y) / 2.0f - textBounds.position.y;
        button.text.setPosition(sf::Vector2f(centerX, centerY));

        button.action = action;
        buttons.push_back(button);
    }

    void createDynamicButton(const string& text, float x, float y, float width, float height,
                            function<void()> action) {
        Button button(font, text);
        button.shape.setPosition(sf::Vector2f(x, y));
        button.shape.setSize(sf::Vector2f(width, height));
        button.shape.setFillColor(button_color);
        button.shape.setOutlineThickness(1);
        button.shape.setOutlineColor(sf::Color(100, 100, 120));

        button.text.setCharacterSize(12);
        button.text.setFillColor(text_color);

        sf::FloatRect textBounds = button.text.getLocalBounds();
        float centerX = x + (width - textBounds.size.x) / 2.0f - textBounds.position.x;
        float centerY = y + (height - textBounds.size.y) / 2.0f - textBounds.position.y;
        button.text.setPosition(sf::Vector2f(centerX, centerY));

        button.action = action;
        dynamic_buttons.push_back(button);
    }

    void updateButtonLabels() {
        // Update step mode button text
        if (buttons.size() > 6 && font_loaded) {
            buttons[6].text.setString(step_by_step_mode ? "Step Mode: ON" : "Step Mode: OFF");
            sf::FloatRect textBounds = buttons[6].text.getLocalBounds();
            auto pos = buttons[6].shape.getPosition();
            auto size = buttons[6].shape.getSize();
            float centerX = pos.x + (size.x - textBounds.size.x) / 2.0f - textBounds.position.x;
            float centerY = pos.y + (size.y - textBounds.size.y) / 2.0f - textBounds.position.y;
            buttons[6].text.setPosition(sf::Vector2f(centerX, centerY));
        }
        updateDynamicButtons();
    }

    void switchMode(VisualizationMode mode) {
        if (is_sorting) return;
        current_mode = mode;
        is_graph_mode = (mode == VisualizationMode::GRAPH);
        updateDynamicButtons();
        generateDataForMode();
        status_message = "Switched mode";
    }

    void generateDataForMode() {
        switch(current_mode) {
            case VisualizationMode::ARRAY_SORT:
            case VisualizationMode::ARRAY_SEARCH:
                generateRandomData(data.size() > 0 ? data.size() : 50);
                break;
            case VisualizationMode::GRAPH:
                setupGraph(graph_size);
                break;
            case VisualizationMode::BST:
                bst_root = nullptr;
                for(int i = 0; i < 15; i++) {
                    bstInsert(rand() % 100);
                }
                break;
            case VisualizationMode::HASH_TABLE:
                hash_table.clear();
                hash_table.resize(HASH_TABLE_SIZE);
                for(int i = 0; i < 8; i++) {
                    hashInsert(rand() % 100);
                }
                break;
            default:
                break;
        }
    }

    void resizeData(int size) {
        if (current_mode == VisualizationMode::GRAPH) {
            graph_size = size / 10; // Scale appropriately for graphs
            setupGraph(graph_size);
        } else {
            generateRandomData(size);
        }
    }

    void generatePattern(DataPattern pattern) {
        int size = data.size();
        data.clear();
        data.resize(size);

        switch(pattern) {
            case DataPattern::RANDOM:
                generateRandomData(size);
                break;

            case DataPattern::SORTED:
                for(int i = 0; i < size; i++) {
                    data[i] = 10 + i * (190 / size);
                }
                max_value = *max_element(data.begin(), data.end());
                original_data = data;
                status_message = "Generated sorted data";
                break;

            case DataPattern::REVERSE_SORTED:
                for(int i = 0; i < size; i++) {
                    data[i] = 200 - i * (190 / size);
                }
                max_value = *max_element(data.begin(), data.end());
                original_data = data;
                status_message = "Generated reverse sorted data";
                break;

            case DataPattern::NEARLY_SORTED:
                {
                    for(int i = 0; i < size; i++) {
                        data[i] = 10 + i * (190 / size);
                    }
                    // Swap a few random pairs
                    random_device rd;
                    mt19937 gen(rd());
                    for(int i = 0; i < size / 10; i++) {
                        int idx1 = uniform_int_distribution<>(0, size-1)(gen);
                        int idx2 = uniform_int_distribution<>(0, size-1)(gen);
                        swap(data[idx1], data[idx2]);
                    }
                    max_value = *max_element(data.begin(), data.end());
                    original_data = data;
                    status_message = "Generated nearly sorted data";
                    break;
                }

            case DataPattern::IDENTICAL:
                fill(data.begin(), data.end(), 100);
                max_value = 100;
                original_data = data;
                status_message = "Generated identical values";
                break;

            default:
                generateRandomData(size);
                break;
        }
    }

    void handleEvents() {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePressed->button == sf::Mouse::Button::Left) {
                    for (auto& button : buttons) {
                        if (button.isMouseOver(window)) {
                            button.action();
                            break;
                        }
                    }
                    for (auto& button : dynamic_buttons) {
                        if (button.isMouseOver(window)) {
                            button.action();
                            break;
                        }
                    }
                }
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    is_sorting = false;
                    paused = false;
                } else if (keyPressed->code == sf::Keyboard::Key::Space) {
                    if (step_by_step_mode && is_sorting) {
                        paused = !paused;
                    } else {
                        is_sorting = !is_sorting;
                    }
                } else if (keyPressed->code == sf::Keyboard::Key::R && !is_sorting) {
                    data = original_data;
                    status_message = "Reset to original data";
                } else if (keyPressed->code == sf::Keyboard::Key::F11) {
                    // Toggle fullscreen (simplified - would need window recreation for true fullscreen)
                    zoom_level = (zoom_level == 1.0f) ? 1.2f : 1.0f;
                } else if (keyPressed->code == sf::Keyboard::Key::I) {
                    show_info_panel = !show_info_panel;
                } else if (keyPressed->code == sf::Keyboard::Key::C) {
                    show_code_panel = !show_code_panel;
                } else if (keyPressed->code == sf::Keyboard::Key::S) {
                    saveScreenshot();
                } else if (keyPressed->code == sf::Keyboard::Key::Right && step_by_step_mode) {
                    paused = false; // Step forward
                }
            }
            else if (const auto* mouseWheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                // Zoom with mouse wheel
                if (mouseWheel->delta > 0) {
                    zoom_level *= 1.1f;
                } else {
                    zoom_level *= 0.9f;
                }
                zoom_level = max(0.5f, min(3.0f, zoom_level));
            }
        }
    }

    void saveScreenshot() {
        // SFML 3.0 doesn't support texture capture from window
        // Using a simple message instead
        auto now = chrono::system_clock::now();
        auto time = chrono::system_clock::to_time_t(now);
        stringstream ss;
        ss << "screenshot_" << time << ".png";

        status_message = "Screenshot feature not available in SFML 3.0";
    }

    void draw() {
        window.clear(background_color);

        // Draw visualization area
        switch(current_mode) {
            case VisualizationMode::ARRAY_SORT:
            case VisualizationMode::ARRAY_SEARCH:
                drawBars();
                break;
            case VisualizationMode::GRAPH:
                drawGraph();
                break;
            case VisualizationMode::BST:
                drawBST();
                break;
            case VisualizationMode::HASH_TABLE:
                drawHashTable();
                break;
            default:
                drawBars();
                break;
        }

        // Draw UI elements
        drawUI();
        drawButtons();

        // Draw panels
        if (show_info_panel) {
            drawInfoPanel();
        }
        if (show_code_panel) {
            drawCodePanel();
        }

        window.display();
    }

    void drawBars() {
        if (data.empty()) return;

        float viz_x = 200.0f;
        float viz_y = 150.0f;
        float viz_width = show_info_panel || show_code_panel ? 800.0f : 1380.0f;
        float viz_height = 700.0f;

        // Draw visualization area background
        sf::RectangleShape viz_bg(sf::Vector2f(viz_width, viz_height));
        viz_bg.setPosition(sf::Vector2f(viz_x, viz_y));
        viz_bg.setFillColor(sf::Color(0, 0, 0, 50));
        viz_bg.setOutlineColor(text_color);
        viz_bg.setOutlineThickness(1);
        window.draw(viz_bg);

        float bar_width = viz_width / static_cast<float>(data.size());

        for (size_t i = 0; i < data.size(); i++) {
            float bar_height = (static_cast<float>(data[i]) / static_cast<float>(max_value)) * viz_height;

            sf::RectangleShape bar;
            bar.setSize(sf::Vector2f(bar_width - 1, bar_height));
            bar.setPosition(sf::Vector2f(viz_x + i * bar_width, viz_y + viz_height - bar_height));

            // Color based on state
            if (static_cast<int>(i) == highlight1) {
                bar.setFillColor(highlight_color);
            } else if (static_cast<int>(i) == highlight2) {
                bar.setFillColor(comparing_color);
            } else if (static_cast<int>(i) == highlight3) {
                bar.setFillColor(sf::Color(150, 255, 150));
            } else if (find(highlight_range.begin(), highlight_range.end(), i) != highlight_range.end()) {
                bar.setFillColor(sf::Color(100, 200, 255));
            } else {
                bar.setFillColor(bar_color);
            }

            window.draw(bar);
        }
    }

    void drawUI() {
        if (!font_loaded) return;

        // Title
        sf::Text title(font, "Algorithm Visualizer Pro");
        title.setCharacterSize(28);
        title.setFillColor(text_color);
        title.setStyle(sf::Text::Bold);
        title.setPosition(sf::Vector2f(800, 10));
        sf::FloatRect titleBounds = title.getLocalBounds();
        title.setPosition(sf::Vector2f(800 - titleBounds.size.x/2, 10));
        window.draw(title);

        // Algorithm name
        sf::Text algo(font, "Algorithm: " + current_algorithm);
        algo.setCharacterSize(20);
        algo.setFillColor(text_color);
        algo.setPosition(sf::Vector2f(200, 110));
        window.draw(algo);

        // Status message
        sf::Text status(font, status_message);
        status.setCharacterSize(16);
        status.setFillColor(sf::Color(200, 200, 200));
        status.setPosition(sf::Vector2f(200, 135));
        window.draw(status);

        // Statistics
        if (is_sorting || comparisons > 0) {
            stringstream stats;
            stats << "Comparisons: " << comparisons << " | Swaps: " << swaps << " | Array Accesses: " << array_accesses;

            auto end_time = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
            stats << " | Time: " << duration.count() << "ms";

            sf::Text statsText(font, stats.str());
            statsText.setCharacterSize(16);
            statsText.setFillColor(sf::Color(150, 200, 255));
            statsText.setPosition(sf::Vector2f(200, 860));
            window.draw(statsText);
        }

        // Controls help
        if (!is_sorting) {
            sf::Text controls(font, "Controls: Space=Pause | R=Reset | ESC=Stop | I=Info | C=Code | S=Screenshot | F11=Zoom");
            controls.setCharacterSize(12);
            controls.setFillColor(sf::Color(150, 150, 150));
            controls.setPosition(sf::Vector2f(200, 880));
            window.draw(controls);
        }

        // Step mode indicator
        if (step_by_step_mode && is_sorting) {
            string mode_text = paused ? "STEP MODE - Press SPACE or → for next step" : "STEP MODE - Running...";
            sf::Text stepMode(font, mode_text);
            stepMode.setCharacterSize(18);
            stepMode.setFillColor(sf::Color(255, 200, 50));
            stepMode.setPosition(sf::Vector2f(500, 860));
            window.draw(stepMode);
        }
    }

    void drawButtons() {
        for (auto& button : buttons) {
            if (!button.visible) continue;

            if (button.isMouseOver(window) && button.enabled) {
                button.shape.setFillColor(button_hover_color);
            } else {
                button.shape.setFillColor(button.enabled ? button_color : sf::Color(30, 30, 30));
            }

            window.draw(button.shape);
            window.draw(button.text);
        }

        for (auto& button : dynamic_buttons) {
            if (!button.visible) continue;

            if (button.isMouseOver(window) && button.enabled) {
                button.shape.setFillColor(button_hover_color);
            } else {
                button.shape.setFillColor(button.enabled ? button_color : sf::Color(30, 30, 30));
            }

            window.draw(button.shape);
            window.draw(button.text);
        }
    }

    void drawInfoPanel() {
        if (!font_loaded || algorithm_info_map.find(current_algorithm) == algorithm_info_map.end()) return;

        float panel_x = 1020;
        float panel_y = 150;
        float panel_width = 560;
        float panel_height = show_code_panel ? 330 : 700;

        // Panel background
        sf::RectangleShape panel(sf::Vector2f(panel_width, panel_height));
        panel.setPosition(sf::Vector2f(panel_x, panel_y));
        panel.setFillColor(panel_bg_color);
        panel.setOutlineColor(text_color);
        panel.setOutlineThickness(2);
        window.draw(panel);

        const auto& info = algorithm_info_map[current_algorithm];
        float text_y = panel_y + 15;
        float line_height = 25;

        // Title
        sf::Text title(font, "Algorithm Information");
        title.setCharacterSize(22);
        title.setFillColor(text_color);
        title.setStyle(sf::Text::Bold);
        title.setPosition(sf::Vector2f(panel_x + 15, text_y));
        window.draw(title);
        text_y += 40;

        // Algorithm name
        sf::Text name(font, info.name);
        name.setCharacterSize(18);
        name.setFillColor(highlight_color);
        name.setStyle(sf::Text::Bold);
        name.setPosition(sf::Vector2f(panel_x + 15, text_y));
        window.draw(name);
        text_y += 35;

        // Description
        sf::Text desc(font, info.description);
        desc.setCharacterSize(14);
        desc.setFillColor(text_color);
        desc.setPosition(sf::Vector2f(panel_x + 15, text_y));
        window.draw(desc);
        text_y += 30;

        // Complexity info
        auto drawComplexityLine = [&](const string& label, const string& value, sf::Color color) {
            sf::Text labelText(font, label);
            labelText.setCharacterSize(14);
            labelText.setFillColor(sf::Color(180, 180, 180));
            labelText.setStyle(sf::Text::Bold);
            labelText.setPosition(sf::Vector2f(panel_x + 15, text_y));
            window.draw(labelText);

            sf::Text valueText(font, value);
            valueText.setCharacterSize(14);
            valueText.setFillColor(color);
            valueText.setPosition(sf::Vector2f(panel_x + 180, text_y));
            window.draw(valueText);
            text_y += line_height;
        };

        drawComplexityLine("Time Complexity:", info.timeComplexity, comparing_color);
        drawComplexityLine("Space Complexity:", info.spaceComplexity, sf::Color(150, 255, 150));
        drawComplexityLine("Best Case:", info.bestCase, sf::Color(100, 255, 100));
        drawComplexityLine("Worst Case:", info.worstCase, sf::Color(255, 150, 150));
        if (!info.stable.empty()) {
            drawComplexityLine("Stable:", info.stable, text_color);
        }

        text_y += 15;

        // Current statistics
        if (is_sorting || comparisons > 0) {
            sf::Text statsTitle(font, "Current Run Statistics:");
            statsTitle.setCharacterSize(16);
            statsTitle.setFillColor(text_color);
            statsTitle.setStyle(sf::Text::Bold);
            statsTitle.setPosition(sf::Vector2f(panel_x + 15, text_y));
            window.draw(statsTitle);
            text_y += 30;

            stringstream ss;
            ss << "Comparisons: " << comparisons;
            drawComplexityLine("", ss.str(), comparing_color);

            ss.str("");
            ss << "Swaps: " << swaps;
            drawComplexityLine("", ss.str(), highlight_color);

            ss.str("");
            ss << "Array Accesses: " << array_accesses;
            drawComplexityLine("", ss.str(), sf::Color(150, 200, 255));

            auto end_time = chrono::high_resolution_clock::now();
            auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
            ss.str("");
            ss << "Time: " << duration.count() << " ms";
            drawComplexityLine("", ss.str(), sf::Color(200, 200, 100));
        }
    }

    void drawCodePanel() {
        if (!font_loaded || algorithm_info_map.find(current_algorithm) == algorithm_info_map.end()) return;

        float panel_x = 1020;
        float panel_y = 150;
        if (show_info_panel) {
            panel_y = 490;  // 150 + 330 (info panel height) + 10 (spacing)
        }
        float panel_width = 560;
        float panel_height = show_info_panel ? 360 : 700;

        // Panel background
        sf::RectangleShape panel(sf::Vector2f(panel_width, panel_height));
        panel.setPosition(sf::Vector2f(panel_x, panel_y));
        panel.setFillColor(sf::Color(15, 15, 20));
        panel.setOutlineColor(text_color);
        panel.setOutlineThickness(2);
        window.draw(panel);

        const auto& info = algorithm_info_map[current_algorithm];
        float text_y = panel_y + 15;

        // Title
        sf::Text title(font, "Pseudocode");
        title.setCharacterSize(20);
        title.setFillColor(text_color);
        title.setStyle(sf::Text::Bold);
        title.setPosition(sf::Vector2f(panel_x + 15, text_y));
        window.draw(title);
        text_y += 35;

        // Pseudocode
        sf::Text code(font, info.pseudocode);
        code.setCharacterSize(12);
        code.setFillColor(sf::Color(100, 255, 150));
        code.setPosition(sf::Vector2f(panel_x + 15, text_y));
        code.setLineSpacing(1.3f);
        window.draw(code);
    }

public:
    void run() {
        while (window.isOpen()) {
            handleEvents();

            if (is_sorting && !paused) {
                stepSort();
                if (step_by_step_mode) {
                    paused = true;
                }
            }

            draw();
            this_thread::sleep_for(chrono::milliseconds(16));
        }
    }

    void generateRandomData(int size) {
        data.clear();
        data.resize(size);

        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> distrib(10, 200);

        for (int i = 0; i < size; i++) {
            data[i] = distrib(gen);
        }

        original_data = data;
        max_value = *max_element(data.begin(), data.end());

        status_message = "Generated " + to_string(size) + " random elements";
    }

    void setupGraph(int size = 10) {
        graph_size = size;
        graph.clear();
        graph.resize(size);
        weighted_graph.clear();
        weighted_graph.resize(size);
        visited.resize(size);
        distances.resize(size);
        parent.resize(size);
        traversal_order.clear();
        all_edges.clear();
        mst_edges.clear();

        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<> prob(0.0, 1.0);
        uniform_int_distribution<> weight_dist(1, 20);

        // Create a connected graph
        for (int i = 0; i < size; i++) {
            graph[i].clear();
            weighted_graph[i].clear();
            visited[i] = false;
            distances[i] = numeric_limits<int>::max();
            parent[i] = -1;
        }

        // Add random edges
        for (int i = 0; i < size; i++) {
            for (int j = i + 1; j < size; j++) {
                if (prob(gen) < 0.25) {
                    int weight = weight_dist(gen);
                    graph[i].push_back(j);
                    graph[j].push_back(i);
                    weighted_graph[i].push_back({j, weight});
                    weighted_graph[j].push_back({i, weight});
                    all_edges.push_back({i, j, weight});
                }
            }
        }

        // Ensure connectivity with spanning tree
        for (int i = 1; i < size; i++) {
            int parent = uniform_int_distribution<>(0, i-1)(gen);
            int weight = weight_dist(gen);
            graph[i].push_back(parent);
            graph[parent].push_back(i);
            weighted_graph[i].push_back({parent, weight});
            weighted_graph[parent].push_back({i, weight});
            all_edges.push_back({min(i, parent), max(i, parent), weight});
        }

        is_weighted_graph = true;
        status_message = "Generated graph with " + to_string(size) + " nodes";
    }

    void ensureWeightedGraph() {
        if (!is_weighted_graph || weighted_graph.empty()) {
            setupGraph(graph_size);
        }
    }

    void drawGraph() {
        if (graph.empty()) return;

        float viz_x = 250.0f;
        float viz_y = 200.0f;
        float viz_width = show_info_panel || show_code_panel ? 700.0f : 1300.0f;
        float viz_height = 600.0f;

        // Draw background
        sf::RectangleShape viz_bg(sf::Vector2f(viz_width, viz_height));
        viz_bg.setPosition(sf::Vector2f(viz_x, viz_y));
        viz_bg.setFillColor(sf::Color(0, 0, 0, 50));
        viz_bg.setOutlineColor(text_color);
        viz_bg.setOutlineThickness(1);
        window.draw(viz_bg);

        float center_x = viz_x + viz_width / 2;
        float center_y = viz_y + viz_height / 2;
        float radius = min(viz_width, viz_height) / 2 - 60;

        vector<sf::Vector2f> node_positions(graph_size);

        // Calculate node positions in a circle
        for (int i = 0; i < graph_size; i++) {
            float angle = 2 * M_PI * i / graph_size - M_PI / 2;
            node_positions[i] = sf::Vector2f(
                center_x + radius * cos(angle),
                center_y + radius * sin(angle)
            );
        }

        // Draw edges
        if (is_weighted_graph) {
            set<pair<int,int>> drawn_edges;
            for (int i = 0; i < graph_size; i++) {
                for (const auto& [neighbor, weight] : weighted_graph[i]) {
                    if (i < neighbor && drawn_edges.find({i, neighbor}) == drawn_edges.end()) {
                        bool is_mst_edge = false;
                        for (const auto& mst_edge : mst_edges) {
                            if ((mst_edge.u == i && mst_edge.v == neighbor) ||
                                (mst_edge.u == neighbor && mst_edge.v == i)) {
                                is_mst_edge = true;
                                break;
                            }
                        }

                        sf::Color edge_color = is_mst_edge ? highlight_color : sf::Color(100, 100, 120);
                        float thickness = is_mst_edge ? 3.0f : 1.0f;

                        sf::Vertex line[] = {
                            sf::Vertex{node_positions[i], edge_color},
                            sf::Vertex{node_positions[neighbor], edge_color}
                        };
                        window.draw(line, 2, sf::PrimitiveType::Lines);

                        // Draw weight label
                        if (font_loaded) {
                            sf::Vector2f mid_point = (node_positions[i] + node_positions[neighbor]) / 2.0f;
                            sf::Text weight_text(font, to_string(weight));
                            weight_text.setCharacterSize(11);
                            weight_text.setFillColor(sf::Color::White);
                            sf::FloatRect bounds = weight_text.getLocalBounds();
                            weight_text.setPosition(sf::Vector2f(mid_point.x - bounds.size.x/2, mid_point.y - bounds.size.y/2));

                            // Background for weight
                            sf::RectangleShape label_bg(sf::Vector2f(bounds.size.x + 6, bounds.size.y + 6));
                            label_bg.setPosition(sf::Vector2f(mid_point.x - bounds.size.x/2 - 3, mid_point.y - bounds.size.y/2 - 3));
                            label_bg.setFillColor(background_color);
                            window.draw(label_bg);
                            window.draw(weight_text);
                        }

                        drawn_edges.insert({i, neighbor});
                    }
                }
            }
        } else {
            for (int i = 0; i < graph_size; i++) {
                for (int neighbor : graph[i]) {
                    if (i < neighbor) {
                        sf::Vertex line[] = {
                            sf::Vertex{node_positions[i], sf::Color(100, 100, 120)},
                            sf::Vertex{node_positions[neighbor], sf::Color(100, 100, 120)}
                        };
                        window.draw(line, 2, sf::PrimitiveType::Lines);
                    }
                }
            }
        }

        // Draw nodes
        for (int i = 0; i < graph_size; i++) {
            sf::CircleShape node(20);
            node.setOrigin(sf::Vector2f(20, 20));
            node.setPosition(node_positions[i]);

            if (i == highlight1) {
                node.setFillColor(highlight_color);
            } else if (visited[i]) {
                node.setFillColor(comparing_color);
            } else {
                node.setFillColor(bar_color);
            }

            node.setOutlineThickness(2);
            node.setOutlineColor(sf::Color::White);
            window.draw(node);

            // Draw node number
            if (font_loaded) {
                string label = to_string(i);
                if (distances[i] != numeric_limits<int>::max() && current_algorithm == "Dijkstra") {
                    label += "\n" + to_string(distances[i]);
                }

                sf::Text nodeText(font, label);
                nodeText.setCharacterSize(12);
                nodeText.setFillColor(sf::Color::White);
                sf::FloatRect textBounds = nodeText.getLocalBounds();
                nodeText.setPosition(sf::Vector2f(
                    node_positions[i].x - textBounds.size.x / 2,
                    node_positions[i].y - textBounds.size.y / 2
                ));
                window.draw(nodeText);
            }
        }

        // Draw traversal order
        if (font_loaded && !traversal_order.empty()) {
            string order = "Traversal Order: ";
            for (size_t i = 0; i < min(traversal_order.size(), size_t(15)); i++) {
                order += to_string(traversal_order[i]);
                if (i < traversal_order.size() - 1) order += " → ";
            }
            if (traversal_order.size() > 15) order += "...";

            sf::Text orderText(font, order);
            orderText.setCharacterSize(14);
            orderText.setFillColor(text_color);
            orderText.setPosition(sf::Vector2f(viz_x + 10, viz_y + viz_height + 10));
            window.draw(orderText);
        }
    }

    // BST implementation
    void bstInsert(int value) {
        // Implementation simplified for brevity
        status_message = "BST Insert: " + to_string(value);
    }

    void drawBST() {
        if (!font_loaded) return;

        float viz_x = 250.0f;
        float viz_y = 200.0f;
        float viz_width = show_info_panel || show_code_panel ? 700.0f : 1300.0f;
        float viz_height = 600.0f;

        sf::RectangleShape viz_bg(sf::Vector2f(viz_width, viz_height));
        viz_bg.setPosition(sf::Vector2f(viz_x, viz_y));
        viz_bg.setFillColor(sf::Color(0, 0, 0, 50));
        viz_bg.setOutlineColor(text_color);
        viz_bg.setOutlineThickness(1);
        window.draw(viz_bg);

        sf::Text placeholder(font, "Binary Search Tree Visualization");
        placeholder.setCharacterSize(24);
        placeholder.setFillColor(text_color);
        placeholder.setPosition(sf::Vector2f(viz_x + viz_width/2 - 200, viz_y + viz_height/2));
        window.draw(placeholder);
    }

    // Hash table implementation
    void hashInsert(int key) {
        int hash_val = key % HASH_TABLE_SIZE;
        hash_table[hash_val].push_back(key);
        status_message = "Inserted " + to_string(key) + " at index " + to_string(hash_val);
    }

    void drawHashTable() {
        if (!font_loaded) return;

        float viz_x = 250.0f;
        float viz_y = 200.0f;
        float viz_width = show_info_panel || show_code_panel ? 700.0f : 1300.0f;
        float viz_height = 600.0f;

        sf::RectangleShape viz_bg(sf::Vector2f(viz_width, viz_height));
        viz_bg.setPosition(sf::Vector2f(viz_x, viz_y));
        viz_bg.setFillColor(sf::Color(0, 0, 0, 50));
        viz_bg.setOutlineColor(text_color);
        viz_bg.setOutlineThickness(1);
        window.draw(viz_bg);

        float cell_height = viz_height / (HASH_TABLE_SIZE + 1);
        float cell_width = 150;

        // Draw table cells
        for (int i = 0; i < HASH_TABLE_SIZE; i++) {
            float y = viz_y + i * cell_height + 50;

            // Index cell
            sf::RectangleShape index_cell(sf::Vector2f(cell_width, cell_height - 5));
            index_cell.setPosition(sf::Vector2f(viz_x + 50, y));
            index_cell.setFillColor(button_color);
            index_cell.setOutlineColor(text_color);
            index_cell.setOutlineThickness(1);
            window.draw(index_cell);

            sf::Text index_text(font, to_string(i));
            index_text.setCharacterSize(16);
            index_text.setFillColor(text_color);
            sf::FloatRect bounds = index_text.getLocalBounds();
            index_text.setPosition(sf::Vector2f(viz_x + 50 + cell_width/2 - bounds.size.x/2, y + cell_height/2 - bounds.size.y/2));
            window.draw(index_text);

            // Value cells (chaining)
            float x_offset = 0;
            for (size_t j = 0; j < hash_table[i].size(); j++) {
                sf::RectangleShape value_cell(sf::Vector2f(cell_width, cell_height - 5));
                value_cell.setPosition(sf::Vector2f(viz_x + 50 + cell_width + 20 + x_offset, y));
                value_cell.setFillColor(bar_color);
                value_cell.setOutlineColor(highlight_color);
                value_cell.setOutlineThickness(2);
                window.draw(value_cell);

                sf::Text value_text(font, to_string(hash_table[i][j]));
                value_text.setCharacterSize(16);
                value_text.setFillColor(text_color);
                bounds = value_text.getLocalBounds();
                value_text.setPosition(sf::Vector2f(viz_x + 50 + cell_width + 20 + x_offset + cell_width/2 - bounds.size.x/2,
                                      y + cell_height/2 - bounds.size.y/2));
                window.draw(value_text);

                x_offset += cell_width + 10;

                if (j < hash_table[i].size() - 1) {
                    // Draw arrow
                    sf::Vertex arrow[] = {
                        sf::Vertex{sf::Vector2f(viz_x + 50 + cell_width + 10 + x_offset - cell_width - 5, y + cell_height/2), text_color},
                        sf::Vertex{sf::Vector2f(viz_x + 50 + cell_width + 15 + x_offset - cell_width, y + cell_height/2), text_color}
                    };
                    window.draw(arrow, 2, sf::PrimitiveType::Lines);
                }
            }
        }

        sf::Text title(font, "Hash Table (Chaining)");
        title.setCharacterSize(20);
        title.setFillColor(text_color);
        title.setPosition(sf::Vector2f(viz_x + 50, viz_y + 10));
        window.draw(title);
    }

private:
    // Sorting state variables
    string sort_type;
    size_t sort_i, sort_j, sort_k;
    bool sort_done;
    int search_target;
    int search_result;

    // Quick sort variables
    struct QuickSortFrame {
        int low, high, pivot;
        enum State { PARTITION, RECURSE_LEFT, RECURSE_RIGHT, DONE };
        State state;
    };
    stack<QuickSortFrame> quick_stack;
    int qs_partition_i, qs_partition_j, qs_pivot;
    bool qs_partitioning;

    // Merge sort variables
    vector<int> merge_temp;
    int merge_left, merge_mid, merge_right, merge_size;
    int merge_i, merge_j, merge_k;

    // Heap sort variables
    int heap_size;
    int heap_i, heap_parent, heap_left, heap_right, heap_largest;
    enum HeapState { BUILD_HEAP, EXTRACT, HEAPIFY, SWAP_ROOT, DONE };
    HeapState heap_state;

    // Shell sort variables
    int shell_gap;
    int shell_temp;

    // Selection sort variables
    int selection_min_idx;

    // Insertion sort variables
    int insertion_key;
    int insertion_k;

    // Jump search variables
    int jump_step;
    int jump_prev;

    // Cycle detection variables
    int cycle_check_node;
    vector<int> cycle_state;

    // Counting/Radix sort variables
    vector<int> count_array;
    vector<int> output_array;
    int radix_exp;
    int count_i;
    enum CountState { COUNT, ACCUMULATE, OUTPUT, COPY };
    CountState count_state;

    // Graph traversal variables
    queue<int> bfs_queue;
    stack<int> dfs_stack;
    int current_node;

    // Dijkstra variables
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> dijkstra_pq;

    // MST variables
    vector<int> mst_parent; // For union-find in Kruskal's
    vector<int> mst_rank;
    size_t mst_edge_index;

    // Topological sort variables
    vector<int> in_degree;
    queue<int> topo_queue;

    void startSort(const string& algorithm) {
        current_algorithm = algorithm;
        sort_type = algorithm;
        is_sorting = true;
        sort_done = false;
        comparisons = 0;
        swaps = 0;
        array_accesses = 0;
        sort_i = 0;
        sort_j = 0;
        sort_k = 0;
        highlight1 = highlight2 = highlight3 = -1;
        highlight_range.clear();
        start_time = chrono::high_resolution_clock::now();
        status_message = algorithm + " started...";

        // Initialize algorithm-specific variables
        if (algorithm == "Quick Sort") {
            qs_partitioning = false;
            while (!quick_stack.empty()) quick_stack.pop();
            QuickSortFrame initial = {0, static_cast<int>(data.size() - 1), 0, QuickSortFrame::PARTITION};
            quick_stack.push(initial);
        } else if (algorithm == "Merge Sort") {
            merge_temp.resize(data.size());
            merge_size = 1;
            merge_left = merge_mid = merge_right = 0;
            merge_i = merge_j = merge_k = 0;
        } else if (algorithm == "Heap Sort") {
            heap_size = data.size();
            heap_i = heap_size / 2 - 1;
            heap_state = BUILD_HEAP;
        } else if (algorithm == "Shell Sort") {
            shell_gap = data.size() / 2;
            sort_i = shell_gap;
            sort_j = sort_i;
            shell_temp = 0;
        } else if (algorithm == "Selection Sort") {
            selection_min_idx = 0;
        } else if (algorithm == "Insertion Sort") {
            insertion_key = 0;
            insertion_k = 0;
            sort_i = 1; // Insertion sort starts from index 1
        } else if (algorithm == "Counting Sort") {
            int max_val = *max_element(data.begin(), data.end());
            count_array.clear();
            count_array.resize(max_val + 1, 0);
            output_array.resize(data.size());
            count_i = 0;
            count_state = COUNT;
        } else if (algorithm == "Radix Sort") {
            int max_val = *max_element(data.begin(), data.end());
            radix_exp = 1;
            while (max_val / radix_exp > 0) {
                // Count passes needed
                radix_exp *= 10;
            }
            radix_exp = 1;
            count_i = 0;
        } else if (algorithm == "Linear Search" || algorithm == "Binary Search" ||
                   algorithm == "Jump Search" || algorithm == "Interpolation Search") {
            // For search, pick a random target
            if (!data.empty()) {
                search_target = data[rand() % data.size()];
                search_result = -1;
                status_message = algorithm + " for target: " + to_string(search_target);
            }
            if (algorithm == "Binary Search" || algorithm == "Jump Search" || algorithm == "Interpolation Search") {
                // These need sorted data
                sort(data.begin(), data.end());
            }
            sort_i = 0;
            sort_j = data.size() - 1;
            if (algorithm == "Jump Search") {
                jump_step = 0;
                jump_prev = 0;
            }
        } else if (algorithm == "BFS") {
            fill(visited.begin(), visited.end(), false);
            fill(distances.begin(), distances.end(), numeric_limits<int>::max());
            fill(parent.begin(), parent.end(), -1);
            traversal_order.clear();
            while (!bfs_queue.empty()) bfs_queue.pop();
            bfs_queue.push(0);
            visited[0] = true;
            distances[0] = 0;
            current_node = 0;
            status_message = "BFS: Explores level by level";
        } else if (algorithm == "DFS") {
            fill(visited.begin(), visited.end(), false);
            traversal_order.clear();
            while (!dfs_stack.empty()) dfs_stack.pop();
            dfs_stack.push(0);
            current_node = 0;
            status_message = "DFS: Explores depth-first";
        } else if (algorithm == "Dijkstra") {
            fill(visited.begin(), visited.end(), false);
            fill(distances.begin(), distances.end(), numeric_limits<int>::max());
            fill(parent.begin(), parent.end(), -1);
            traversal_order.clear();
            while (!dijkstra_pq.empty()) dijkstra_pq.pop();
            distances[0] = 0;
            dijkstra_pq.push({0, 0}); // {distance, node}
            status_message = "Dijkstra: Finding shortest paths from node 0";
        } else if (algorithm == "A* Search") {
            fill(visited.begin(), visited.end(), false);
            fill(distances.begin(), distances.end(), numeric_limits<int>::max());
            fill(parent.begin(), parent.end(), -1);
            traversal_order.clear();
            distances[0] = 0;
            status_message = "A*: Finding path from 0 to " + to_string(graph_size - 1);
        } else if (algorithm == "Kruskal's MST") {
            mst_edges.clear();
            sort(all_edges.begin(), all_edges.end());
            mst_parent.resize(graph_size);
            mst_rank.resize(graph_size, 0);
            for (int i = 0; i < graph_size; i++) {
                mst_parent[i] = i;
            }
            mst_edge_index = 0;
            status_message = "Kruskal's: Finding minimum spanning tree";
        } else if (algorithm == "Prim's MST") {
            mst_edges.clear();
            fill(visited.begin(), visited.end(), false);
            visited[0] = true;
            current_node = 0;
            status_message = "Prim's: Finding minimum spanning tree";
        } else if (algorithm == "Topological Sort") {
            in_degree.clear();
            in_degree.resize(graph_size, 0);
            for (int i = 0; i < graph_size; i++) {
                for (int neighbor : graph[i]) {
                    in_degree[neighbor]++;
                }
            }
            traversal_order.clear();
            while (!topo_queue.empty()) topo_queue.pop();
            for (int i = 0; i < graph_size; i++) {
                if (in_degree[i] == 0) {
                    topo_queue.push(i);
                }
            }
            status_message = "Topological Sort: Finding linear ordering";
        } else if (algorithm == "Cycle Detection") {
            fill(visited.begin(), visited.end(), false);
            traversal_order.clear();
            cycle_check_node = 0;
            cycle_state.clear();
            status_message = "Cycle Detection: Checking for cycles in graph";
        }
    }

    void stepSort() {
        if (sort_done) {
            finishSort();
            return;
        }

        // Route to appropriate step function
        if (sort_type == "Bubble Sort") {
            stepBubbleSort();
        } else if (sort_type == "Selection Sort") {
            stepSelectionSort();
        } else if (sort_type == "Insertion Sort") {
            stepInsertionSort();
        } else if (sort_type == "Quick Sort") {
            stepQuickSort();
        } else if (sort_type == "Merge Sort") {
            stepMergeSort();
        } else if (sort_type == "Heap Sort") {
            stepHeapSort();
        } else if (sort_type == "Shell Sort") {
            stepShellSort();
        } else if (sort_type == "Counting Sort") {
            stepCountingSort();
        } else if (sort_type == "Radix Sort") {
            stepRadixSort();
        } else if (sort_type == "Linear Search") {
            stepLinearSearch();
        } else if (sort_type == "Binary Search") {
            stepBinarySearch();
        } else if (sort_type == "Jump Search") {
            stepJumpSearch();
        } else if (sort_type == "Interpolation Search") {
            stepInterpolationSearch();
        } else if (sort_type == "BFS") {
            stepBFS();
        } else if (sort_type == "DFS") {
            stepDFS();
        } else if (sort_type == "Dijkstra") {
            stepDijkstra();
        } else if (sort_type == "A* Search") {
            stepAStar();
        } else if (sort_type == "Kruskal's MST") {
            stepKruskalMST();
        } else if (sort_type == "Prim's MST") {
            stepPrimMST();
        } else if (sort_type == "Topological Sort") {
            stepTopologicalSort();
        } else if (sort_type == "Cycle Detection") {
            stepCycleDetection();
        }

        this_thread::sleep_for(chrono::milliseconds(delay_ms));
    }

    // Sorting algorithm implementations
    void stepBubbleSort() {
        if (sort_i >= data.size()) {
            sort_done = true;
            return;
        }

        if (sort_j >= data.size() - sort_i - 1) {
            sort_i++;
            sort_j = 0;
            return;
        }

        highlight1 = sort_j;
        highlight2 = sort_j + 1;
        comparisons++;
        array_accesses += 2;

        if (data[sort_j] > data[sort_j + 1]) {
            swap(data[sort_j], data[sort_j + 1]);
            swaps++;
            array_accesses += 2;
        }

        sort_j++;
    }

    void stepSelectionSort() {
        if (sort_i >= data.size() - 1) {
            sort_done = true;
            return;
        }

        if (sort_j == sort_i) {
            selection_min_idx = sort_i;
        }

        if (sort_j >= data.size()) {
            if (selection_min_idx != sort_i) {
                swap(data[sort_i], data[selection_min_idx]);
                swaps++;
                array_accesses += 2;
            }
            sort_i++;
            sort_j = sort_i;
            return;
        }

        highlight1 = selection_min_idx;
        highlight2 = sort_j;
        comparisons++;
        array_accesses += 2;

        if (data[sort_j] < data[selection_min_idx]) {
            selection_min_idx = sort_j;
        }

        sort_j++;
    }

    void stepInsertionSort() {
        if (sort_i >= data.size()) {
            sort_done = true;
            return;
        }

        if (sort_j == 0) {
            insertion_key = data[sort_i];
            insertion_k = sort_i - 1;
            array_accesses++;
        }

        highlight1 = sort_i;
        highlight2 = insertion_k;

        if (insertion_k >= 0 && data[insertion_k] > insertion_key) {
            data[insertion_k + 1] = data[insertion_k];
            comparisons++;
            array_accesses += 2;
            swaps++;
            insertion_k--;
        } else {
            data[insertion_k + 1] = insertion_key;
            array_accesses++;
            sort_i++;
            sort_j = 0;
        }
    }

    void stepQuickSort() {
        if (quick_stack.empty()) {
            sort_done = true;
            return;
        }

        auto& frame = quick_stack.top();

        if (frame.state == QuickSortFrame::PARTITION) {
            if (!qs_partitioning) {
                // Initialize partition
                qs_pivot = data[frame.high];
                qs_partition_i = frame.low - 1;
                qs_partition_j = frame.low;
                qs_partitioning = true;
                array_accesses++;
            }

            if (qs_partition_j < frame.high) {
                highlight1 = qs_partition_j;
                highlight2 = frame.high;
                comparisons++;
                array_accesses++;

                if (data[qs_partition_j] < qs_pivot) {
                    qs_partition_i++;
                    swap(data[qs_partition_i], data[qs_partition_j]);
                    swaps++;
                    array_accesses += 2;
                }
                qs_partition_j++;
            } else {
                // Finalize partition
                swap(data[qs_partition_i + 1], data[frame.high]);
                swaps++;
                array_accesses += 2;
                frame.pivot = qs_partition_i + 1;
                frame.state = QuickSortFrame::RECURSE_LEFT;
                qs_partitioning = false;
            }
        } else if (frame.state == QuickSortFrame::RECURSE_LEFT) {
            if (frame.low < frame.pivot - 1) {
                QuickSortFrame left = {frame.low, frame.pivot - 1, 0, QuickSortFrame::PARTITION};
                quick_stack.push(left);
            }
            frame.state = QuickSortFrame::RECURSE_RIGHT;
        } else if (frame.state == QuickSortFrame::RECURSE_RIGHT) {
            if (frame.pivot + 1 < frame.high) {
                QuickSortFrame right = {frame.pivot + 1, frame.high, 0, QuickSortFrame::PARTITION};
                quick_stack.push(right);
            }
            frame.state = QuickSortFrame::DONE;
        } else {
            quick_stack.pop();
        }
    }

    void stepMergeSort() {
        if (merge_size >= static_cast<int>(data.size())) {
            sort_done = true;
            return;
        }

        if (merge_left >= static_cast<int>(data.size())) {
            merge_size *= 2;
            merge_left = 0;
            return;
        }

        merge_mid = min(merge_left + merge_size - 1, static_cast<int>(data.size()) - 1);
        merge_right = min(merge_left + merge_size * 2 - 1, static_cast<int>(data.size()) - 1);

        if (merge_i == merge_left && merge_j == merge_mid + 1 && merge_k == merge_left) {
            for (int i = merge_left; i <= merge_right; i++) {
                merge_temp[i] = data[i];
                array_accesses++;
            }
            merge_i = merge_left;
            merge_j = merge_mid + 1;
        }

        highlight1 = merge_i;
        highlight2 = merge_j;
        highlight_range.clear();
        for (int i = merge_left; i <= merge_right; i++) {
            highlight_range.push_back(i);
        }

        if (merge_k <= merge_right) {
            if (merge_i <= merge_mid && (merge_j > merge_right || merge_temp[merge_i] <= merge_temp[merge_j])) {
                data[merge_k] = merge_temp[merge_i];
                merge_i++;
                comparisons++;
                array_accesses += 2;
            } else if (merge_j <= merge_right) {
                data[merge_k] = merge_temp[merge_j];
                merge_j++;
                comparisons++;
                array_accesses += 2;
            }
            merge_k++;
            swaps++;
        } else {
            merge_left += merge_size * 2;
            merge_i = merge_left;
            merge_j = min(merge_left + merge_size, static_cast<int>(data.size()));
            merge_k = merge_left;
        }
    }

    void stepHeapSort() {
        if (heap_state == BUILD_HEAP) {
            if (heap_i < 0) {
                heap_i = heap_size - 1;
                heap_state = EXTRACT;
                return;
            }

            // Heapify step
            heap_parent = heap_i;
            heap_left = 2 * heap_i + 1;
            heap_right = 2 * heap_i + 2;
            heap_largest = heap_i;

            if (heap_left < heap_size && data[heap_left] > data[heap_largest]) {
                heap_largest = heap_left;
                comparisons++;
                array_accesses += 2;
            }
            if (heap_right < heap_size && data[heap_right] > data[heap_largest]) {
                heap_largest = heap_right;
                comparisons++;
                array_accesses += 2;
            }

            if (heap_largest != heap_i) {
                swap(data[heap_i], data[heap_largest]);
                swaps++;
                array_accesses += 2;
            }

            highlight1 = heap_i;
            highlight2 = heap_largest;
            heap_i--;
        } else if (heap_state == EXTRACT) {
            if (heap_i <= 0) {
                sort_done = true;
                return;
            }

            swap(data[0], data[heap_i]);
            swaps++;
            array_accesses += 2;
            highlight1 = 0;
            highlight2 = heap_i;
            heap_i--;
            heap_size--;
            heap_state = HEAPIFY;
            sort_j = 0;
        } else if (heap_state == HEAPIFY) {
            int i = sort_j;
            heap_left = 2 * i + 1;
            heap_right = 2 * i + 2;
            heap_largest = i;

            if (heap_left < heap_size && data[heap_left] > data[heap_largest]) {
                heap_largest = heap_left;
                comparisons++;
                array_accesses += 2;
            }
            if (heap_right < heap_size && data[heap_right] > data[heap_largest]) {
                heap_largest = heap_right;
                comparisons++;
                array_accesses += 2;
            }

            if (heap_largest != i) {
                swap(data[i], data[heap_largest]);
                swaps++;
                array_accesses += 2;
                sort_j = heap_largest;
            } else {
                heap_state = EXTRACT;
            }

            highlight1 = i;
            highlight2 = heap_largest;
        }
    }

    void stepShellSort() {
        if (shell_gap <= 0) {
            sort_done = true;
            return;
        }

        if (sort_i >= data.size()) {
            shell_gap /= 2;
            sort_i = shell_gap;
            sort_j = sort_i;
            return;
        }

        if (sort_j == sort_i) {
            shell_temp = data[sort_i];
            sort_k = sort_i;
            array_accesses++;
        }

        highlight1 = sort_k;
        highlight2 = sort_k - shell_gap;

        if (sort_k >= shell_gap && data[sort_k - shell_gap] > shell_temp) {
            data[sort_k] = data[sort_k - shell_gap];
            comparisons++;
            swaps++;
            array_accesses += 2;
            sort_k -= shell_gap;
        } else {
            data[sort_k] = shell_temp;
            array_accesses++;
            sort_i++;
            sort_j = sort_i;
        }
    }

    void stepCountingSort() {
        if (count_state == COUNT) {
            if (count_i >= data.size()) {
                count_i = 1;
                count_state = ACCUMULATE;
                return;
            }
            count_array[data[count_i]]++;
            array_accesses++;
            highlight1 = count_i;
            count_i++;
        } else if (count_state == ACCUMULATE) {
            if (count_i >= count_array.size()) {
                count_i = data.size() - 1;
                count_state = OUTPUT;
                return;
            }
            count_array[count_i] += count_array[count_i - 1];
            count_i++;
        } else if (count_state == OUTPUT) {
            if (count_i < 0) {
                count_i = 0;
                count_state = COPY;
                return;
            }
            output_array[count_array[data[count_i]] - 1] = data[count_i];
            count_array[data[count_i]]--;
            array_accesses += 2;
            highlight1 = count_i;
            count_i--;
        } else if (count_state == COPY) {
            if (count_i >= data.size()) {
                sort_done = true;
                return;
            }
            data[count_i] = output_array[count_i];
            array_accesses++;
            highlight1 = count_i;
            count_i++;
        }
    }

    void stepRadixSort() {
        // Simplified radix sort - performs counting sort on each digit
        int max_val = *max_element(data.begin(), data.end());
        if (radix_exp > max_val) {
            sort_done = true;
            return;
        }

        // Perform one step of counting sort for current digit
        stepCountingSort();

        if (sort_done) {
            radix_exp *= 10;
            sort_done = false;
            count_i = 0;
            count_state = COUNT;
            count_array.clear();
            count_array.resize(10, 0); // 10 digits
            output_array.resize(data.size());
        }
    }

    // Search algorithm implementations
    void stepLinearSearch() {
        if (sort_i >= data.size()) {
            sort_done = true;
            search_result = -1;
            status_message = "Target " + to_string(search_target) + " not found";
            return;
        }

        highlight1 = sort_i;
        comparisons++;
        array_accesses++;

        if (data[sort_i] == search_target) {
            search_result = sort_i;
            sort_done = true;
            status_message = "Found " + to_string(search_target) + " at index " + to_string(sort_i);
            return;
        }

        sort_i++;
    }

    void stepBinarySearch() {
        if (sort_i > sort_j) {
            sort_done = true;
            search_result = -1;
            status_message = "Target " + to_string(search_target) + " not found";
            return;
        }

        int mid = sort_i + (sort_j - sort_i) / 2;
        highlight1 = mid;
        highlight2 = sort_i;
        highlight3 = sort_j;
        comparisons++;
        array_accesses++;

        if (data[mid] == search_target) {
            search_result = mid;
            sort_done = true;
            status_message = "Found " + to_string(search_target) + " at index " + to_string(mid);
        } else if (data[mid] < search_target) {
            sort_i = mid + 1;
        } else {
            sort_j = mid - 1;
        }
    }

    void stepJumpSearch() {
        if (sort_i == 0) {
            jump_step = sqrt(data.size());
            jump_prev = 0;
        }

        if (jump_prev >= data.size()) {
            sort_done = true;
            search_result = -1;
            status_message = "Target " + to_string(search_target) + " not found";
            return;
        }

        if (data[min((int)sort_i, (int)data.size()-1)] < search_target) {
            jump_prev = sort_i;
            sort_i += jump_step;
            highlight1 = min((int)sort_i, (int)data.size()-1);
            comparisons++;
            array_accesses++;
        } else {
            // Linear search in block
            for (int i = jump_prev; i < min((int)sort_i, (int)data.size()); i++) {
                highlight2 = i;
                comparisons++;
                array_accesses++;
                if (data[i] == search_target) {
                    search_result = i;
                    sort_done = true;
                    status_message = "Found " + to_string(search_target) + " at index " + to_string(i);
                    return;
                }
            }
            sort_done = true;
            status_message = "Target " + to_string(search_target) + " not found";
        }
    }

    void stepInterpolationSearch() {
        if (sort_i > sort_j || search_target < data[sort_i] || search_target > data[sort_j]) {
            sort_done = true;
            search_result = -1;
            status_message = "Target " + to_string(search_target) + " not found";
            return;
        }

        // Interpolation formula
        int pos = sort_i + ((search_target - data[sort_i]) * (sort_j - sort_i)) /
                  (data[sort_j] - data[sort_i]);
        pos = max((int)sort_i, min((int)sort_j, pos));

        highlight1 = pos;
        highlight2 = sort_i;
        highlight3 = sort_j;
        comparisons++;
        array_accesses += 3;

        if (data[pos] == search_target) {
            search_result = pos;
            sort_done = true;
            status_message = "Found " + to_string(search_target) + " at index " + to_string(pos);
        } else if (data[pos] < search_target) {
            sort_i = pos + 1;
        } else {
            sort_j = pos - 1;
        }
    }

    // Graph algorithm implementations
    void stepBFS() {
        if (bfs_queue.empty()) {
            sort_done = true;
            return;
        }

        current_node = bfs_queue.front();
        bfs_queue.pop();
        traversal_order.push_back(current_node);
        highlight1 = current_node;

        for (int neighbor : graph[current_node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                distances[neighbor] = distances[current_node] + 1;
                parent[neighbor] = current_node;
                bfs_queue.push(neighbor);
                comparisons++;
            }
        }

        if (bfs_queue.empty()) {
            sort_done = true;
        }
    }

    void stepDFS() {
        if (dfs_stack.empty()) {
            sort_done = true;
            return;
        }

        current_node = dfs_stack.top();
        dfs_stack.pop();

        if (!visited[current_node]) {
            visited[current_node] = true;
            traversal_order.push_back(current_node);
            highlight1 = current_node;

            for (int i = graph[current_node].size() - 1; i >= 0; i--) {
                int neighbor = graph[current_node][i];
                if (!visited[neighbor]) {
                    dfs_stack.push(neighbor);
                    comparisons++;
                }
            }
        }

        if (dfs_stack.empty()) {
            sort_done = true;
        }
    }

    void stepDijkstra() {
        if (dijkstra_pq.empty()) {
            sort_done = true;
            return;
        }

        auto [dist, u] = dijkstra_pq.top();
        dijkstra_pq.pop();

        if (visited[u]) return;

        visited[u] = true;
        traversal_order.push_back(u);
        highlight1 = u;

        for (const auto& [v, weight] : weighted_graph[u]) {
            if (!visited[v] && distances[u] + weight < distances[v]) {
                distances[v] = distances[u] + weight;
                parent[v] = u;
                dijkstra_pq.push({distances[v], v});
                comparisons++;
            }
        }

        if (dijkstra_pq.empty()) {
            sort_done = true;
        }
    }

    void stepAStar() {
        // Simplified A* - uses Manhattan distance heuristic
        stepDijkstra(); // For visualization simplicity, using Dijkstra's approach
    }

    int findMSTParent(int node) {
        if (mst_parent[node] != node) {
            mst_parent[node] = findMSTParent(mst_parent[node]);
        }
        return mst_parent[node];
    }

    void unionMST(int u, int v) {
        int pu = findMSTParent(u);
        int pv = findMSTParent(v);

        if (mst_rank[pu] < mst_rank[pv]) {
            mst_parent[pu] = pv;
        } else if (mst_rank[pu] > mst_rank[pv]) {
            mst_parent[pv] = pu;
        } else {
            mst_parent[pv] = pu;
            mst_rank[pu]++;
        }
    }

    void stepKruskalMST() {
        if (mst_edge_index >= all_edges.size()) {
            sort_done = true;
            return;
        }

        const auto& edge = all_edges[mst_edge_index];
        int u = edge.u;
        int v = edge.v;

        highlight1 = u;
        highlight2 = v;

        if (findMSTParent(u) != findMSTParent(v)) {
            mst_edges.push_back(edge);
            unionMST(u, v);
            swaps++; // Count MST edges added
        }

        mst_edge_index++;
        comparisons++;

        if (mst_edges.size() == graph_size - 1) {
            sort_done = true;
        }
    }

    void stepPrimMST() {
        if (mst_edges.size() >= graph_size - 1) {
            sort_done = true;
            return;
        }

        // Find minimum weight edge from visited to unvisited
        int min_weight = numeric_limits<int>::max();
        int min_u = -1, min_v = -1;

        for (int u = 0; u < graph_size; u++) {
            if (!visited[u]) continue;
            for (const auto& [v, weight] : weighted_graph[u]) {
                if (!visited[v] && weight < min_weight) {
                    min_weight = weight;
                    min_u = u;
                    min_v = v;
                }
            }
        }

        if (min_v != -1) {
            visited[min_v] = true;
            mst_edges.push_back({min_u, min_v, min_weight});
            highlight1 = min_u;
            highlight2 = min_v;
            current_node = min_v;
            swaps++;
        } else {
            sort_done = true;
        }

        comparisons++;
    }

    void stepTopologicalSort() {
        if (topo_queue.empty()) {
            sort_done = true;
            return;
        }

        int node = topo_queue.front();
        topo_queue.pop();
        traversal_order.push_back(node);
        visited[node] = true;
        highlight1 = node;

        for (int neighbor : graph[node]) {
            in_degree[neighbor]--;
            if (in_degree[neighbor] == 0) {
                topo_queue.push(neighbor);
            }
        }

        comparisons++;
    }

    bool hasCycleDFS(int node, vector<int>& state) {
        // 0 = unvisited, 1 = visiting, 2 = visited
        state[node] = 1;

        for (int neighbor : graph[node]) {
            if (state[neighbor] == 1) {
                return true; // Back edge found
            }
            if (state[neighbor] == 0 && hasCycleDFS(neighbor, state)) {
                return true;
            }
        }

        state[node] = 2;
        return false;
    }

    void stepCycleDetection() {
        if (cycle_check_node == 0) {
            cycle_state.clear();
            cycle_state.resize(graph_size, 0);
        }

        if (cycle_check_node >= graph_size) {
            sort_done = true;
            status_message = "No cycle detected";
            return;
        }

        highlight1 = cycle_check_node;

        if (cycle_state[cycle_check_node] == 0) {
            if (hasCycleDFS(cycle_check_node, cycle_state)) {
                sort_done = true;
                status_message = "Cycle detected!";
                return;
            }
        }

        cycle_check_node++;
    }

    void finishSort() {
        auto end_time = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);

        if (is_graph_mode || current_mode == VisualizationMode::GRAPH) {
            if (current_algorithm.find("MST") != string::npos) {
                status_message = current_algorithm + " completed in " + to_string(duration.count()) +
                                "ms | MST edges: " + to_string(mst_edges.size());
            } else {
                status_message = current_algorithm + " completed in " + to_string(duration.count()) +
                                "ms | Visited " + to_string(traversal_order.size()) + " nodes";
            }
        } else if (current_mode == VisualizationMode::ARRAY_SEARCH) {
            status_message = current_algorithm + " completed in " + to_string(duration.count()) +
                            "ms | " + to_string(comparisons) + " comparisons";
        } else {
            status_message = current_algorithm + " completed in " + to_string(duration.count()) +
                            "ms | " + to_string(comparisons) + " comparisons | " + to_string(swaps) + " swaps";
        }

        is_sorting = false;
        paused = false;
        highlight1 = highlight2 = highlight3 = -1;
        highlight_range.clear();
        current_algorithm = "Completed";
    }
};

// Tree node implementation (placeholder for BST)
class TreeNode {
public:
    int value;
    shared_ptr<TreeNode> left;
    shared_ptr<TreeNode> right;

    TreeNode(int val) : value(val), left(nullptr), right(nullptr) {}
};

int main() {
    try {
        AlgorithmVisualizer visualizer;
        visualizer.run();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
