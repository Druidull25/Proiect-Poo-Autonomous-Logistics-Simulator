#pragma once

#include <map>
#include <set>
#include <queue>
#include <limits>
#include<string>
#include <vector>
#include <utility>
#include<cmath>

using namespace std;
class Order
{
    private:
    int client_id, size, deadline, time_elapsed, reward, order_id;
    bool ongoing = false;
    pair<int,int> destination;

    public:
    static int count;
    Order(int clients_number, vector<pair<int,int>> destinations)
    {
        srand(time(0));
        count++;
        this->order_id = count;
        this->client_id = rand() % clients_number;
        this->destination = destinations[this->client_id];
        this->size = rand() % 3 + 1; 
        this->deadline = rand() % 11 + 10;
        this->reward = rand() % 601 + 200;
        time_elapsed = 0;
    }

    int getReward()
    {
        return reward;
    }
    int getdeadline()
    {
        return this->deadline;
    }

    pair<int,int> getDestination()
    {
        return this->destination;
    }

    bool getState()
    {
        return ongoing;
    }

    int getSize()
    {
        return this->size;
    }

    void CountDown()
    {
        this->deadline--;
    }
    void setState()
    {
        this->ongoing = true;
    }
    int getId()
    {
        return this->order_id;
    }
    void setCoordonates(pair<int,int> coordonates)
    {
        this->destination = coordonates;
    }

};
