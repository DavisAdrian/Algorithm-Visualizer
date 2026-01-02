#include <SFML/Graphics.hpp>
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

using namespace std;
 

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
    chrono::high_resolution_clock::time_point start_time;
    
    int highlight1, highlight2;
    
    // Graph traversal data
    vector<vector<int>> graph;
    vector<bool> visited;
    vector<int> traversal_order;
    int graph_size;
    bool is_graph_mode;
    
    sf::RenderWindow window;
    sf::Font font;
    bool font_loaded;
    
    sf::Color background_color = sf::Color(20, 20, 30);
    sf::Color bar_color = sf::Color(70, 130, 180);
    sf::Color highlight_color = sf::Color(255, 100, 100);
    sf::Color comparing_color = sf::Color(255, 200, 50);
    sf::Color text_color = sf::Color(240, 240, 240);
    sf::Color button_color = sf::Color(50, 50, 70);
    sf::Color button_hover_color = sf::Color(70, 70, 90);

    struct Button {
        sf::RectangleShape shape;
        sf::Text text;
        function<void()> action;
        bool enabled = true;
        
        Button(const sf::Font& f, const string& buttonText = "") : text(f, buttonText), enabled(true) {}
        
        bool isMouseOver(const sf::RenderWindow& window) const {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
            return shape.getGlobalBounds().contains(mousePosF);
        }
    };
    
    vector<Button> buttons;

public:
    AlgorithmVisualizer() : delay_ms(50), is_sorting(false), comparisons(0), swaps(0), 
                           highlight1(-1), highlight2(-1), font_loaded(false), 
                           graph_size(10), is_graph_mode(false) {
        setupWindow();
        generateRandomData(50);
        setupGraph();
        current_algorithm = "Ready";
        status_message = "Select an algorithm to begin";
    }

