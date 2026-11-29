/*
* main.cpp
* use: implementating all files, .txt files, and menu implementation
* Author: Payton Dencklau
*/
#include "CampusGraph.h"
#include "DepTree.h"
#include "Facility.h"
#include "FacilityManager.h"
// #include "GraphAlgorithims.h"
#include "HashTable.h"
#include "GraphLoader.h"

#include <iostream>
#include <string>
#include <limits>
#include <vector>


//Quick Trim function for Input
static string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if(first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

int main(int argc, char* argv[]) {
  Tree t;
  FacilityManager fm;
  CampusGraph cg;

  int choice=-1;
  string Dname, Dparent, Dreason;
  string ID, fName, category;
  string Bname;

  //Loading From Files
  string dir = "data";
  //Acception commandline naming data directory
  if (argc>1) {
    dir = argv[1];
  }

  //FOR BUILDINGS.TXT
  loadBuildings(cg,dir);

  //FOR CONNECTIONS.TXT
  loadConnections(cg,dir);

  //FOR FACILITIES.TXT
  string Fpath = dir+"/facilities.txt";
  int accepted=0, rejected=0;
  vector<string> aB;
  for (int i = 0; i<cg.getBuildingCount(); i++) {
    aB.push_back(cg.getBuildingName(i));
  }
  fm.loadFromFile(Fpath,aB, accepted,rejected);
  cout<<"facilities.txt: "<<accepted<<" accepted, "<<rejected<<" rejected, Hash Capacity: "<<fm.getHashCapacity()<<", Hash Entries: "<<fm.getHashEntries()<<", Hash Collisions: "<<fm.getHashCollisions()<<endl;

  //FOR DEPARTMENTS.TXT
  string Dpath = dir+"/departments.txt";
  int ac=0, rj=0;
  t.loadFromFile(Dpath, ac, rj);
  cout<<"departments.txt: "<<ac<<" accepted, "<<rj<<" rejected\n";


  while (choice != 0) {
  cout<<"\n1. View all facilities\n2. Search facility by ID\n3. Search facility by Name\n4. Search facility by category\n5. View campus graph\n6. Display graph counts and degrees\n7. Find reachable buildings (BFS)\n8. Find shortest path (BFS)\n9. Add department\n10. Search department\n11. Display department hierarchy\n12. Run preorder traversal\n13. Run postorder traversal\n14. Run level-order traversal\n15. Department Statistics\n16. Facility Category Report\n17. Graph Connectivity Report\n0. Exit\n\nEnter choice: ";
  cin>>choice;
  if(!cin) {
    if (cin.eof()) {
      break;
    }
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout<<"Invalid Choice. Try again\n";
    choice =-1;
    continue;
  }
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  if (choice>17||choice<0) {
    cout<<"Invalid Choice. Try again.\n";
    continue;
  }

  switch (choice) {
    //View all facilites
    case 1:
      fm.viewAllFacilities();
      break;

    //Search facility by ID
    case 2:
      // ID="";
      cout<<"Enter Facility ID: ";
      getline(cin, ID);
      ID=trim(ID);
      if (!ID.empty()) {
        fm.searchFacilityById(ID);
      } else {
        cout<<"Error: ID cannot be empty.\n";
      }
      break;

    //Search facility by name
    case 3:
      cout<<"Enter Facility Name: ";
      getline(cin, fName);
      fName=trim(fName);
      if (!fName.empty()) {
        fm.searchByName(fName);
      } else {
        cout<<"Error: Name cannot be empty.\n";
      }
      break;
    
    //Seach facility by category
    case 4:
      cout<<"Enter Facility Category: ";
      getline(cin, category);
      category=trim(category);
      if (!category.empty()) {
        fm.searchByCategory(category);
      } else {
        cout<<"Error: Category cannot be empty.\n";
      }
      break;

    //View Campus Graph
    case 5:
      cg.displayGraph();
      break;

    //Display graph counts and degrees
    case 6:
      cg.displayCountAndDegrees();
      break;

    //Find Reachable buildings (BFS)
    case 7:
      // Bname="";
      cout<<"Enter Building Name: ";
      getline(cin, Bname);
      Bname = trim(Bname);
      if(Bname.empty()) {
        cout<<"Error: Name is empty or only whitespace.\n";
        break;
      } else {
        cg.BfsReachable(Bname);
      }
      break;

    //Find shortest path (BFS)
      string Bstart, Bend;
    case 8: {
      cout << "Enter Start Building Name: ";
      getline(cin, Bstart);
      Bstart = trim(Bstart);
      cout << "Enter Destination Building Name: ";
      getline(cin, Bend);
      Bend = trim(Bend);
      if (Bstart.empty() || Bend.empty()) {
        cout << "Start and destination building names cannot be empty.\n";
      } else {
        cg.shortestPathBfs(Bstart, Bend);
      }
      break;
    }
    //Add department
    case 9:
      Dname="";
      cout<<"Enter Name: ";
      getline(cin,Dname);
      Dname = trim(Dname);
      if(Dname.empty()) {
        cout<<"Error: Name is empty or only whitespace.\n";
        break;
      } else {
        if (t.isEmpty()) {
           if (t.addDep(Dname, "NONE", Dreason)) {
            cout<<"Success!\n";
            } else {
              cout<<"Error: "<<Dreason<<endl;
              break;
            }
        } else {
          Dparent="";
          cout<<"Enter Parent Name: ";
          getline(cin,Dparent);
          Dparent=trim(Dparent);
          if(Dparent.empty()) {
            cout<<"Error: Parent Name is empty or only whitespace.\n";
            break;
          } else {
            if (t.addDep(Dname, Dparent, Dreason)) {
            cout<<"Success!\n";
            } else {
              cout<<"Error: "<<Dreason<<endl;
              break;
            }
          }
        }
      }

      break;

    //Search Department
    case 10:
      Dname="";
      cout<<"Enter Name: ";
      getline(cin, Dname);
      Dname=trim(Dname);
      if (!Dname.empty()) {
        t.searchDep(Dname);
      } else {
        cout<<"Error: Name cannot be empty.\n";
      }
      break;

    //Display Department Hierarchy
    case 11:
      t.PrintTree();
      break;
    
    //Run preorder traversal
    case 12:
      t.PrintPreorder();
      break;

    //Run postorder traversal
    case 13:
      t.PrintPostorder();
      break;

    //Run level-order traversal
    case 14:
      t.PrintLevelOrder();
      break;
    
    //Department Statistics
    case 15:
      t.PrintDStats();
      break;

    //Facility Category Report
    case 16:
      fm.generateCategoryReport();
      break;

    //Graph Connectivity Report
    case 17:
      cg.connectivityReport();
      break;

    case 0:
      cout<<"Exiting menu function.\n";
      break;
    
    default:
      cout<<"Invalid choice.\n";
      break;
  }


  }

  
  return 0;
}
