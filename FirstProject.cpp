#include <iostream>
#include <stdlib.h>
#include <string>
#include <cctype>
#include <fstream>
using namespace std ;
class Complaint{
	int complaint_number;
	string customerName;
	string date;
	string x;
	string rating;
    int n,m,o,p,t;
	string electrical_Worker[100];
	string cleaning_Worker[100];
	string coach_Workers[100];
	string Plumber[100];
	public :
		void customer_storecomplaint();
		void admin_menu();
		void modify_employee();
		void employee_details();
		void employee_update();
		void employee_remove();
		void new_employee_add(string sectionName2,string arr[], int &count);
		void employee_remove_section(string sectionName);
		void Status_complaint();
		void view_complaint();
		void print_complaint();
	//	void delete_complaint();
		
		Complaint(){
		  	m=0;
		  	n=0;
		  	p=0;
		  	o=0;
		  	t=0;
		  }
};
int main (){
	Complaint admin;
	int options;
	do{
	cout<<"\n";
    cout<<"\t\t ================================================\n";
	cout<<"\t\t|           Complaint Management System          |\n";
	cout<<"\t\t ================================================\n\n\n";

	cout<<"\t\t-------------------------------------------------\n";
	cout<<"\t\t|\t1. Customer \t\t\t\t|\n";
	cout<<"\t\t-------------------------------------------------\n";
	cout<<"\t\t-------------------------------------------------\n";
	cout<<"\t\t|\t2. Administrator \t\t\t|\n";
	cout<<"\t\t-------------------------------------------------\n";
	cout<<"\t\t-------------------------------------------------\n";
	cout<<"\t\t|\t3. EXIT \t\t\t\t|\n";
	cout<<"\t\t-------------------------------------------------\n\n";
	cout<<"\t\tInput an option: ";
	cin>>options;
	cout <<"________________________________\n\n";
	switch(options){
		case 1:
			admin.customer_storecomplaint();
			break;
		case 2:
			admin.admin_menu();
			break;
		case 3:
			break;
		
	}
	}while(options!=3);
		cout<<"thank you"<<endl;
}
void Complaint::customer_storecomplaint(){
	int choice;
	system("cls");
	do{
	cout<<"\n";
    cout<<"\t\t ================================================\n";
	cout<<"\t\t\t|      Welcome to  User Menu      |\n";
	cout<<"\t\t ================================================\n\n\n";
	cout <<"\n \t\t\t1.Add Your Complaint Details\n";
	cout<<"\n \t\t\t2. Give ratings\n";
	cout<<"\n \t\t\t3. logout \n";
	cout <<"________________________________\n\n";
	cout<<"\t\t\t->Enter choice : ";
	cin>>choice;
	switch (choice){
		case 1:{
			ofstream file ("complaint.txt",ios::app);
	        cin.ignore(); 
	        static int i =1;
	        cout<<"\t\t\tName of user:"; 
	        getline(cin,customerName);
  	        cout<<"\t\t\tDate:dd/mm/yyyy:";
	    getline(cin,date);
	    cout << "\t\t\tComplaint Description ( 1000 words maximum ) :";
	    getline(cin,x);
	    
	    file <<i<<" |";
	    file <<customerName<<" |";
	    file <<date<<" |";
	    file <<x<<endl;
	    file<<"Pending |";
	    file.close();
	    i++;
	    cout<<"==========================================================================="<<endl;
        cout << "Complaint added Successfully"<<endl;
        cout<<"==========================================================================="<<endl;
        break;
        
    }
        case 2:{
			
        	cin.ignore();
        	ofstream rate("Ratings.txt",ios::app);
        	cout<<"\t\t\tEnter your review : "<<endl;
        	getline(cin,rating);
        	
        	rate << rating<<"|";
        	rate.close();
        	break;
        }
    }
	}while(choice!=3);
	system("cls");
}
void Complaint ::admin_menu(){
	int menu ;
	string userName;
	string userPassword;
	system("cls");
	cout<<"\n";
    cout<<"\t\t ===================================================\n";
	cout<<"\t\t |           Complaint Management System          |\n";
	cout<<"\t\t ===================================================\n\n\n";
    	cout<<"\t\t----------------------------------------------------\n";
    	cout<<"\t\t\t  Administrator / Staff Login      \n";
    	cout<<"\t\t----------------------------------------------------\n\n";
    	cout << "\n\n\t\tPlease enter your user name: ";
    	cin >> userName;
    	cout << "\n\n\t\tPlease enter your user password: ";
    	cin >> userPassword;
    	cin.ignore();
    	if (userName == "admin" && userPassword == "admin"){
    	   do{
    			
        cout<<"\n";
        cout<<"\t\t===================================================\n";
		cout<<"\t\t |           Welcome to Admin Menu           |\n";
		cout<<"\t\t===================================================\n\n\n";
		cout<<"\t\t--------------------------------------------------\n";
		cout<<"\t\t||\t1. Add , remove and update  employee     \t||\n";
		cout<<"\t\t||\t2. View Complaint\t\t\t\t ||\n";
		cout<<"\t\t||\t3. Update Complaint Status \t\t\t ||\n";
		cout<<"\t\t||\t4. delete  complaint (completed complaints only) ||\n";
		cout<<"\t\t||\t5. Print Complaint \t\t\t\t ||\n";
		cout<<"\t\t||\t6. Salary Monitoring \t\t\t\t ||\n";
		cout<<"\t\t||\t7. Logout\t\t\t\t\t ||\n";
		cout<<"\t\t--------------------------------------------------\n";
		cout<<"Enter choice: ";

		cin>>menu;
		
		switch(menu){
			case 1:
				modify_employee();
				break;
			case 2:
				view_complaint();
				break;
			case 3:
				Status_complaint();
				break;
		   // case 4:
		    //	delete_complaint();
		    //	break;
				
				
		}
			}while(menu!=7);
		}else{
			cout<<"\n\n\t\t-->Wrong user and Password.....Try again\n\n";
		}
}
void Complaint::modify_employee(){
	int number ;
	system("cls");
	do{
		cout<<"\n";
 	    cout<<"\t\t ================================================\n";
 	    cout<<"\t\t|         Employee Update Section           |\n";
 	    cout<<"\t\t ================================================\n\n\n";
		cout<<"1.employee entry \n";
		cout<<"2.employee Remove \n";
		cout<<"3.employee update \n";
		cout<<"4.Exit \n";
		cout<<"Enter choice : ";
		cin>>number ;
		cout<<"___________________________\n";
	   switch(number){
			case 1:
				employee_details();
				break;
			case 2:
				employee_remove();
				break;
			case 3:
				employee_update();
				break;
		//	case 4:
		//		delete_complaint();
		//		break ;
				
		}
	}while(number!=4);
		cout<<"thank you"<<endl;
}
void Complaint::employee_details(){

	int options;
	
	do{
		cout<<"\n";
 	cout<<"\t\t ================================================\n";
 	cout<<"\t\t|           Employee Update Section         |\n";
 	cout<<"\t\t ================================================\n\n\n";
		cout<<"1.electrical employees details \n";
		cout<<"2.Cleaning Staffs\n";
		cout<<"3.Plumber \n";
		cout<<"4.coach Maintainance \n";
		cout<<"5.Exit\n";
		cout<<"___________________________\n";
		cout<<"\t\t Enter choice : ";
		cin>>options;
		
		switch(options){
			case 1:{
				cout<<"Enter Number of employees to add :\n";
				int count;
	            cin>>count;
	            cin.ignore();
	            cout <<"Electrical_Workers details :\n";
	            ofstream file("Employee.txt", ios::out);
                file.close();
	            ofstream employee("Employee.txt",ios::app);
	            employee <<"\n[Electrical workers]\n";
	            for(int i =0;i<count;i++){
	        	    cout<<i+1<<" . ";
	        	    getline(cin,electrical_Worker[n]);
	        	    employee <<electrical_Worker[n]<<endl;
	        	    n++;
	           }
	           employee.close();
	           cout<<" *****YOUR ENTRY IS COMPLETED NOW HEADING BACK TO PREVIOUS MENU***** "<<endl;
	           	cout<<"___________________________\n";
	          break;
	       }
	        case 2:{
	        	
	        	cout<<"Enter Number of employees to add :\n";
	        	int count2;
	            cin>>count2;
	             cin.ignore();
	            ofstream file1("Employee.txt",ios::app);
	            file1<<"\n[Cleaning Workers]\n";
	            cout <<"Cleaning_Workers details :\n";
	            for(int i =0;i<count2;i++){
	        	    cout<<i+1<<" . ";
	        	    getline(cin,cleaning_Worker[m]);
	        	    file1 <<cleaning_Worker[m]<<endl;
	        	    m++;
	           }
	           file1.close();
	           cout<<" *****YOUR ENTRY IS COMPLETED NOW HEADING BACK TO PREVIOUS MENU***** "<<endl;
	           		cout<<"___________________________\n";
				break;
			}
	        case 3:{
	        	cout<<"Enter Number of employees to add :\n";
	        	int count3;
	            cin>>count3;
	             cin.ignore();
	            ofstream file2("Employee.txt",ios::app);
	            file2<<"\n[Plumbers]\n";
	            cout <<"Plumber details :\n";
	            for(int i =0;i<count3;i++){
	        	    cout<<i+1<<" . ";
	        	    getline(cin,Plumber[o]);
	        	    file2 <<Plumber[o]<<endl;
	        	    o++;
	           }
	           file2.close();
	           cout<<" *****YOUR ENTRY IS COMPLETED NOW HEADING BACK TO PREVIOUS MENU***** "<<endl;
	           		cout<<"___________________________\n";
				break;
			}
	        	
	        case 4:{
	        	cout<<"Enter Number of employees to add :\n";
	        	int count4;
	            cin>>count4;
	             cin.ignore();
	            ofstream employee("Employee.txt",ios::app);
	            employee<<"\n[Coach_Workers]\n";
	            cout <<"Coach repairing members details :\n";
	            for(int i =0;i<count4;i++){
	        	    cout<<i+1<<" . ";
	        	    getline(cin,coach_Workers[p]);
	        	    employee<<coach_Workers[p]<<endl;
	        	    p++;
	       }
	       employee.close();
	       cout<<" *****YOUR ENTRY IS COMPLETED NOW HEADING BACK TO PREVIOUS MENU***** "<<endl;
	       		cout<<"___________________________\n";
				break;
			}
	        	
		}
	}while(options!=5);
}

