#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include <queue>
#include <cmath>
#include <utility>

struct Node
{
    int row;
    int col;
    int g;
    int h;
};

int heuristic(int row1, int col1, int row2, int col2)
{
    return std::abs(row1 - row2) + std::abs(col1 - col2);
}

int main()
{
    const int windowWidth = 800;
    const int windowHeight = 600;
    const int cellSize = 25;

    const int rows = windowHeight / cellSize;
    const int cols = windowWidth / cellSize;

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Pathfinding Visualizer");

    // 0 = empty
    // 1 = wall
    // 2 = visited
    // 3 = path
    std::vector<std::vector<int>> grid(rows, std::vector<int>(cols, 0));

    int startRow = -1;
    int startCol = -1;
    int goalRow = -1;
    int goalCol = -1;

    bool spacePreviouslyPressed = false;
    bool cPreviouslyPressed = false;
    bool rPreviouslyPressed = false;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        // Left click = place wall, or place start/goal with key held
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);

            int col = mousePos.x / cellSize;
            int row = mousePos.y / cellSize;

            if (row >= 0 && row < rows && col >= 0 && col < cols)
            {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                {
                    startRow = row;
                    startCol = col;
                    grid[row][col] = 0;
                }
                else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::G))
                {
                    goalRow = row;
                    goalCol = col;
                    grid[row][col] = 0;
                }
                else
                {
                    if (!(row == startRow && col == startCol) &&
                        !(row == goalRow && col == goalCol))
                    {
                        grid[row][col] = 1;
                    }
                }
            }
        }

        // Right click = erase wall / visited / path
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);

            int col = mousePos.x / cellSize;
            int row = mousePos.y / cellSize;

            if (row >= 0 && row < rows && col >= 0 && col < cols)
            {
                if (!(row == startRow && col == startCol) &&
                    !(row == goalRow && col == goalCol))
                {
                    grid[row][col] = 0;
                }
            }
        }

        // C = clear visited/path only
        bool cCurrentlyPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C);
        if (cCurrentlyPressed && !cPreviouslyPressed)
        {
            for (int r = 0; r < rows; r++)
            {
                for (int c = 0; c < cols; c++)
                {
                    if (grid[r][c] == 2 || grid[r][c] == 3)
                    {
                        grid[r][c] = 0;
                    }
                }
            }
        }
        cPreviouslyPressed = cCurrentlyPressed;

        // R = reset entire board
        bool rCurrentlyPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R);
        if (rCurrentlyPressed && !rPreviouslyPressed)
        {
            for (int r = 0; r < rows; r++)
            {
                for (int c = 0; c < cols; c++)
                {
                    grid[r][c] = 0;
                }
            }

            startRow = -1;
            startCol = -1;
            goalRow = -1;
            goalCol = -1;
        }
        rPreviouslyPressed = rCurrentlyPressed;

        // Space = run A*
        bool spaceCurrentlyPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
        if (spaceCurrentlyPressed && !spacePreviouslyPressed)
        {
            if (startRow != -1 && startCol != -1 && goalRow != -1 && goalCol != -1)
            {
                // Clear old visited/path cells first
                for (int r = 0; r < rows; r++)
                {
                    for (int c = 0; c < cols; c++)
                    {
                        if (grid[r][c] == 2 || grid[r][c] == 3)
                        {
                            grid[r][c] = 0;
                        }
                    }
                }

                std::vector<std::vector<int>> gScore(rows, std::vector<int>(cols, 1000000));
                std::vector<std::vector<bool>> closed(rows, std::vector<bool>(cols, false));
                std::vector<std::vector<std::pair<int, int>>> parent(
                    rows, std::vector<std::pair<int, int>>(cols, { -1, -1 }));

                auto compare = [](const Node& a, const Node& b)
                    {
                        return (a.g + a.h) > (b.g + b.h);
                    };

                std::priority_queue<Node, std::vector<Node>, decltype(compare)> openSet(compare);

                gScore[startRow][startCol] = 0;
                openSet.push({ startRow, startCol, 0, heuristic(startRow, startCol, goalRow, goalCol) });

                bool pathFound = false;

                int dRows[4] = { -1, 1, 0, 0 };
                int dCols[4] = { 0, 0, -1, 1 };

                while (!openSet.empty())
                {
                    Node current = openSet.top();
                    openSet.pop();

                    int row = current.row;
                    int col = current.col;

                    if (closed[row][col])
                    {
                        continue;
                    }

                    closed[row][col] = true;

                    if (!(row == startRow && col == startCol) &&
                        !(row == goalRow && col == goalCol))
                    {
                        grid[row][col] = 2;
                    }

                    if (row == goalRow && col == goalCol)
                    {
                        pathFound = true;
                        break;
                    }

                    for (int i = 0; i < 4; i++)
                    {
                        int newRow = row + dRows[i];
                        int newCol = col + dCols[i];

                        if (newRow < 0 || newRow >= rows || newCol < 0 || newCol >= cols)
                        {
                            continue;
                        }

                        if (grid[newRow][newCol] == 1)
                        {
                            continue;
                        }

                        if (closed[newRow][newCol])
                        {
                            continue;
                        }

                        int tentativeG = gScore[row][col] + 1;

                        if (tentativeG < gScore[newRow][newCol])
                        {
                            gScore[newRow][newCol] = tentativeG;
                            parent[newRow][newCol] = { row, col };

                            int h = heuristic(newRow, newCol, goalRow, goalCol);
                            openSet.push({ newRow, newCol, tentativeG, h });
                        }
                    }
                }

                if (pathFound)
                {
                    int row = goalRow;
                    int col = goalCol;

                    while (!(row == startRow && col == startCol))
                    {
                        std::pair<int, int> p = parent[row][col];

                        if (p.first == -1 && p.second == -1)
                        {
                            break;
                        }

                        row = p.first;
                        col = p.second;

                        if (!(row == startRow && col == startCol))
                        {
                            grid[row][col] = 3;
                        }
                    }
                }
            }
        }
        spacePreviouslyPressed = spaceCurrentlyPressed;

        window.clear(sf::Color(20, 20, 20));

        for (int row = 0; row < rows; row++)
        {
            for (int col = 0; col < cols; col++)
            {
                sf::RectangleShape cell(
                    sf::Vector2f((float)cellSize - 1, (float)cellSize - 1));

                cell.setPosition(
                    sf::Vector2f((float)(col * cellSize),
                        (float)(row * cellSize)));

                if (row == startRow && col == startCol)
                {
                    cell.setFillColor(sf::Color::Green);
                }
                else if (row == goalRow && col == goalCol)
                {
                    cell.setFillColor(sf::Color::Red);
                }
                else if (grid[row][col] == 1)
                {
                    cell.setFillColor(sf::Color(255, 64, 129)); // wall
                }
                else if (grid[row][col] == 2)
                {
                    cell.setFillColor(sf::Color::Blue); // visited
                }
                else if (grid[row][col] == 3)
                {
                    cell.setFillColor(sf::Color::Yellow); // path
                }
                else
                {
                    cell.setFillColor(sf::Color(40, 40, 40)); // empty
                }

                cell.setOutlineThickness(1);
                cell.setOutlineColor(sf::Color(70, 70, 70));

                window.draw(cell);
            }
        }

        window.display();
    }

    return 0;
}