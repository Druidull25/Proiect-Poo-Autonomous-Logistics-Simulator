#include <stdlib.h>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <cstring>
#include "A.h"
#include <utility>
#include "HiveMind.h"
#include "Dijkstra.h"
#include <stack>
#include <thread>
#include "map.h"
#include "map_generation.h"
using namespace std;


int Agent:: count = 0;
int Order:: count = 0;
HiveMind HiveMind::instance;

int main()
{
    
    CityAssembler city;
    Map buc;
    MapLoader loader;

    string path1 = "setup.txt";
    string path2 = "output.txt";

    HiveMind& Glados = HiveMind::getInstance();

    int par[100];
    char aux[100][100], aux2[100][100];
    int ok, index, Profit = 0, agents_lost = 0, deliveries = 0, max, current_orders = 0;
    
    loader.LoadSession(path1, Glados);

    city.assembleCity(Glados.getMap(), Glados.getMap().getWidth(), Glados.getMap().getLenght(),
    Glados.getMap().getChargingStationnumber(), Glados.getMap().getClientsNumbeer());

    Glados.SetCoordonates(aux);
    Glados.getMap().getMap(aux2);


    
    for(int i = 0; i < Glados.getTicks(); i++)
    {
        for(int j = 0; j <  Glados.getOrderList().size(); j++)
        {
            if(!Glados.getOrderList()[j]->getState())
            {
                ok = 1;
                index = Glados.getBestCanditate(Glados.getOrderList()[j], aux, Glados.getChargingStations(), ok, max);
                if(index > -1)
                {
                    
                    Glados.getAgent(index)->set_current_order(Glados.getOrderList()[j]);
                    Glados.getOrderList()[j]->setState();
                    if(!ok)
                    {
                        Glados.getAgent(index)->setKillSwitch();
                    }
                    
                    Glados.getAgent(index)->setState("MOVING");
                    Glados.getAgent(index)->setCurrentInd(0);
                    Glados.getAgent(index)->setCurrentRoadId(0);
                    Glados.getAgent(index)->setDirection(true);
                    Glados.getAgent(index)->setCurrentLocation('B');
                    Glados.getAgent(index)->setDestination(Glados.getOrderList()[j]->getDestination());
                    aux[Glados.getOrderList()[j]->getDestination().second][Glados.getOrderList()[j]->getDestination().first] = '!';
                    current_orders++;
                    deliveries++;
                    Profit += max;
                }
            }
            Glados.getOrderList()[j]->CountDown();
        }

        if(i % Glados.getFrequency() == 0 && current_orders <= Glados.getTotalPackages())
        {
                Order *inter = new Order(Glados.getDestinations().size(), Glados.getDestinations());
                Glados.getOrderList().push_back(inter);
                ok = 1;
                index = Glados.getBestCanditate(inter, aux, Glados.getChargingStations(), ok, max);

                if(index > -1)
                {
                    
                    Glados.getAgent(index)->set_current_order(inter);
                    inter->setState();
                    if(!ok)
                    {
                        Glados.getAgent(index)->setKillSwitch();
                    }
                    
                    Glados.getAgent(index)->setState("MOVING");
                    Glados.getAgent(index)->setCurrentInd(0);
                    Glados.getAgent(index)->setCurrentRoadId(0);
                    Glados.getAgent(index)->setDirection(true);
                    Glados.getAgent(index)->setCurrentLocation('B');
                    Glados.getAgent(index)->setDeliveryId(inter->getId());
                    Glados.getAgent(index)->setDestination(inter->getDestination());
                    aux[inter->getDestination().second][inter->getDestination().first] = '!';
                    deliveries++;
                    current_orders++;
                    Profit += max;

                }
        }

        for(int j = 0; j < Glados.getAgentList().size(); j++)
        {
            if(Glados.getAgent(j)->getStatus() == "CHARGING")
            {
                Glados.getAgent(j)->decreaseSleep();
                if(Glados.getAgent(j)->getCurrentBattery() < Glados.getAgent(j)->getMaxBattery())
                {
                    Glados.getAgent(j)->setBattery(Glados.getAgent(j)->getCurrentBattery() + Glados.getAgent(j)->getMaxBattery()/4);
                    if(Glados.getAgent(j)->getCurrentBattery() > Glados.getAgent(j)->getMaxBattery())
                    {
                        Glados.getAgent(j)->setBattery(Glados.getAgent(j)->getMaxBattery());
                    }
                }
                
                if(Glados.getAgent(j)->getSleep() <= 0)
                {
                    Glados.getAgent(j)->setState("MOVING");
                }
                    
            }
            else
            if(Glados.getAgent(j)->getStatus() == "MOVING")
            {
                if(Glados.getAgent(j)->getDirection() == true)
                {
                    aux[Glados.getAgent(j)->getDestination().second][Glados.getAgent(j)->getDestination().first] = '!';

                }

                int q = Glados.getAgent(j)->getCurrentRoadId(), l =  Glados.getAgent(j)->getCurretnInd();
                bool ok = false, ok2 = false;

                for(int k = 0; k < Glados.getAgent(j)->getSpeed(); k++)
                {
                    aux[Glados.getAgent(j)->getRoad()[q].second][Glados.getAgent(j)->getRoad()[q].first] = aux2[Glados.getAgent(j)->getRoad()[q].second][Glados.getAgent(j)->getRoad()[q].first]; 

                    if(Glados.getAgent(j)->getRoad()[q] == Glados.getAgent(j)->getDestination())
                    {
                        aux[Glados.getAgent(j)->getDestination().second][Glados.getAgent(j)->getDestination().first] = 'D';

                        Glados.getAgent(j)->setDirection(false);

                        if(Glados.getAgent(j)->getStops().size() > 2 && Glados.getAgent(j)->getStops()[l] == Glados.getAgent(j)->getDestination())
                        {
                            l++;
                        }
                    }

                    if(Glados.getAgent(j)->getRoad()[q] == Glados.getAgent(j)->getStops()[l] && q != Glados.getAgent(j)->getRoad().size() - 1 
                    && Glados.getAgent(j)->getStops().size() > 2 &&  Glados.getAgent(j)->getStops()[l] != Glados.getAgent(j)->getDestination())
                    {
                        Glados.getAgent(j)->setBattery(Glados.getAgent(j)->getCurrentBattery() - (k + 1) * Glados.getAgent(j)->getBatteryConsumption() / Glados.getAgent(j)->getSpeed());
                        Glados.getAgent(j)->setState("CHARGING");
                        Glados.getAgent(j)->setSleep(Glados.getAgent(j)->getGaps()[l]);
                        l++;
                        Glados.getAgent(j)->setCurrentRoadId(q);
                        Glados.getAgent(j)->setCurrentInd(l);
                        break;
                    }

                    if(q == Glados.getAgent(j)->getRoad().size() - 1)
                    {
                        for(int o = 0; o < Glados.getOrderList().size(); o++)
                        {
                            Order *order = Glados.getOrderList()[o];
                            if(Glados.getOrderList()[o]->getId() == Glados.getAgent(j)->getDeliveryId())
                            {
                                Glados.getOrderList().erase(Glados.getOrderList().begin() + o);
                                delete order;
                                current_orders--;
                                break;
                            }
                        }

                        if(Glados.getAgent(j)->getKillSwitch() == true)
                        {
                            ok2 = true;
                            aux[Glados.getAgent(j)->getDestination().second][Glados.getAgent(j)->getDestination().first] = 'D';
                            Glados.getAgent(j)->setState("DEAD");
                            Glados.getAgent(j)->setBattery(0);
                            agents_lost++;
                            break;
                        }

                        ok = true;
                        Glados.getAgent(j)->setBattery(Glados.getAgent(j)->getCurrentBattery() - (k + 1) * Glados.getAgent(j)->getBatteryConsumption() / Glados.getAgent(j)->getSpeed());
                        Glados.getAgent(j)->setState("IDLE");
                        aux[Glados.getHq().second][Glados.getHq().first] = 'B';
                        Glados.getAgent(j)->setCurrentLocation('B');
                        break;
                    }
                    q++;
                }


                if(!ok && !ok2)
                {
                    Glados.getAgent(j)->setBattery(Glados.getAgent(j)->getCurrentBattery() - Glados.getAgent(j)->getBatteryConsumption());
                    char c = aux[Glados.getAgent(j)->getRoad()[q].second][Glados.getAgent(j)->getRoad()[q].first];
                    aux[Glados.getAgent(j)->getRoad()[q].second][Glados.getAgent(j)->getRoad()[q].first] = Glados.getAgent(j)->getSymbol();
                    Glados.getAgent(j)->setCurrentLocation(c);

                }
                    Glados.getAgent(j)->setCurrentRoadId(q);
                    Glados.getAgent(j)->setCurrentInd(l);

            }
            else
            if(Glados.getAgent(j)->getStatus() == "IDLE")
            {
                if(Glados.getAgent(j)->getCurrentBattery() < Glados.getAgent(j)->getMaxBattery())
                {
                    Glados.getAgent(j)->setBattery(Glados.getAgent(j)->getCurrentBattery() + Glados.getAgent(j)->getMaxBattery()/4);
                    if(Glados.getAgent(j)->getCurrentBattery() > Glados.getAgent(j)->getMaxBattery())
                    {
                        Glados.getAgent(j)->setBattery(Glados.getAgent(j)->getMaxBattery());
                    }
                }
            }

        }
        system("cls");

        cout<<"\n--------Current Profit----------  " << Profit << endl;
        for(int k = 0; k < Glados.getMap().getLenght(); k++) 
        {
            for(int j = 0; j < Glados.getMap().getWidth(); j++) 
            {
                cout<<aux[k][j];

            }
            cout<<endl;
        }

        cout << endl << "----------------------------" <<endl;

        for(int j = 0 ; j < Glados.getAgentList().size(); j++)
        {
            cout << "Agent "<< Glados.getAgent(j)->getSymbol() <<" " << Glados.getAgent(j)->getId() << " " << "Battery: " << Glados.getAgent(j)->getCurrentBattery() << " " << "Status: " << Glados.getAgent(j)->getStatus() << endl;
        }
         
        this_thread::sleep_for(chrono::milliseconds(2000));
    }

    system("cls");

    cout << "------End of simulation-------" << endl;
    cout << "Total profit: " << Profit << endl;
    cout << "Agents lost: " << agents_lost <<endl;
    cout << "Total deliveries: " << deliveries;

    this_thread::sleep_for(chrono::milliseconds(5000));

    loader.outputData(path2, Profit, deliveries, agents_lost);
}