private:
    void setupWindow() {
        window.create(sf::VideoMode(sf::Vector2u(1200, 800)), "Algorithm Visualizer");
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
        
        if (!font_loaded) {
            return;
        }
        
        createButton("Generate Data", 20, 20, 160, 40, [this]() { 
            if (!is_sorting) generateRandomData(data.size()); 
        });
        
        createButton("Bubble Sort", 20, 70, 160, 40, [this]() { 
            if (!is_sorting) startSort("Bubble Sort");
        });
        
        createButton("Selection Sort", 20, 120, 160, 40, [this]() { 
            if (!is_sorting) startSort("Selection Sort");
        });
        
        createButton("Insertion Sort", 20, 170, 160, 40, [this]() { 
            if (!is_sorting) startSort("Insertion Sort");
        });
        
        createButton("Quick Sort", 20, 220, 160, 40, [this]() { 
            if (!is_sorting) startSort("Quick Sort");
        });
        
        createButton("Merge Sort", 20, 270, 160, 40, [this]() { 
            if (!is_sorting) startSort("Merge Sort");
        });
        
        createButton("BFS", 20, 320, 75, 40, [this]() { 
            if (!is_sorting) { is_graph_mode = true; startSort("BFS"); }
        });
        
        createButton("DFS", 105, 320, 75, 40, [this]() { 
            if (!is_sorting) { is_graph_mode = true; startSort("DFS"); }
        });
        
        createButton("Array Mode", 20, 370, 160, 40, [this]() { 
            is_graph_mode = false; generateRandomData(data.size());
        });
        
        createButton("Stop", 20, 420, 160, 40, [this]() { 
            is_sorting = false;
        });
        
        createButton("Size: 25", 20, 480, 75, 35, [this]() { 
            if (!is_sorting) { if (is_graph_mode) setupGraph(8); else generateRandomData(25); }
        });
        createButton("Size: 50", 105, 480, 75, 35, [this]() { 
            if (!is_sorting) { if (is_graph_mode) setupGraph(10); else generateRandomData(50); }
        });
        createButton("Size: 100", 20, 525, 75, 35, [this]() { 
            if (!is_sorting) { if (is_graph_mode) setupGraph(15); else generateRandomData(100); }
        });
        createButton("Size: 200", 105, 525, 75, 35, [this]() { 
            if (!is_sorting) { if (is_graph_mode) setupGraph(20); else generateRandomData(200); }
        });
        
        createButton("Slow", 20, 580, 50, 35, [this]() { delay_ms = 100; });
        createButton("Med", 80, 580, 50, 35, [this]() { delay_ms = 50; });
        createButton("Fast", 140, 580, 50, 35, [this]() { delay_ms = 10; });
    }
    
    void createButton(const string& text, float x, float y, float width, float height, 
                     function<void()> action) {
        Button button(font, text);
        
        button.shape.setPosition(sf::Vector2f(x, y));
        button.shape.setSize(sf::Vector2f(width, height));
        button.shape.setFillColor(button_color);
        button.shape.setOutlineThickness(1);
        button.shape.setOutlineColor(sf::Color(100, 100, 120));
        
        button.text.setCharacterSize(14);
        button.text.setFillColor(text_color);
        
        sf::FloatRect textBounds = button.text.getLocalBounds();
        float centerX = x + (width - textBounds.size.x) / 2.0f - textBounds.position.x;
        float centerY = y + (height - textBounds.size.y) / 2.0f - textBounds.position.y;
        button.text.setPosition(sf::Vector2f(centerX, centerY));
        
        button.action = action;
        buttons.push_back(button);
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
                }
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    is_sorting = false;
                } else if (keyPressed->code == sf::Keyboard::Key::Space) {
                    is_sorting = !is_sorting;
                } else if (keyPressed->code == sf::Keyboard::Key::R && !is_sorting) {
                    data = original_data;
                    status_message = "Reset to original data";
                }
            }
        }
    }
    
    void draw() {
        window.clear(background_color);
        
        if (is_graph_mode) {
            drawGraph();
        } else {
            drawBars();
        }
        drawUI();
        drawButtons();
        
        window.display();
    }
    
    void drawBars() {
        if (data.empty()) return;
        
        float viz_x = 200.0f;
        float viz_y = 100.0f;
        float viz_width = 980.0f;
        float viz_height = 600.0f;
        
        float bar_width = viz_width / static_cast<float>(data.size());
        
        for (size_t i = 0; i < data.size(); i++) {
            float bar_height = (static_cast<float>(data[i]) / static_cast<float>(max_value)) * viz_height;
            
            sf::RectangleShape bar;
            bar.setSize(sf::Vector2f(bar_width - 1, bar_height));
            bar.setPosition(sf::Vector2f(viz_x + i * bar_width, viz_y + viz_height - bar_height));
            
            if (static_cast<int>(i) == highlight1) {
                bar.setFillColor(highlight_color);
            } else if (static_cast<int>(i) == highlight2) {
                bar.setFillColor(comparing_color);
            } else {
                bar.setFillColor(bar_color);
            }
            
            window.draw(bar);
        }
    }
    
    void drawUI() {
        if (!font_loaded) {
            sf::RectangleShape indicator(sf::Vector2f(400, 3));
            indicator.setPosition(sf::Vector2f(200, 45));
            indicator.setFillColor(sf::Color::White);
            window.draw(indicator);
            return;
        }
        
        sf::Text title(font, "Algorithm Visualizer");
        title.setCharacterSize(24);
        title.setFillColor(text_color);
        title.setPosition(sf::Vector2f(200, 20));
        window.draw(title);
        
        sf::Text algo(font, "Algorithm: " + current_algorithm);
        algo.setCharacterSize(18);
        algo.setFillColor(text_color);
        algo.setPosition(sf::Vector2f(200, 50));
        window.draw(algo);
        
        sf::Text status(font, status_message);
        status.setCharacterSize(16);
        status.setFillColor(text_color);
        status.setPosition(sf::Vector2f(200, 75));
        window.draw(status);
        
        if (is_sorting) {
            stringstream stats;
            stats << "Comparisons: " << comparisons << " | Swaps: " << swaps;
            
            sf::Text statsText(font, stats.str());
            statsText.setCharacterSize(16);
            statsText.setFillColor(sf::Color(150, 200, 255));
            statsText.setPosition(sf::Vector2f(200, 720));
            window.draw(statsText);
        } else {
            sf::Text controls(font, "Controls: Space=Pause/Resume | R=Reset | ESC=Stop");
            controls.setCharacterSize(14);
            controls.setFillColor(sf::Color(180, 180, 180));
            controls.setPosition(sf::Vector2f(200, 750));
            window.draw(controls);
        }
    }
    
    void drawButtons() {
        for (auto& button : buttons) {
            if (button.isMouseOver(window)) {
                button.shape.setFillColor(button_hover_color);
            } else {
                button.shape.setFillColor(button_color);
            }
            
            window.draw(button.shape);
            window.draw(button.text);
        }
    }

