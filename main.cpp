#include "orderManagement.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <climits>
using namespace std;

//loads graph from a text file.
bool loadGraphFromFile(const string& filename, Graph& outGraph) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << " Error: Could not open '" << filename << "'.\n";
        cerr << " Make sure 'graph.txt' is in the same directory as the executable.\n";
        return false;
    }

    string line;
    int numVertices = 0;
    bool verticesSet = false;

    //read vertex count
    while (getline(file, line)) {
        // Skip blank lines and comments
        if (line.empty() || line[0] == '#') continue;

        istringstream iss(line);
        if (!(iss >> numVertices) || numVertices <= 0) {
            cerr << " Error: First non-comment line must be a positive integer (vertex count).\n";
            return false;
        }
        verticesSet = true;
        break;
    }

    if (!verticesSet) {
        cerr << " Error: graph.txt appears to be empty or has only comments.\n";
        return false;
    }

    outGraph = Graph(numVertices);

    int locationsRead = 0;
    bool readingLocations = true;

    //read locations and then edges
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        istringstream iss(line);

        if (readingLocations) {
            int idx;
            string name;
          
            if ((iss >> idx) && getline(iss, name)) {
              
                size_t start = name.find_first_not_of(" \t");
                if (start != string::npos) name = name.substr(start);

                istringstream check(name);
                int maybeInt;
                if ((check >> maybeInt) && check.eof()) {
                    readingLocations = false;
                    istringstream edgeLine(line);
                    int from, to, weight;
                    if (edgeLine >> from >> to >> weight) {
                        outGraph.addEdge(from, to, weight);
                    }
                    continue;
                }

                if (idx < 0 || idx >= numVertices) {
                    cerr << " Warning: Location index " << idx
                         << " out of range [0, " << numVertices - 1 << "]. Skipping.\n";
                    continue;
                }
                outGraph.setLocation(idx, name);
                ++locationsRead;

                if (locationsRead == numVertices) {
                    readingLocations = false; // all locations read; expect edges next
                }
            }
        } else {
            //edge section
            int from, to, weight;
            if (iss >> from >> to >> weight) {
                outGraph.addEdge(from, to, weight);
            } else {
                cerr << " Warning: Skipping unrecognised line in edge section: " << line << "\n";
            }
        }
    }

    file.close();
    return true;
}

int main() {
    cout << "====================================================\n";
    cout << "  ONLINE ORDER PROCESSING & DELIVERY ROUTING SYSTEM \n";
    cout << "====================================================\n\n";

    //load city graph
    Graph cityGraph(1); 
    if (!loadGraphFromFile("graph.txt", cityGraph)) {
        cerr << " Failed to load graph. Exiting.\n";
        return 1;
    }

    cityGraph.displayMap();

    OrderManagement system(cityGraph);

    int choice;
    do {
        cout << "\n───────────────────────────────\n";
        cout << "            MENU\n";
        cout << "───────────────────────────────\n";
        cout << "1. Add New Order\n";
        cout << "2. Search Order\n";
        cout << "3. Cancel Order\n";
        cout << "4. Process Next Highest Priority Order\n";
        cout << "5. Display All Orders\n";
        cout << "6. Show Delivery Map\n";
        cout << "7. Exit System\n";
        cout << "───────────────────────────────\n";
        cout << "Enter your choice (1-7): ";

        if (!(cin >> choice)) {
            cout << " Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: {
                int    loc, urg, dl;
                double val;
                cout << "\n Enter Order Details:\n";
                cout << "  Delivery Zones:\n";
                cout << "    1 = Downtown        2 = Westside Mall\n";
                cout << "    3 = North Park       4 = East Heights\n";
                cout << "    5 = Southgate        6 = Riverside\n";
                cout << "    7 = Tech District    8 = Old Town\n";
                cout << "    9 = Harbor Bay      10 = Airport Zone\n";
                cout << "   11 = University Area\n";
                cout << " Delivery Zone (1-11)         : ";
                if (!(cin >> loc)) {
                    cout << " Invalid input!\n";
                    cin.clear(); cin.ignore(INT_MAX, '\n'); break;
                }
                cout << " Urgency (1-10)               : ";
                if (!(cin >> urg)) {
                    cout << " Invalid input!\n";
                    cin.clear(); cin.ignore(INT_MAX, '\n'); break;
                }
                cout << " Order Value (> 0)            : ";
                if (!(cin >> val)) {
                    cout << " Invalid input!\n";
                    cin.clear(); cin.ignore(INT_MAX, '\n'); break;
                }
                cout << " Deadline in minutes (> 0)    : ";
                if (!(cin >> dl)) {
                    cout << " Invalid input!\n";
                    cin.clear(); cin.ignore(INT_MAX, '\n'); break;
                }
                system.addOrder(loc, urg, val, dl);
                break;
            }

            case 2: {
                int id;
                cout << "\n Enter Order ID to search: ";
                if (!(cin >> id) || id <= 0) {
                    cout << " Invalid Order ID!\n";
                    cin.clear(); cin.ignore(INT_MAX, '\n'); break;
                }
                system.searchOrder(id);
                break;
            }

            case 3: {
                int id;
                cout << "\n Enter Order ID to cancel: ";
                if (!(cin >> id) || id <= 0) {
                    cout << " Invalid Order ID!\n";
                    cin.clear(); cin.ignore(INT_MAX, '\n'); break;
                }
                system.cancelOrder(id);
                break;
            }

            case 4:
                system.processOrder();
                break;

            case 5:
                system.displayAllOrders();
                break;

            case 6:
                cityGraph.displayMap();
                break;

            case 7:
                cout << "\n Exiting the System. Goodbye!\n";
                break;

            default:
                cout << " Invalid choice! Please enter 1-7.\n";
        }

    } while (choice != 7);

    return 0;
}
