#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#include <vector>


static termios orig_termios;

void disableRawMode() { tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios); }

void enableRawMode() {
  tcgetattr(STDIN_FILENO, &orig_termios);
  atexit(disableRawMode);

  termios raw = orig_termios;
  raw.c_lflag &= ~(ICANON | ECHO); // turn off canonical + echo
  tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

void clearScreen() { std::cout << "\033[2J\033[H"; }

void render(const std::vector<std::vector<int>> &grid) {
  for (const auto &row : grid) {
    for (int cell : row) {
      if (cell == 1) {
        std::cout << "\033[47m  \033[0m";
      } else {
        std::cout << "  ";
      }
    }
    std::cout << "\n";
  }
}

int getNumNeighbors(const std::vector<std::vector<int>> &grid, int i, int j) {
  int totalNeighbors = 0;
  for (int x = i - 1; x <= i + 1; x++) {
    for (int y = j - 1; y <= j + 1; y++) {
      if (x == i && y == j)
        continue;
      if (x < 0 || y < 0)
        continue;
      if (grid[x][y] == 1) {
        totalNeighbors++;
      }
    }
  }

  return totalNeighbors;
}

void updateSquare(const std::vector<std::vector<int>> &grid,
                  std::vector<std::vector<int>> &copyGrid, int i, int j) {
  if (i == 0 || j == 0 || i == grid.size() - 1 || j == grid[0].size() - 1) {
    copyGrid[i][j] = 0;
  } else {
    int neighbors = getNumNeighbors(grid, i, j);
    if (grid[i][j] == 1 && neighbors < 2) {
      copyGrid[i][j] = 0;
    } else if (grid[i][j] == 1 && neighbors > 3) {
      copyGrid[i][j] = 0;
    } else if (grid[i][j] == 0 && neighbors == 3) {
      copyGrid[i][j] = 1;
    }
  }
}

void prepopulate(std::vector<std::vector<int>> &grid) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> distrib(0, 1);

  for (int i = 0; i < grid.size(); i++) {
    for (int j = 0; j < grid[0].size(); j++) {
      grid[i][j] = distrib(gen);
    }
  }
}

int main() {
  enableRawMode();
  std::srand(std::time(nullptr));

  const int H = 60, W = 60;

  bool running = true;
  std::vector<std::vector<int>> grid(H, std::vector<int>(W, 0));

  prepopulate(grid);

  std::vector<std::vector<int>> gridCopy = grid;

  while (running) {

    for (int i = 0; i < grid.size(); i++) {
      for (int j = 0; j < grid[0].size(); j++) {
        updateSquare(grid, gridCopy, i, j);
      }
    }

    grid = gridCopy;

    if (!running)
      break;

    clearScreen();
    render(grid);

    usleep(80000); // ~12.5 FPS
  }

  disableRawMode();
  clearScreen();
  std::cout << "Game over.\n";
}