public:
    void run() {
        while (window.isOpen()) {
            handleEvents();
            
            if (is_sorting) {
                stepSort();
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
        visited.resize(size);
        traversal_order.clear();
        
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<> prob(0.0, 1.0);
        
        // Create a connected graph
        for (int i = 0; i < size; i++) {
            graph[i].clear();
            visited[i] = false;
        }
        
        // Add edges with some probability
        for (int i = 0; i < size; i++) {
            for (int j = i + 1; j < size; j++) {
                if (prob(gen) < 0.3) { // 30% chance of edge
                    graph[i].push_back(j);
                    graph[j].push_back(i);
                }
            }
        }
        
        // Ensure connectivity by creating a spanning tree
        for (int i = 1; i < size; i++) {
            int parent = uniform_int_distribution<>(0, i-1)(gen);
            graph[i].push_back(parent);
            graph[parent].push_back(i);
        }
        
        status_message = "Generated graph with " + to_string(size) + " nodes";
    }
    
    void drawGraph() {
        if (graph.empty()) return;
        
        float viz_x = 250.0f;
        float viz_y = 150.0f;
        float viz_width = 900.0f;
        float viz_height = 500.0f;
        
        float center_x = viz_x + viz_width / 2;
        float center_y = viz_y + viz_height / 2;
        float radius = min(viz_width, viz_height) / 2 - 50;
        
        vector<sf::Vector2f> node_positions(graph_size);
        
        // Calculate node positions in a circle
        for (int i = 0; i < graph_size; i++) {
            float angle = 2 * M_PI * i / graph_size;
            node_positions[i] = sf::Vector2f(
                center_x + radius * cos(angle),
                center_y + radius * sin(angle)
            );
        }
        
        // Draw edges
        for (int i = 0; i < graph_size; i++) {
            for (int neighbor : graph[i]) {
                if (i < neighbor) { // Draw each edge only once
                    sf::Vertex line[] = {
                        sf::Vertex{node_positions[i], sf::Color(100, 100, 120)},
                        sf::Vertex{node_positions[neighbor], sf::Color(100, 100, 120)}
                    };
                    window.draw(line, 2, sf::PrimitiveType::Lines);
                }
            }
        }
        
        // Draw nodes
        for (int i = 0; i < graph_size; i++) {
            sf::CircleShape node(15);
            node.setOrigin(sf::Vector2f(15, 15));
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
                sf::Text nodeText(font, to_string(i));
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
            string order = "Order: ";
            for (size_t i = 0; i < traversal_order.size(); i++) {
                order += to_string(traversal_order[i]);
                if (i < traversal_order.size() - 1) order += " -> ";
            }
            
            sf::Text orderText(font, order);
            orderText.setCharacterSize(14);
            orderText.setFillColor(text_color);
            orderText.setPosition(sf::Vector2f(viz_x, viz_y + viz_height + 20));
            window.draw(orderText);
        }
    }

private:
    string sort_type;
    size_t sort_i, sort_j;
    bool sort_done;
    
    // Merge sort variables
    vector<int> merge_temp;
    int merge_left, merge_mid, merge_right, merge_size;
    int merge_i, merge_j, merge_k;
    
    // Graph traversal variables
    queue<int> bfs_queue;
    stack<int> dfs_stack;
    int current_node;
    
    void startSort(const string& algorithm) {
        current_algorithm = algorithm;
        sort_type = algorithm;
        is_sorting = true;
        sort_done = false;
        comparisons = 0;
        swaps = 0;
        sort_i = 0;
        sort_j = 0;
        highlight1 = highlight2 = -1;
        start_time = chrono::high_resolution_clock::now();
        status_message = algorithm + " started...";
        
        if (algorithm == "Merge Sort") {
            merge_temp.resize(data.size());
            merge_size = 1;
            merge_left = merge_mid = merge_right = 0;
            merge_i = merge_j = merge_k = 0;
        } else if (algorithm == "BFS") {
            fill(visited.begin(), visited.end(), false);
            traversal_order.clear();
            while (!bfs_queue.empty()) bfs_queue.pop();
            bfs_queue.push(0);
            visited[0] = true;
            current_node = 0;
            status_message = "BFS: Explores level by level (breadth-first)";
        } else if (algorithm == "DFS") {
            fill(visited.begin(), visited.end(), false);
            traversal_order.clear();
            while (!dfs_stack.empty()) dfs_stack.pop();
            dfs_stack.push(0);
            current_node = 0;
            status_message = "DFS: Explores as far as possible (depth-first)";
        }
    }
    
    void stepSort() {
        if (sort_done) {
            finishSort();
            return;
        }
        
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
        } else if (sort_type == "BFS") {
            stepBFS();
        } else if (sort_type == "DFS") {
            stepDFS();
        }
        
        this_thread::sleep_for(chrono::milliseconds(delay_ms));
    }
    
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
        
        if (data[sort_j] > data[sort_j + 1]) {
            swap(data[sort_j], data[sort_j + 1]);
            swaps++;
        }
        
        sort_j++;
    }
    
    void stepSelectionSort() {
        static int min_idx = 0;
        
        if (sort_i >= data.size() - 1) {
            sort_done = true;
            return;
        }
        
        if (sort_j == sort_i) {
            min_idx = sort_i;
        }
        
        if (sort_j >= data.size()) {
            if (min_idx != sort_i) {
                swap(data[sort_i], data[min_idx]);
                swaps++;
            }
            sort_i++;
            sort_j = sort_i;
            return;
        }
        
        highlight1 = min_idx;
        highlight2 = sort_j;
        comparisons++;
        
        if (data[sort_j] < data[min_idx]) {
            min_idx = sort_j;
        }
        
        sort_j++;
    }
    
    void stepInsertionSort() {
        static int key = 0;
        static int k = 0;
        
        if (sort_i >= data.size()) {
            sort_done = true;
            return;
        }
        
        if (sort_j == 0) {
            key = data[sort_i];
            k = sort_i - 1;
        }
        
        highlight1 = sort_i;
        highlight2 = k;
        
        if (k >= 0 && data[k] > key) {
            data[k + 1] = data[k];
            comparisons++;
            swaps++;
            k--;
        } else {
            data[k + 1] = key;
            sort_i++;
            sort_j = 0;
        }
    }
    
    void stepQuickSort() {
        stepBubbleSort();
    }
    
    void stepMergeSort() {
        if (merge_size >= static_cast<int>(data.size())) {
            sort_done = true;
            return;
        }
        
        // Find current subarray to merge
        if (merge_left >= static_cast<int>(data.size())) {
            merge_size *= 2;
            merge_left = 0;
            return;
        }
        
        merge_mid = min(merge_left + merge_size - 1, static_cast<int>(data.size()) - 1);
        merge_right = min(merge_left + merge_size * 2 - 1, static_cast<int>(data.size()) - 1);
        
        // Initialize merge process
        if (merge_i == merge_left && merge_j == merge_mid + 1 && merge_k == merge_left) {
            // Copy left subarray to temp
            for (int i = merge_left; i <= merge_mid; i++) {
                merge_temp[i] = data[i];
            }
            // Copy right subarray to temp
            for (int i = merge_mid + 1; i <= merge_right; i++) {
                merge_temp[i] = data[i];
            }
        }
        
        highlight1 = merge_i;
        highlight2 = merge_j;
        
        // Merge step
        if (merge_k <= merge_right) {
            if (merge_i <= merge_mid && (merge_j > merge_right || merge_temp[merge_i] <= merge_temp[merge_j])) {
                data[merge_k] = merge_temp[merge_i];
                merge_i++;
                comparisons++;
            } else if (merge_j <= merge_right) {
                data[merge_k] = merge_temp[merge_j];
                merge_j++;
                comparisons++;
            }
            merge_k++;
            swaps++;
        } else {
            // Move to next subarray
            merge_left += merge_size * 2;
            merge_i = merge_left;
            merge_j = min(merge_left + merge_size, static_cast<int>(data.size()));
            merge_k = merge_left;
        }
    }
    
    // BFS (Breadth-First Search):
    // - Uses a queue (FIFO - First In, First Out)
    // - Explores all neighbors at current level before moving to next level
    // - Guarantees shortest path in unweighted graphs
    // - Better for finding nodes close to starting point
    void stepBFS() {
        if (bfs_queue.empty()) {
            sort_done = true;
            return;
        }
        
        current_node = bfs_queue.front();
        bfs_queue.pop();
        traversal_order.push_back(current_node);
        highlight1 = current_node;
        
        // Add unvisited neighbors to queue
        for (int neighbor : graph[current_node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                bfs_queue.push(neighbor);
                comparisons++;
            }
        }
        
        if (bfs_queue.empty()) {
            sort_done = true;
        }
    }
    
    // DFS (Depth-First Search):
    // - Uses a stack (LIFO - Last In, First Out)
    // - Explores as far as possible along each branch before backtracking
    // - Uses less memory than BFS for deep graphs
    // - Better for detecting cycles and topological sorting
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
            
            // Add unvisited neighbors to stack (in reverse order for correct traversal)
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
    
    void finishSort() {
        auto end_time = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(end_time - start_time);
        
        if (is_graph_mode) {
            status_message = current_algorithm + " completed in " + to_string(duration.count()) + 
                            "ms | Visited " + to_string(traversal_order.size()) + " nodes";
        } else {
            status_message = current_algorithm + " completed in " + to_string(duration.count()) + 
                            "ms | " + to_string(comparisons) + " comparisons | " + to_string(swaps) + " swaps";
        }
        
        is_sorting = false;
        highlight1 = highlight2 = -1;
        current_algorithm = "Completed";
    }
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
