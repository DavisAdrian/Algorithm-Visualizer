# Algorithm Visualizer Pro

A comprehensive real-time interactive algorithm visualization tool built with C++ and SFML 3.0. Watch sorting algorithms, search algorithms, graph traversals, and data structures come to life with animated visualizations, step-by-step mode, real-time complexity analysis, and educational insights.

![Algorithm Visualizer Demo](https://img.shields.io/badge/C%2B%2B-17-blue.svg) ![SFML](https://img.shields.io/badge/SFML-3.0.1-green.svg) ![Platform](https://img.shields.io/badge/platform-macOS%20%7C%20Linux%20%7C%20Windows-lightgrey.svg) ![Algorithms](https://img.shields.io/badge/algorithms-20%2B-brightgreen.svg)

## Features

### 🔄 **Sorting Algorithms (9 total)**
- **Bubble Sort** - O(n²) comparison-based sorting
- **Selection Sort** - O(n²) in-place selection sorting
- **Insertion Sort** - O(n²) adaptive sorting algorithm
- **Quick Sort** - O(n log n) divide-and-conquer with proper partitioning ✨
- **Merge Sort** - O(n log n) guaranteed performance
- **Heap Sort** - O(n log n) heap-based sorting ✨
- **Shell Sort** - O(n log² n) gap-sequence sorting ✨
- **Counting Sort** - O(n+k) non-comparison sorting ✨
- **Radix Sort** - O(d×n) digit-by-digit sorting ✨

### 🔍 **Search Algorithms (4 total)** ✨
- **Linear Search** - O(n) sequential searching
- **Binary Search** - O(log n) divide-and-conquer on sorted data
- **Jump Search** - O(√n) block jumping search
- **Interpolation Search** - O(log log n) average, position-based search

### 🌐 **Graph Algorithms (8 total)**
**Traversal:**
- **BFS (Breadth-First Search)** - Level-by-level exploration
- **DFS (Depth-First Search)** - Depth-first exploration

**Shortest Path:**
- **Dijkstra's Algorithm** - Single-source shortest path with weights ✨
- **A* Search** - Heuristic pathfinding ✨

**Minimum Spanning Tree:**
- **Kruskal's Algorithm** - Edge-based MST with union-find ✨
- **Prim's Algorithm** - Vertex-based MST ✨

**Graph Analysis:**
- **Topological Sort** - Linear ordering of DAGs ✨
- **Cycle Detection** - Detects cycles using DFS ✨

### 🗂️ **Data Structures** ✨
- **Hash Table** - Chaining collision resolution visualization
- **Binary Search Tree** - BST operations (framework)
- **Heap** - Binary heap visualization (framework)

### 🎓 **Educational Features** ✨
- **Algorithm Info Panel** - Real-time complexity analysis
  - Time complexity (best, average, worst case)
  - Space complexity
  - Stability information
  - Current run statistics (comparisons, swaps, array accesses)
- **Code Panel** - Pseudocode display for each algorithm
- **Step-by-Step Mode** - Manual progression through algorithm
- **Live Performance Metrics** - Real-time execution statistics

### 🎮 **Interactive Controls**
**Mouse Controls:**
- Click buttons to select algorithms, change settings, and control execution
- Scroll wheel for zoom control ✨

**Keyboard Shortcuts:**
- `Space` - Pause/Resume algorithm (or step forward in step mode)
- `R` - Reset to original data
- `ESC` - Stop current algorithm
- `I` - Toggle Info Panel ✨
- `C` - Toggle Code Panel ✨
- `S` - Screenshot (displays message) ✨
- `F11` - Toggle zoom ✨
- `→` - Next step (in step-by-step mode) ✨

### ⚡ **Customization Options** ✨
**Visualization Modes:**
- Array Sort - Sorting algorithm visualization
- Array Search - Search algorithm visualization
- Graph - Graph algorithm visualization
- BST - Binary search tree operations
- Hash Table - Hash table with chaining

**Data Patterns:**
- Random - Randomly generated data
- Sorted - Already sorted data (best case)
- Reverse Sorted - Reverse sorted (worst case)
- Nearly Sorted - Mostly sorted with few swaps
- Identical - All identical values

**Data Size:**
- Arrays: 25, 50, 100, or 200 elements
- Graphs: 8, 10, 15, or 20 nodes (scaled appropriately)

**Animation Speed:**
- Slow (100ms delay)
- Medium (50ms delay)
- Fast (10ms delay)
- Ultra (1ms delay) ✨

**Visual Themes:** ✨
- Dark Blue (default)
- Dark Green
- Purple

### 🎨 **Visual Design**
- Modern 1600×900 window with responsive layout ✨
- Smooth 60 FPS animations
- **Array Visualization**: Multi-color highlighting (red=primary, yellow=secondary, green=tertiary)
- **Graph Visualization**: Circular layout with weighted edge labels
- **Hash Table**: Visual chaining with collision handling
- Dynamic panel resizing based on active features ✨
- Real-time performance metrics and traversal order display

## Screenshots

*Coming soon - Add screenshots of your visualizer in action*

## Installation

### Prerequisites

- **C++17** compatible compiler
- **CMake 3.10** or higher
- **SFML 3.0+** graphics library

### Platform-Specific Setup

#### macOS (using Homebrew)
```bash
# Install SFML
brew install sfml

# Clone the repository
git clone https://github.com/yourusername/algorithm-visualizer.git
cd algorithm-visualizer
```

#### Linux (Ubuntu/Debian)
```bash
# Install dependencies
sudo apt-get update
sudo apt-get install libsfml-dev cmake build-essential

# Clone the repository
git clone https://github.com/yourusername/algorithm-visualizer.git
cd algorithm-visualizer
```

#### Windows
1. Install [SFML 3.0+](https://www.sfml-dev.org/download.php)
2. Install [CMake](https://cmake.org/download/)
3. Clone the repository
4. Update CMakeLists.txt with your SFML path if needed

### Build and Run

```bash
# Make the build script executable (macOS/Linux)
chmod +x build.sh

# Build the project
./build.sh

# Run the visualizer
cd build
./AlgorithmVisualizer
```

### Manual Build (Alternative)
```bash
mkdir build
cd build
cmake ..
make
./AlgorithmVisualizer
```

## Usage

### Getting Started

1. Launch the application (starts in Array Sort mode)
2. **Select a visualization mode** from the top row buttons
3. **Choose an algorithm** from the dynamic button panel
4. **Customize your experience:**
   - Toggle Info Panel (I key) for complexity analysis
   - Toggle Code Panel (C key) for pseudocode
   - Enable Step Mode for manual control
   - Choose data patterns for different test cases
   - Select color theme

### Modes

**Array Sort Mode:**
- Select from 9 sorting algorithms
- Choose data patterns (Random, Sorted, Reversed, Nearly Sorted, Identical)
- Watch real-time comparisons and swaps

**Array Search Mode:**
- Test 4 search algorithms
- Automatically sorts data for Binary/Jump/Interpolation search
- Random target selection with visual feedback

**Graph Mode:**
- Explore 8 graph algorithms
- Weighted graph support with edge labels
- Visual representation of traversal order and distances

**BST Mode:**
- Binary search tree operations (framework)
- Insert, delete, and traversal operations

**Hash Table Mode:**
- Visualize hash table with chaining
- See collision resolution in action

### Controls Reference
| Control | Action |
|---------|--------|
| **Mouse** | Click buttons, scroll to zoom |
| `Space` | Pause/Resume (or step forward in step mode) |
| `→` | Next step (step-by-step mode) |
| `R` | Reset to original data |
| `ESC` | Stop current algorithm |
| `I` | Toggle Info Panel |
| `C` | Toggle Code Panel |
| `S` | Screenshot message |
| `F11` | Toggle zoom |

### Tips for Best Experience

1. **Use Step-by-Step Mode** for educational purposes - watch each operation individually
2. **Enable Info Panel** to see real-time complexity analysis and statistics
3. **Enable Code Panel** to follow along with the algorithm's pseudocode
4. **Try Different Data Patterns** to understand best/worst case scenarios
5. **Experiment with Graph Algorithms** using different graph sizes
6. **Use Slow Speed** for learning, Ultra for performance comparisons

## Technical Details

### Architecture
- **Language**: Modern C++17 with STL containers
- **Graphics**: SFML 3.0 for cross-platform rendering
- **Build System**: CMake for cross-platform compilation
- **Design Pattern**: Object-oriented with enum-based mode switching

### Performance
- **60 FPS** smooth animations
- **Real-time rendering** of up to 200 elements
- **Efficient step-based visualization** for all algorithms
- **Responsive UI** with dynamic button layouts

### Algorithm Implementation
All algorithms use **step-based iterative visualization**:
- State machines for complex algorithms (Quick Sort, Heap Sort)
- Proper algorithm implementations (no shortcuts)
- Real statistics tracking (comparisons, swaps, accesses)

### Font Handling
The application automatically detects and loads fonts:
1. Local project fonts (arial.ttf, DejaVuSans.ttf)
2. System fonts (macOS: /System/Library/Fonts, Linux: /usr/share/fonts, Windows: C:/Windows/Fonts)
3. Graceful fallback if unavailable

## Code Structure

```
algorithm-visualizer/
├── main.cpp              # Main application (2600+ lines)
├── CMakeLists.txt        # Build configuration
├── build.sh              # Build automation script
├── README.md             # This file
├── arial.ttf             # Font file (auto-copied to build)
└── build/                # Build directory (auto-generated)
    ├── AlgorithmVisualizer   # Executable
    └── arial.ttf             # Font file (copied)
```

## Algorithm Complexity

### Sorting Algorithms
| Algorithm | Time Complexity | Space | Stable | Notes |
|-----------|----------------|-------|--------|-------|
| Bubble Sort | O(n²) | O(1) | ✅ Yes | Simple, adaptive |
| Selection Sort | O(n²) | O(1) | ❌ No | Minimal swaps |
| Insertion Sort | O(n²) | O(1) | ✅ Yes | Good for nearly sorted |
| **Quick Sort** | O(n log n) avg | O(log n) | ❌ No | Proper partition implementation |
| Merge Sort | O(n log n) | O(n) | ✅ Yes | Guaranteed performance |
| **Heap Sort** | O(n log n) | O(1) | ❌ No | In-place |
| **Shell Sort** | O(n log² n) | O(1) | ❌ No | Gap sequence optimization |
| **Counting Sort** | O(n+k) | O(k) | ✅ Yes | Non-comparison |
| **Radix Sort** | O(d×n) | O(n+k) | ✅ Yes | Digit-by-digit |

### Search Algorithms
| Algorithm | Time Complexity | Space | Requirements |
|-----------|----------------|-------|--------------|
| Linear Search | O(n) | O(1) | None |
| Binary Search | O(log n) | O(1) | Sorted data |
| Jump Search | O(√n) | O(1) | Sorted data |
| Interpolation | O(log log n) avg | O(1) | Sorted, uniform data |

### Graph Algorithms
| Algorithm | Time | Space | Use Cases |
|-----------|------|-------|-----------|
| BFS | O(V + E) | O(V) | Shortest path (unweighted), level-order |
| DFS | O(V + E) | O(V) | Cycle detection, topological sort |
| **Dijkstra** | O((V+E) log V) | O(V) | Shortest path (weighted, non-negative) |
| **A*** | O((V+E) log V) | O(V) | Heuristic pathfinding |
| **Kruskal's MST** | O(E log E) | O(V) | Minimum spanning tree |
| **Prim's MST** | O(E log V) | O(V) | Minimum spanning tree |
| **Topological Sort** | O(V + E) | O(V) | DAG linear ordering |
| **Cycle Detection** | O(V + E) | O(V) | Find cycles in directed graphs |

*V = vertices, E = edges, k = range of input, d = number of digits*

## New in This Version ✨

### Major Improvements
1. **Fixed Quick Sort** - Proper partition-based implementation
2. **4 New Sorting Algorithms** - Heap, Shell, Counting, Radix
3. **4 Search Algorithms** - Complete search algorithm suite
4. **6 Advanced Graph Algorithms** - Dijkstra, A*, Kruskal, Prim, Topo Sort, Cycle Detection
5. **Educational Panels** - Info panel with complexity analysis, Code panel with pseudocode
6. **Step-by-Step Mode** - Manual progression for learning
7. **Data Patterns** - 5 preset patterns for testing
8. **Multiple Modes** - 5 visualization modes
9. **Visual Enhancements** - 3 color themes, zoom controls, dynamic layouts

## Contributing

Contributions are welcome! The following features are planned for future releases:

### Future Enhancements
- **Sound Effects** - Audio feedback for operations
- **Animation Recording** - Export to GIF/video
- **Side-by-side Comparison** - Run two algorithms simultaneously
- **Full BST/AVL/Red-Black Tree** - Complete tree visualizations
- **More Data Structures** - Trie, B-Tree, Skip List
- **Configuration Persistence** - Save/load settings
- **Custom Input** - Manual data entry
- **More Graph Layouts** - Force-directed, hierarchical

### Bug Reports
Please open an issue with:
- Operating system and version
- SFML version
- Steps to reproduce the bug
- Expected vs actual behavior

### Pull Requests
1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes
4. Push to the branch
5. Open a Pull Request

## Troubleshooting

### Common Issues

**"Could not load any font" warning**
- Ensure arial.ttf is in the project directory
- Check that fonts are being copied to build directory during cmake
- The application will still run but text may not display

**Build fails with SFML errors**
- Confirm SFML 3.0+ is installed (not SFML 2.x)
- Update CMake cache: `rm -rf build && mkdir build`
- Check CMakeLists.txt has correct SFML paths

**Window doesn't appear**
- Verify graphics drivers are up to date
- Run from terminal to see error messages
- Check if other SFML applications work

**Algorithms run too fast/slow**
- Use speed buttons: Slow (100ms), Med (50ms), Fast (10ms), Ultra (1ms)
- Enable step-by-step mode for full control
- Larger datasets naturally take longer

## Project Stats

- **Total Algorithms**: 21 (9 sorting, 4 search, 8 graph)
- **Visualization Modes**: 5
- **Data Patterns**: 5
- **Color Themes**: 3
- **Lines of Code**: 2600+
- **Supported Platforms**: macOS, Linux, Windows

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- **SFML Team** for the excellent multimedia library
- **Algorithm visualization community** for inspiration
- **Open source contributors** who make projects like this possible

## Author

Created with ❤️ by [Adrian Davis](https://davisadrian.github.io/Portfolio-site/)

---

**To revert to the original version:**
```bash
git checkout main
./build.sh
```

**Current branch:** `feature/algorithm-improvements`

---

⭐ **Star this repository if you found it helpful!** ⭐
