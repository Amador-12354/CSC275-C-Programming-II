// Assignment Direct Recursion.cpp : This file contains the 'main' function. Program execution begins and ends there.
//7/10/2025
//Code will use direct recursion to create a maze
#include <iostream>
#include<vector>
#include<cstdlib>//For Randomizer
#include<ctime>//For randomizer
using namespace std;

const char WALL = '#';//# is represents the wall
const char PATH = ' ';//Space is path

//Movement directions for up, down, left, and right
int dx[] = { 0,0,-2,2};
int dy[] = { -2,2,0,0};

//Will check if the position can be carved into
bool isValid(int x, int y, int width, int height, const vector<vector<char>>& maze) {
    return (x > 0 && y > 0 && x < width - 1 && y < height - 1 && maze[y][x] == WALL);
}

//This is the recursive maze generation function
void generateMaze(int x, int y, int width, int height, vector<vector<char>>& maze) {
    maze[y][x] = PATH;

    int dirs[] = { 0,1,2,3 };

    //This will shuffle the directions for random path generation
    for (int i = 0; i < 4; ++i) {
        int r = rand() % 4;
        swap(dirs[i], dirs[r]);
    }

    //This will try all four directions recursively
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[dirs[i]];
        int ny = y + dy[dirs[i]];

        if (isValid(nx, ny, width, height, maze)) {
            //Carves path between current cell and next
            maze[y + dy[dirs[i]] / 2][x + dx[dirs[i]] / 2] = PATH;
            generateMaze(nx, ny, width, height, maze); // Direct recursion
        }
    }
}

//Function will display maze
void displayMaze(const vector<vector<char>>& maze) {
    for (const auto& row : maze) {
        for (char cell : row) {
            cout << cell;
        }
        cout << '\n';
    }
}

int main()
{
    srand(time(0)); //Seed random generator

    int width, height;
    cout << "=== Maze Generator ===\n";
    cout << "Enter maze width (Try using an odd number for better maze, min 5): ";
    cin >> width;
    cout << "Enter maze height (Try using an odd number for better maze, min 5): ";
    cin >> height;

    //Ensures dimesions are at least 5
    if (width < 5)width = 5;
    if (height < 5)height = 5;

    //Initalizes maze with walls
    vector<vector<char>>maze(height, vector<char>(width, WALL));

    //Generates maze from (1,1)
    generateMaze(1, 1, width, height, maze);

    //Set entrance and exit
    maze[0][1] = PATH; //Top entrance
    maze[height - 1][width - 2] = PATH; //Bottom exit

    cout << "\nGenerated Solvable Maze: \n";
    displayMaze(maze);

    return 0;
}
