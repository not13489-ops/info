#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <string>
using namespace sf;
using namespace std;

const unsigned int WORLD_WIDTH = 60;
const unsigned int WORLD_HEIGHT = 60;
const unsigned int CELL_SIZE = 15    ;
const Color LIVE_COLOR = Color::White;
const Color DEAD_COLOR = Color::Black;
const Color GRID_COLOR = Color::Red;

const vector<unsigned int> B_RULE = { 3 };
const vector<unsigned int> S_RULE = { 4, 5, 6, 7, 8 };

struct Point {
    bool is_live = false;
};

void initWorld(vector<vector<Point>>& world) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, 2);

    for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
        for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
            world[y][x].is_live = dis(gen) == 1;
        }
    }
}

void initWorldManual(vector<vector<Point>>& world) {
    for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
        for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
            world[y][x].is_live = false;
        }
    }

    int cx = WORLD_WIDTH / 2;
    int cy = WORLD_HEIGHT / 2;

    const vector<pair<int, int>> figure = {
        {-1,-1},{0,-1},{1,-1},{2,-1},
        {-1, 0},{0, 0},{1, 0},{2, 0},
        {-1, 1},{0, 1},{1, 1},{2, 1},
        {-1, 2},{0, 2},{1, 2},{2, 2},
        {0,-2},{1,-2},{-2, 0},{3, 1},{0, 3},{1, 3}
    };

    for (const auto& offset : figure) {
        int x = cx + offset.first;
        int y = cy + offset.second;
        if (x >= 0 && y >= 0 && x < WORLD_WIDTH && y < WORLD_HEIGHT) {
            world[y][x].is_live = true;
        }
    }
}

bool applyRule(bool isLive, unsigned int liveNeighbors) {
    const vector<unsigned int>& rule = isLive ? S_RULE : B_RULE;
    for (unsigned int n : rule) {
        if (n == liveNeighbors) {
            return true;
        }
    }
    return false;
}

void updateWorld(vector<vector<Point>>& world, const vector<vector<Point>>& prevWorld) {

    auto countLiveNeighbors = [&](unsigned int x, unsigned int y) -> unsigned int {
        unsigned int count = 0;
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                if (dx == 0 && dy == 0) continue;
                int nx = x + dx;
                int ny = y + dy;
                if (nx >= 0 && ny >= 0 && nx < WORLD_WIDTH && ny < WORLD_HEIGHT && prevWorld[ny][nx].is_live) {
                    ++count;
                }
            }
        }
        return count;
        };

    for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
        for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
            unsigned int liveNeighbors = countLiveNeighbors(x, y);
            world[y][x].is_live = applyRule(prevWorld[y][x].is_live, liveNeighbors);
        }
    }
}

bool worldsAreEqual(const vector<vector<Point>>& w1, const vector<vector<Point>>& w2) {
    for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
        for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
            if (w1[y][x].is_live != w2[y][x].is_live) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    RenderWindow window(VideoMode(WORLD_WIDTH * CELL_SIZE, WORLD_HEIGHT * CELL_SIZE), "Game of Life");

    vector<vector<Point>> world(WORLD_HEIGHT, vector<Point>(WORLD_WIDTH));
    vector<vector<Point>> prevWorld(WORLD_HEIGHT, vector<Point>(WORLD_WIDTH));

    initWorld(world);

    Font font;
    if (!font.loadFromFile("arial.ttf")) {
        return EXIT_FAILURE;
    }

    Text statusText;
    statusText.setFont(font);
    statusText.setCharacterSize(24);
    statusText.setFillColor(Color::Red);

    Clock clock;
    const Time updateInterval = seconds(0.2f);

    bool optimalDetected = false;
    bool showGrid = false;
    bool isPaused = false;

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }

            else if (event.type == Event::KeyPressed) {
                if (event.key.code == Keyboard::G) {
                    showGrid = !showGrid;
                }
                else if (event.key.code == Keyboard::P) {
                    isPaused = !isPaused;
                    if (isPaused) {
                        statusText.setString("Paused");
                    }
                }
                else if (event.key.code == Keyboard::R) {
                    initWorld(world);
                    isPaused = false;
                    optimalDetected = false;
                    statusText.setString("");
                }
            }
        }

        if (!isPaused && clock.getElapsedTime() >= updateInterval) {
            clock.restart();

            prevWorld = world;
            updateWorld(world, prevWorld);

            if (worldsAreEqual(world, prevWorld)) {
                statusText.setString("Optimal configuration detected");
                optimalDetected = true;
            }

            bool allDead = true;
            for (const auto& row : world) {
                for (const auto& cell : row) {
                    if (cell.is_live) {
                        allDead = false;
                        break;
                    }
                }
                if (!allDead) break;
            }

            if (allDead) {
                statusText.setString("All died");
                optimalDetected = true;
            }
        }

        window.clear(Color::Black);

        for (unsigned int y = 0; y < WORLD_HEIGHT; ++y) {
            for (unsigned int x = 0; x < WORLD_WIDTH; ++x) {
                RectangleShape cell(Vector2f(CELL_SIZE, CELL_SIZE));
                cell.setPosition(x * CELL_SIZE, y * CELL_SIZE);
                cell.setFillColor(world[y][x].is_live ? LIVE_COLOR : DEAD_COLOR);
                window.draw(cell);
            }
        }

        if (showGrid) {
            VertexArray gridLines(Lines);

            for (unsigned int i = 0; i <= WORLD_WIDTH; ++i) {
                gridLines.append(Vertex(Vector2f(i * CELL_SIZE, 0), GRID_COLOR));
                gridLines.append(Vertex(Vector2f(i * CELL_SIZE, WORLD_HEIGHT * CELL_SIZE), GRID_COLOR));
            }

            for (unsigned int i = 0; i <= WORLD_HEIGHT; ++i) {
                gridLines.append(Vertex(Vector2f(0, i * CELL_SIZE), GRID_COLOR));
                gridLines.append(Vertex(Vector2f(WORLD_WIDTH * CELL_SIZE, i * CELL_SIZE), GRID_COLOR));
            }

            window.draw(gridLines);
        }

        if (optimalDetected || isPaused) {
            window.draw(statusText);
        }

        window.display();
    }

    return 0;
}