#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>

int main()
{
    const int windowWidth = 800;
    const int windowHeight = 600;
    const int cellSize = 25;

    const int rows = windowHeight / cellSize;
    const int cols = windowWidth / cellSize;

    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Pathfinding Visualizer");

    // 0 = empty, 1 = wall
    std::vector<std::vector<int>> grid(rows, std::vector<int>(cols, 0));
    int startRow = -1;
    int startCol = -1;
    int goalRow = -1;
    int goalCol = -1;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        // Left click = place wall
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

        // Right click = erase wall
        if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);

            int col = mousePos.x / cellSize;
            int row = mousePos.y / cellSize;

            if (row >= 0 && row < rows && col >= 0 && col < cols)
            {
                grid[row][col] = 0;
            }
        }

        window.clear();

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