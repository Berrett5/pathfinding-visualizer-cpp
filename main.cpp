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

    std::vector<std::vector<int>> grid(rows, std::vector<int>(cols, 0));

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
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

                cell.setFillColor(sf::Color::White);

                window.draw(cell);
            }
        }

        window.display();
    }

    return 0;
}