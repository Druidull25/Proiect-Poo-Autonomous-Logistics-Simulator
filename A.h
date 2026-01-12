#pragma once
#include <iostream>
#include <utility>
#include <cmath>
#include <vector> 
#include <stack>
#include <float.h>
#include <set>


using namespace std;

#define ROW 100
#define COL 100

typedef pair<int, int> Pair;

typedef pair<double, pair<int, int> > pPair;

struct cell
{
    int parent_i, parent_j;
    double f, g, h;
};


bool isValid(int row, int col)
{
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}


bool isUnBlocked(char grid[100][100], int row, int col, char sign)
{
    if (grid[row][col] != '#' || sign == '^')
    {
        return (true);
    }
    else
    {
        return (false);
    }
}


bool isDestination(int row, int col, Pair dest)
{
    if (row == dest.first && col == dest.second)
    {
        return (true);
    }
    else
    {
        return (false);
    }
}

double calculateHValue(int row, int col, Pair dest)
{
    return ((double)sqrt((row - dest.first) * (row - dest.first) + (col - dest.second) * (col - dest.second)));
}


vector<pair<int,int>> tracePath(cell cellDetails[100][100], Pair dest)
{
    int row = dest.first;
    int col = dest.second;
    vector<pair<int,int>> road;
    stack<Pair> Path;

    while (!(cellDetails[row][col].parent_i == row&& cellDetails[row][col].parent_j == col))
    {
        Path.push(make_pair(col, row));
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }

    Path.push(make_pair(col, row));
    while (Path.size() > 1)
    {
        pair<int, int> p = Path.top();
        Path.pop();
        road.push_back(p);
    }

    return road;
}