void Complaint::employee_remove_section(string sectionName){
	           cout<<"\t\t\t "<<sectionName<<" Details :"<<endl;

               ifstream file("Employee.txt");
               string line;
                bool inSection = false;

                while(getline(file, line)){
                    if(line == sectionName){
                      inSection = true;
                      continue;
                    }
                if(line.size()>0 && line[0]=='['){
                     inSection = false;
                   }
                if(inSection && line != ""){
                     cout << line << endl;
                   }
                 }
             file.close();

             cout<<"___________________________\n";

             string deleteline, line2;
  
             cout <<"  \t\t-> Enter the Exact name to remove  :"<<endl;

            cin.ignore();  
            getline(cin, deleteline);

            ifstream file2("Employee.txt");
           ofstream temp("temp.txt");

           bool insection1 = false;

            while(getline(file2, line2)){
                if(line2 == sectionName){
                 insection1 = true;
                 temp << line2 << endl;
                  continue;
                }
                 if(line2.size()>0 && line2[0]=='['){
                   insection1 = false;
                    temp << line2 << endl;
                    continue;
                }

                 if(insection1){
                     if(line2 != deleteline){
                        temp << line2 << endl;
                     }
                  } else {
                      temp << line2 << endl;
                   }
                 }

                 file2.close();
                 temp.close();

                 remove("Employee.txt");
                 rename("temp.txt", "Employee.txt");

                 cout<<" \t*** EMPLOYEE DELETED SUCCESSFULLY ***\n";
               //updated employee details 
               ifstream check1("Employee.txt");
               bool section1 = false;
              cout<<"\n -> "<<sectionName<<" Workers:\n";

              while(getline(check1, line2)){
                   if(line2 == sectionName){
                      section1= true;
                         continue;
                   }
               if(line2.size()>0 && line2[0]=='['){
                    section1 = false;
                  }
                if(section1 && line2 != ""){
                   cout << line2 << endl;
                 }
                }
            check1.close();
}
void Complaint::employee_remove(){
	int choice2;
	do{
	cout<<"\n";
 	cout<<"\t\t ================================================\n";
 	cout<<"\t\t|           Employee Update Section         |\n";
 	cout<<"\t\t ================================================\n\n\n";
    	cout<<"1.update electrical employees details \n";
		cout<<"2.update Cleaning Staffs details\n";
		cout<<"3.update Plumber details \n";
		cout<<"4.update coach Maintainance workers details \n";
		cout<<"5.Clear all details \n";
		cout<<"6.Exit \n";
		cout<<"___________________________\n";
		cout<<"\t\t Enter choice : ";
		cin>>choice2;
		
		switch(choice2){
			case 1:
                employee_remove_section("[Electrical workers]");
                break;
			case 2:
			    employee_remove_section("[Cleaning Workers]");
			    break;
			 
			case 3:
			    employee_remove_section("[Plumbers]");
			    break;
				
			case 4:
				employee_remove_section("[Coach_Workers]");
                break;
            case 5:
            	char confirm;
                cout << "Are you sure you want to delete all data? (y/n): ";
                cin >> confirm;
                string userName;
                string userPassword;

               if(confirm == 'y' || confirm == 'Y'){
                 	cout << "\n\n\t\tEnter your user again: ";
    	            cin >> userName;
    	            cout << "\n\n\t\tEnter your Password again: ";
    	            cin >> userPassword;
                  	cin.ignore();
               	     if(userName == "admin" && userPassword == "admin"){
               	     	ofstream file("Employee.txt", ios::out);
                        file.close();
                        cout << "File cleared!\n";
						}else{
							cout<<"Wrong Password \n";
						}
                }
                break;
		}
	}while(choice2!=6);
}
void Complaint::new_employee_add(string sectionName2,string arr[], int &count){
	        string line;
			ifstream inFile("Employee.txt");
			ofstream temp("temp.txt");
			bool inserted=false;
			while(getline(inFile,line)){
				temp<<line<<endl;
				if(line==sectionName2 && !inserted){
					cout<<" Enter the number of new employees to add :"<<endl;
				    int  l;
				    cin>>l;
				    cin.ignore();
					for(int i=0;i<l;i++){
					cout<<i+1<<" :"<<endl;
					getline(cin,arr[count]);
					temp<<arr[count]<<endl;
					count++;
				}
				inserted =true;
				}
			}
				inFile.close();
				temp.close();
				remove("Employee.txt");
				rename("temp.txt","Employee.txt");
				if(!inserted){
                    ofstream file("Employee.txt", ios::app);

                   cout<<"? Section not found. Creating new section...\n";
                   file << "\n" << sectionName2 << endl;

                   cout<<" Enter the number of new employees to add :"<<endl;
                     int l;
                    cin>>l;
                    cin.ignore();

                   for(int i=0;i<l;i++){
                        cout<<i+1<<" :"<<endl;
                         getline(cin, arr[count]);
                      file << arr[count] << endl;
                       count++;
                    }

                      file.close();
                   }
				cout<<"->>> \tEmployee added successflly\n"<<endl;
				
}
void Complaint::employee_update(){
	int choice ;
	do{
		cout<<"\n";
 	cout<<"\t\t ================================================\n";
 	cout<<"\t\t|           Employee Update Section         |\n";
 	cout<<"\t\t ================================================\n\n\n";
		cout<<"_*___________ EMPLOYEE UPDATE MENU_____________*_\n";
		cout <<" 1. Electrical workers \n";
		cout<<" 2. Cleaning Workers \n";
		cout <<" 3. Plumbers \n";
		cout<<" 4. Coach Workers \n";
		cout<<" 5.Exit menu \n";
		
		cout<<"Enter choice :"<<endl;
		cin>>choice ;
		switch(choice){
			case 1:
				new_employee_add("[Electrical workers]",electrical_Worker,n);
				break;
			case 2:
			new_employee_add("[Cleaning Workers]",cleaning_Worker,m);
				break;
			case 3:
				new_employee_add("[Plumbers]",Plumber,o);
				break;
			case 4:
				new_employee_add("[Coach_Workers]",coach_Workers,p);
				break;
		}
		
	}while(choice!=5);
}
void Complaint::view_complaint(){
	system("cls");
	cout<<"\n";
    cout<<"\t\t ================================================\n";
	cout<<"\t\t|                Complaint Details               |\n";
	cout<<"\t\t ================================================\n\n\n";
	ifstream file ("complaint.txt");
	if(!file){
		cout<<" File not found! \n"<<endl;
		return;
	}
	
	int search_no;
	cout<<" --> Enter the complaint number to search or view \n";
	cin>>search_no;
	int complaint_number;
	string customerName;
	string date;
	string x;
	string status ,employee;
	bool found = false;
	while(file>> complaint_number){ // reads the complaint number in file 
		file.ignore();//skip the next charactr '\'
		getline(file,customerName ,'|'); // read until next '\'
		getline (file,date,'|');
		getline(file,x);
		getline(file ,status,'|');
		getline(file , employee);
		
		if (complaint_number==search_no){
			cout<<"\n Complaint found : \n";
			cout<<"-------------------------------\n";
			cout<<"Complaint No.: "<<complaint_number<<endl;
			cout<<"Name : "<<customerName<<endl;
			cout<<"Date: "<<date<<endl;
			cout<<"Description: "<<x<<endl;
			cout<<"Status: "<<status<<endl;
			cout<<"Assigned to :"<<employee<<endl;
			cout<<"-------------------------------\n";
			found=true;
			break;
		}
	}
	if(!found){
		cout<<" Complaint not found!\n";
	}
	file.close();
}
void Complaint::Status_complaint(){
    int search_no;
    cout << "Enter complaint number to update status: ";
    cin >> search_no;

    ifstream file("complaint.txt");
    ofstream temp("temp.txt");

    int comp_no;
    string name, date, desc, status, employee;
    bool found = false;

    while(file >> comp_no) {
        file.ignore();
        getline(file, name, '|');
        getline(file, date, '|');
        getline(file, desc, '|');
        getline(file, status, '|');
        getline(file, employee);

        if(comp_no == search_no) {
            found = true;

            cout<<"Current Status: "<<status<<endl;
            cout<<"\t1. Assign Employee\n\t2. Mark In Progress\n\t3. Mark Resolved\n";
            int choice;
            cin >> choice;
            cin.ignore();

            if(choice == 1) {
                cout<<"Enter employee name: ";
                getline(cin, employee);
                status = "In Progress";
            }
            else if(choice == 2) {
                status = "In Progress";
            }
            else if(choice == 3) {
                status = "Resolved";
            }
        }

        temp << comp_no<<"|"<<name<<"|"<<date<<"|"<<desc<<"|"<<status<<"|"<<employee<<endl;
    }

    file.close();
    temp.close();

    remove("complaint.txt");
    rename("temp.txt", "complaint.txt");

    if(found){
    	cout<<"\tStatus updated successfully\n";
	}else{
		cout<<"\t Complaint not found\n";
	}   
}
//void Complaint::delete_complaint(){
//\\	ofstream file("complaint.txt", ios::out);
 //  \\ file.close();
//}
	

