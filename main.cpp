#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <iomanip>
#include <algorithm>
using namespace std;
struct Internship{
   string companyName;
   string role;
   string location;
   string duration;
   string status;
};

void saveData(Internship internships[],int count){
   ofstream file("interntracker_data.txt");

   for(int i=0;i<count;i++){
      file<<internships[i].companyName<<endl;
      file<<internships[i].role<<endl;
      file<<internships[i].location<<endl;
      file<<internships[i].duration<<endl;
      file<<internships[i].status<<endl;
   }
   file.close();
   cout<<"Data Saved Successfully!"<<endl;
}

int loadData(Internship internships[]){
   ifstream file("interntracker_data.txt");

   int count = 0;
   if(!file){
      return 0;
   }
   while(count<10){
      if(!getline(file,internships[count].companyName))
         break;
      if(!getline(file,internships[count].role))
         break;
      if(!getline(file,internships[count].location))
         break;
      if(!getline(file,internships[count].duration))
         break;
      if(!getline(file,internships[count].status))
         break;

      count++;
   }
   file.close();
   return count;
}
void showDashboard(Internship internships[],int count){
   int applied=0;
   int selected=0;
   int rejected=0;

   for(int i=0;i<count;i++){
      if(internships[i].status == "Applied"){
         applied++;
      }
      else if(internships[i].status == "Selected"){
         selected++;
      }
      else if(internships[i].status == "Rejected"){
         rejected++;
      }
   }
   int pending=applied;
   double successRate = 0;
   if(count>0){
      successRate = selected*100.0/count;
   }
   cout<<"\n========== INTERNSHIP DASHBOARD =========="<<endl;
   cout<<"Total Internships: "<<count<<endl;
   cout<<"Applied: "<<applied<<endl;
   cout<<"Selected: "<<selected<<endl;
   cout<<"Rejected: "<<rejected<<endl;
   cout<<"Pending: "<<pending<<endl;
   cout<<"Success Rate: "<<fixed<<setprecision(2)<<successRate<<"%"<<endl;
   
   cout<<"=========================================="<<endl;

}
void locationStatics(Internship internships[],int count){
   if(count == 0){
      cout<<"No Internships Available!"<<endl;
      return;
   }
   cout<<"\n========== LOCATION STATISTICS =========="<<endl;
   for(int i=0;i<count;i++){
      bool alreadyCounted = false;

      for(int j=0;j<i;j++){
         if(internships[i].location == internships[j].location){
            alreadyCounted = true;
            break;
         }
      }
      if(!alreadyCounted){
         int total = 0;
         for(int j=0;j<count;j++){
            if(internships[i].location == internships[j].location){
               total++;
            }
         }
         cout<<internships[i].location<<" : "<<total<<" Internships"<<endl;
      }
   }
   cout<<"=========================================="<<endl;
}
int getStatusChoice(){
    int statusChoice;

    if(!(cin >> statusChoice)){
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return 0;
    }

    return statusChoice;
}
int main(){
    cout<<"=========================================="<<endl;
    cout<<"              INTERNTRACK PRO             "<<endl;
    cout<<"=========================================="<<endl;
    cout<<"  "<<endl;
    cout<<"Welcome to Student Internship Tracker the InternTracker Pro"<<endl;
    Internship internships[10];

    int count = loadData(internships);
    int choice;

    cout << "\n" << count << " Previous Internships Loaded!" << endl;
    
    do{
         cout<<"\n----------------MAIN MENU-----------------"<<endl;
         cout<<"1.Add Internship"<<endl;
         cout<<"2.View Internship"<<endl;
         cout<<"3.Search Internship"<<endl;
         cout<<"4.Update Internship Status"<<endl;
         cout<<"5.Delete Internship"<<endl;
         cout<<"6.View Dashboard"<<endl;
         cout<<"7.Search by Application Status"<<endl;
         cout<<"8.Sort Internships (A-Z)"<<endl;
         cout<<"9.View Location-wise Statics"<<endl;
         cout<<"10.Exit"<<endl;


         cout<<"Enter your choice: ";
         if(!(cin>>choice)){
            cout<<"Invalid Choice! please Enter the Number."<<endl;
            cin.clear();                                                   //clears the input error;
            cin.ignore(numeric_limits<streamsize>::max(),'\n');           //removes invalid input
            continue;                                                    //starts the next menu iteration
         }

         switch(choice){
            case 1:
               if(count < 10){
                  cin.ignore();                 //Removes leftover newline

                  cout<<"Enter the Company Name: ";
                  getline(cin,internships[count].companyName);              //to store complete name ex: Shubham Wasnik
                  if(internships[count].companyName.empty() || internships[count].companyName == " "){
                     cout<<"CompanyName Cannot be empty!"<<endl;
                     break;
                  }

                  bool duplicate = false;
                  for(int i=0;i<count;i++){
                     if(internships[i].companyName == internships[count].companyName){
                        duplicate = true;
                        break;
                     }
                  }
                  if(duplicate == true){
                     cout<<"Company already exits! Cannot add duplicate Internship."<<endl;
                     break;
                  }

                  cout<<"Enter Internship Role: ";
                  getline(cin,internships[count].role);                     //to store multiple internship

                  cout<<"Enter the Location: ";
                  getline(cin,internships[count].location);

                  cout<<"Enter the Duration: ";
                  getline(cin,internships[count].duration);

                  int statusChoice;
                  cout<<"\nSelect Application Status: "<<endl;
                  cout<<"1.Applied"<<endl;
                  cout<<"2.Selected"<<endl;
                  cout<<"3.Rejected"<<endl;

                  cout<<"Enter your Choice: ";
                  statusChoice = getStatusChoice();

                  if(statusChoice == 1){
                     internships[count].status="Applied";
                  }
                  else if(statusChoice == 2){
                     internships[count].status="Selected";
                  }
                  else if(statusChoice == 3){
                     internships[count].status="Rejected";
                  }
                  else{
                     cout<<"Invalid choice! Please select 1,2 or 3."<<endl;
                     cout<<"Enter your choice again: ";
                     statusChoice = getStatusChoice();

                     if(statusChoice == 1){
                        internships[count].status="Applied";
                     }
                     else if(statusChoice == 2){
                        internships[count].status="Selected";
                     }
                     else if(statusChoice == 3){
                        internships[count].status="Rejected";
                     }
                     else{
                        internships[count].status="Applied";
                        cout<<"Invalid choice! Default Status set to Applied."<<endl;
                     }
                  }
                  count++;
                  saveData(internships, count);
                  cout<<"  "<<endl;
                  cout<<"Internship Added Successfully!"<<endl;
               }
               else{
                  cout<<"Internship Storage is Full!"<<endl;
               }
               break;
            case 2:

               if(count == 0){
                  cout<<"No Internship Found!"<<endl;
               }
               else{
                  for(int i=0;i<count;i++){
                     cout<<"================INTERNSHIP "<<i+1<<"================"<<endl;
                     cout<<"Company Name: "<<internships[i].companyName<<endl;
                     cout<<"Internship Role: "<<internships[i].role<<endl;
                     cout<<"Location: "<<internships[i].location<<endl;
                     cout<<"Duration: "<<internships[i].duration<<endl;
                     cout<<"Application Status: "<<internships[i].status<<endl;
                     cout<<"============================================"<<endl;
                  }
               }
               break;
            case 3:
               if(count == 0){
                  cout<<"First Add the Internship"<<endl;
               }
               else{
                  string searchName;
                  bool found = false;

                  cin.ignore();

                  cout<<"Enter the Company Name to Search: ";
                  getline(cin,searchName);
                  cout<<"   "<<endl;

                  for(int i=0;i<count;i++){
                     if(internships[i].companyName == searchName){
                        cout<<"Internship Found!"<<endl;
                        cout<<"=========================================="<<endl;
                        cout<<"Company Name: "<<internships[i].companyName<<endl;
                        cout<<"Internship Role: "<<internships[i].role<<endl;
                        cout<<"Location: "<<internships[i].location<<endl;
                        cout<<"Duration: "<<internships[i].duration<<endl;
                        cout<<"Application Status: "<<internships[i].status<<endl;
                        cout<<"=========================================="<<endl;

                        found = true;
                        break;
                     }
                  }
                  if(found == false){
                     cout<<"Company not Found!"<<endl;
                  }
               }
                break;
            case 4:
               if(count == 0){
                  cout<<"Please Add Internship First!"<<endl;
               }
               else{
                  string updateName;
                  bool found = false;

                  cin.ignore();

                  cout<<"Enter Company Name to Update: ";
                  getline(cin,updateName);

                  for(int i=0;i<count;i++){
                     if(internships[i].companyName==updateName){
                        cout<<"Current Status: "<<internships[i].status<<endl;
                        int statusChoice;

                        cout<<"\nSelect New Status:"<<endl;
                        cout<<"1. Applied"<<endl;
                        cout<<"2. Selected"<<endl;
                        cout<<"3. Rejected"<<endl;

                        cout<<"Enter your choice: ";
                        statusChoice = getStatusChoice();

                        if(statusChoice == 1){
                           internships[i].status = "Applied";
                        }
                        else if(statusChoice == 2){
                           internships[i].status = "Selected";
                        }
                        else if(statusChoice == 3){
                           internships[i].status = "Rejected";
                        }
                       else{
                           cout<<"Invalid Choice! Please select 1, 2 or 3."<<endl;
                           cout<<"Enter your choice again: ";
                           statusChoice = getStatusChoice();

                           if(statusChoice == 1){
                              internships[i].status = "Applied";
                           }
                           else if(statusChoice == 2){
                              internships[i].status = "Selected";
                           }
                           else if(statusChoice == 3){
                              internships[i].status = "Rejected";
                           }
                           else{
                              cout<<"Invalid Choice! Status not updated."<<endl;
                              found = true;
                              break;
                           }
                        }
                        if(statusChoice >= 1 && statusChoice <= 3){
                           saveData(internships,count);

                           cout<<"\nInternship Status Updated Successfully!"<<endl;
                           cout<<"New Status: "<<internships[i].status<<endl;

                           found = true;
                           break;
                        }
                        
                     }
                  }
                  if(found == false){
                     cout<<"Company not Found!"<<endl;
                  }
               }
               break;
            case 5:
            if(count == 0){
               cout<<"No Internship available to Delete!"<<endl;
            }
            else{
               string deleteName;
               bool found =false;

               cin.ignore();

               cout<<"Enter Company name to delete: ";
               getline(cin,deleteName);

               for(int i=0;i<count;i++){
                  if(internships[i].companyName == deleteName){
                     char confirm;

                     cout<<"Are you sure you want to delete"<<deleteName<<"? (Y/N): ";
                     cin>>confirm;

                     if(confirm == 'Y' || confirm == 'y'){
                         for(int j = i; j < count - 1; j++) {
                            internships[j] = internships[j + 1];
                         }
                         count--;
                         saveData(internships,count);
                         cout<<"Internship Deleted Successfully"<<endl;
                     }
                     else{
                        cout<<"Deletion Cancelled"<<endl;
                     }
                     found = true;
                     break;
                  }
               }
               if(found == false){
                  cout<<"Company not found!"<<endl;
               }
            }
            break;
            case 6:
               showDashboard(internships,count);
               break;
            case 7:{
               int statusChoice;
               string searchStatus;

               if(count == 0){
                  cout<<"No Internships Available!"<<endl;
                  break;
               }
               else{
                  cout<<"\nSelect Application Status:"<<endl;
                  cout<<"1. Applied"<<endl;
                  cout<<"2. Selected"<<endl;
                  cout<<"3. Rejected"<<endl;

                  cout<<"Enter your choice: ";
                  statusChoice = getStatusChoice();

                  if(statusChoice == 1){
                     searchStatus = "Applied";
                  }
                  else if(statusChoice == 2){
                     searchStatus = "Selected";
                  }
                  else if(statusChoice == 3){
                     searchStatus = "Rejected";
                  }
                  else{
                     cout<<"invalid Choice!"<<endl;
                     break;
                  }
               }
               int found = 0;
               for(int i=0;i<count;i++){
                  if(internships[i].status == searchStatus){
                     cout<<"\nCompany Name: "<<internships[i].companyName<<endl;
                     cout<<"Role: "<<internships[i].role<<endl;
                     cout<<"Location: "<<internships[i].location<<endl;
                     cout<<"Duration: "<<internships[i].duration<<endl;
                     cout<<"Status: "<<internships[i].status<<endl;

                     found++;

                  }
               }
               if(found == 0){
                  cout<<"No internships found with this status!"<<endl;
               }
               break;
            }
            case 8:
               if(count == 0){
                  cout<<"No Internship Available!"<<endl;
               }
               else{
                  sort(internships , internships + count , [](Internship a , Internship b){
                     return a.companyName < b.companyName;              //it compares tow company name alphabetically
                  });
                  cout<<"Internships Sorted Successfully (A-Z)!"<<endl;

                  saveData(internships,count);
                  for(int i = 0; i < count; i++){
                     cout<<"\n========== INTERNSHIP "<<i+1<<" =========="<<endl;
                     cout<<"Company Name: "<<internships[i].companyName<<endl;
                     cout<<"Role: "<<internships[i].role<<endl;
                     cout<<"Location: "<<internships[i].location<<endl;
                     cout<<"Duration: "<<internships[i].duration<<endl;
                     cout<<"Status: "<<internships[i].status<<endl;
                     cout<<"=========================================="<<endl;
                  }     
               }
               break;
            case 9:
               locationStatics(internships, count);
               break;
            case 10:
               cout<<"Thankyou for selecting InternTracker Pro!"<<endl;
               cout<<"Keep tracking. Keep growing!"<<endl;
               break;
            default:
               cout<<"Invalid choice! Try again"<<endl;

        } 

    } while(choice != 10);
    return 0;
}