vector<pair<int,int>> aStarSearch(char grid[100][100], Pair src, Pair dest, char sign)
{

    vector<pair<int,int>> aux;
    aux.clear();
    if (isValid(src.first, src.second) == false)
    {
        return aux;
    }

    if (isValid(dest.first, dest.second) == false)
    {
        return aux;
    }

    if (isUnBlocked(grid, src.first, src.second,  sign) == false || isUnBlocked(grid, dest.first, dest.second, sign) == false)
    {
        return aux;
    }

    if (isDestination(src.first, src.second, dest) == true)
    {
        return aux;
    }

    static bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    static cell cellDetails[ROW][COL];

    int i, j;

    for (i = 0; i < ROW; i++)
    {
        for (j = 0; j < COL; j++)
        {
            cellDetails[i][j].f = FLT_MAX;
            cellDetails[i][j].g = FLT_MAX;
            cellDetails[i][j].h = FLT_MAX;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    i = src.first, j = src.second;
    cellDetails[i][j].f = 0.0;
    cellDetails[i][j].g = 0.0;
    cellDetails[i][j].h = 0.0;
    cellDetails[i][j].parent_i = i;
    cellDetails[i][j].parent_j = j;


    set<pPair> openList;

 
    openList.insert(make_pair(0.0, make_pair(i, j)));

    bool foundDest = false;

    while (!openList.empty())
    {
        pPair p = *openList.begin();

        openList.erase(openList.begin());

        i = p.second.first;
        j = p.second.second;
        closedList[i][j] = true;

        double gNew, hNew, fNew;

        if (isValid(i - 1, j) == true)
        {

            if (isDestination(i - 1, j, dest) == true)
            {
                cellDetails[i - 1][j].parent_i = i;
                cellDetails[i - 1][j].parent_j = j;
                return tracePath(cellDetails, dest);
                foundDest = true;
            }

            else if (closedList[i - 1][j] == false && isUnBlocked(grid, i - 1, j, sign) == true)
            {
                gNew = cellDetails[i][j].g + 1.0;
                hNew = calculateHValue(i - 1, j, dest);
                fNew = gNew + hNew;


                if (cellDetails[i - 1][j].f == FLT_MAX || cellDetails[i - 1][j].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i - 1, j)));

                    cellDetails[i - 1][j].f = fNew;
                    cellDetails[i - 1][j].g = gNew;
                    cellDetails[i - 1][j].h = hNew;
                    cellDetails[i - 1][j].parent_i = i;
                    cellDetails[i - 1][j].parent_j = j;
                }
            }
        }


        if (isValid(i + 1, j) == true)
        {

            if (isDestination(i + 1, j, dest) == true)
            {
                cellDetails[i + 1][j].parent_i = i;
                cellDetails[i + 1][j].parent_j = j;
                return tracePath(cellDetails, dest);
                foundDest = true;
                
            }

            else if (closedList[i + 1][j] == false && isUnBlocked(grid, i + 1, j, sign) == true)
            {
                gNew = cellDetails[i][j].g + 1.0;
                hNew = calculateHValue(i + 1, j, dest);
                fNew = gNew + hNew;


                if (cellDetails[i + 1][j].f == FLT_MAX || cellDetails[i + 1][j].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i + 1, j)));
                    cellDetails[i + 1][j].f = fNew;
                    cellDetails[i + 1][j].g = gNew;
                    cellDetails[i + 1][j].h = hNew;
                    cellDetails[i + 1][j].parent_i = i;
                    cellDetails[i + 1][j].parent_j = j;
                }
            }
        }

        if (isValid(i, j + 1) == true)
        {

            if (isDestination(i, j + 1, dest) == true)
            {
                cellDetails[i][j + 1].parent_i = i;
                cellDetails[i][j + 1].parent_j = j;
                return tracePath(cellDetails, dest);
                foundDest = true;
                
            }


            else if (closedList[i][j + 1] == false && isUnBlocked(grid, i, j + 1, sign) == true)
            {
                gNew = cellDetails[i][j].g + 1.0;
                hNew = calculateHValue(i, j + 1, dest);
                fNew = gNew + hNew;


                if (cellDetails[i][j + 1].f == FLT_MAX || cellDetails[i][j + 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i, j + 1)));
                    cellDetails[i][j + 1].f = fNew;
                    cellDetails[i][j + 1].g = gNew;
                    cellDetails[i][j + 1].h = hNew;
                    cellDetails[i][j + 1].parent_i = i;
                    cellDetails[i][j + 1].parent_j = j;
                }
            }
        }

        if (isValid(i, j - 1) == true)
        {

            if (isDestination(i, j - 1, dest) == true)
            {
                cellDetails[i][j - 1].parent_i = i;
                cellDetails[i][j - 1].parent_j = j;
                return tracePath(cellDetails, dest);
                foundDest = true;
                
            }


            else if (closedList[i][j - 1] == false && isUnBlocked(grid, i, j - 1, sign) == true)
            {
                gNew = cellDetails[i][j].g + 1.0;
                hNew = calculateHValue(i, j - 1, dest);
                fNew = gNew + hNew;

                if (cellDetails[i][j - 1].f == FLT_MAX || cellDetails[i][j - 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i, j - 1)));

                    cellDetails[i][j - 1].f = fNew;
                    cellDetails[i][j - 1].g = gNew;
                    cellDetails[i][j - 1].h = hNew;
                    cellDetails[i][j - 1].parent_i = i;
                    cellDetails[i][j - 1].parent_j = j;
                }
            }
        }

        if (isValid(i - 1, j + 1) == true)
        {

            if (isDestination(i - 1, j + 1, dest) == true)
            {
                cellDetails[i - 1][j + 1].parent_i = i;
                cellDetails[i - 1][j + 1].parent_j = j;
                return tracePath(cellDetails, dest);
                foundDest = true;
                
            }

            else if (closedList[i - 1][j + 1] == false && isUnBlocked(grid, i - 1, j + 1, sign) == true)
            {
                gNew = cellDetails[i][j].g + 1.414;
                hNew = calculateHValue(i - 1, j + 1, dest);
                fNew = gNew + hNew;

                if (cellDetails[i - 1][j + 1].f == FLT_MAX || cellDetails[i - 1][j + 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i - 1, j + 1)));

                    cellDetails[i - 1][j + 1].f = fNew;
                    cellDetails[i - 1][j + 1].g = gNew;
                    cellDetails[i - 1][j + 1].h = hNew;
                    cellDetails[i - 1][j + 1].parent_i = i;
                    cellDetails[i - 1][j + 1].parent_j = j;
                }
            }
        }

        if (isValid(i - 1, j - 1) == true)
        {

            if (isDestination(i - 1, j - 1, dest) == true)
            {
                cellDetails[i - 1][j - 1].parent_i = i;
                cellDetails[i - 1][j - 1].parent_j = j;
                return tracePath(cellDetails, dest);
                foundDest = true;
                
            }


            else if (closedList[i - 1][j - 1] == false && isUnBlocked(grid, i - 1, j - 1, sign) == true)
            {
                gNew = cellDetails[i][j].g + 1.414;
                hNew = calculateHValue(i - 1, j - 1, dest);
                fNew = gNew + hNew;


                if (cellDetails[i - 1][j - 1].f == FLT_MAX || cellDetails[i - 1][j - 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i - 1, j - 1)));
                    cellDetails[i - 1][j - 1].f = fNew;
                    cellDetails[i - 1][j - 1].g = gNew;
                    cellDetails[i - 1][j - 1].h = hNew;
                    cellDetails[i - 1][j - 1].parent_i = i;
                    cellDetails[i - 1][j - 1].parent_j = j;
                }
            }
        }


        if (isValid(i + 1, j + 1) == true)
        {

            if (isDestination(i + 1, j + 1, dest) == true)
            {
                cellDetails[i + 1][j + 1].parent_i = i;
                cellDetails[i + 1][j + 1].parent_j = j;
                return tracePath(cellDetails, dest);
                foundDest = true;
                
            }

            else if (closedList[i + 1][j + 1] == false && isUnBlocked(grid, i + 1, j + 1, sign) == true)
            {
                gNew = cellDetails[i][j].g + 1.414;
                hNew = calculateHValue(i + 1, j + 1, dest);
                fNew = gNew + hNew;


                if (cellDetails[i + 1][j + 1].f == FLT_MAX || cellDetails[i + 1][j + 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i + 1, j + 1)));
                    cellDetails[i + 1][j + 1].f = fNew;
                    cellDetails[i + 1][j + 1].g = gNew;
                    cellDetails[i + 1][j + 1].h = hNew;
                    cellDetails[i + 1][j + 1].parent_i = i;
                    cellDetails[i + 1][j + 1].parent_j = j;
                }
            }
        }


        if (isValid(i + 1, j - 1) == true)
        {

            if (isDestination(i + 1, j - 1, dest) == true)
            {
                cellDetails[i + 1][j - 1].parent_i = i;
                cellDetails[i + 1][j - 1].parent_j = j;
                return tracePath(cellDetails, dest);
                foundDest = true;
                 
            }

            else if (closedList[i + 1][j - 1] == false && isUnBlocked(grid, i + 1, j - 1, sign) == true)
            {
                gNew = cellDetails[i][j].g + 1.414;
                hNew = calculateHValue(i + 1, j - 1, dest);
                fNew = gNew + hNew;

                if (cellDetails[i + 1][j - 1].f == FLT_MAX || cellDetails[i + 1][j - 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i + 1, j - 1)));

                    cellDetails[i + 1][j - 1].f = fNew;
                    cellDetails[i + 1][j - 1].g = gNew;
                    cellDetails[i + 1][j - 1].h = hNew;
                    cellDetails[i + 1][j - 1].parent_i = i;
                    cellDetails[i + 1][j - 1].parent_j = j;
                }
            }
        }
    }

    if (foundDest == false)
    {
        cout << "Failed to find the Destination Cell\n";
    }

    return aux;
}
