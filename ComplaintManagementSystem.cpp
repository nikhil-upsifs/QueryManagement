#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct ComplaintRecord {
    int number{};
    string customerName;
    string date;
    string description;
    string status = "Pending";
};

class ComplaintManagementSystem {
private:
    const string complaintFile = "complaint.txt";
    const string employeeFile = "Employee.txt";
    const string ratingsFile = "Ratings.txt";

    vector<ComplaintRecord> complaints;
    vector<string> ratings;
    map<string, vector<string>> employees;

    void loadData() {
        loadComplaints();
        loadEmployees();
        loadRatings();
    }

    void loadComplaints() {
        complaints.clear();
        ifstream file(complaintFile);
        string line;

        while (getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            vector<string> parts;
            string part;
            stringstream ss(line);
            while (getline(ss, part, '|')) {
                parts.push_back(part);
            }

            if (parts.size() < 4) {
                continue;
            }

            ComplaintRecord record;
            try {
                record.number = stoi(parts[0]);
            } catch (...) {
                continue;
            }

            record.customerName = parts[1];
            record.date = parts[2];
            record.description = parts[3];
            record.status = (parts.size() >= 5 && !parts[4].empty()) ? parts[4] : "Pending";
            complaints.push_back(record);
        }
    }

    void saveComplaints() const {
        ofstream file(complaintFile, ios::trunc);
        for (const ComplaintRecord& record : complaints) {
            file << record.number << '|'
                 << record.customerName << '|'
                 << record.date << '|'
                 << record.description << '|'
                 << record.status << '\n';
        }
    }

    void loadEmployees() {
        employees.clear();
        employees["Electrical workers"] = {};
        employees["Cleaning Workers"] = {};
        employees["Plumbers"] = {};
        employees["Coach Workers"] = {};

        ifstream file(employeeFile);
        string line;
        string currentSection;

        while (getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            if (line.front() == '[' && line.back() == ']') {
                currentSection = line.substr(1, line.size() - 2);
                if (!employees.count(currentSection)) {
                    employees[currentSection] = {};
                }
                continue;
            }

            if (!currentSection.empty()) {
                employees[currentSection].push_back(line);
            }
        }
    }

    void saveEmployees() const {
        ofstream file(employeeFile, ios::trunc);
        const vector<string> sections = {
            "Electrical workers",
            "Cleaning Workers",
            "Plumbers",
            "Coach Workers"
        };

        for (const string& section : sections) {
            file << '[' << section << ']' << '\n';
            auto it = employees.find(section);
            if (it != employees.end()) {
                for (const string& name : it->second) {
                    file << name << '\n';
                }
            }
            file << '\n';
        }
    }

    void loadRatings() {
        ratings.clear();
        ifstream file(ratingsFile);
        string line;

        while (getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            stringstream ss(line);
            string review;
            while (getline(ss, review, '|')) {
                if (!review.empty()) {
                    ratings.push_back(review);
                }
            }
        }
    }

    void saveRatings() const {
        ofstream file(ratingsFile, ios::trunc);
        for (const string& review : ratings) {
            file << review << "|\n";
        }
    }

    static void clearScreen() {
        system("cls");
    }

    static void pauseScreen() {
        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    static int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
        }
    }

    static string readNonEmptyLine(const string& prompt) {
        string value;
        while (true) {
            cout << prompt;
            getline(cin, value);
            if (!value.empty()) {
                return value;
            }
            cout << "Input cannot be empty. Please try again.\n";
        }
    }

    bool complaintExists(int complaintNumber) const {
        for (const ComplaintRecord& complaint : complaints) {
            if (complaint.number == complaintNumber) {
                return true;
            }
        }
        return false;
    }

    ComplaintRecord* findComplaint(int complaintNumber) {
        for (ComplaintRecord& complaint : complaints) {
            if (complaint.number == complaintNumber) {
                return &complaint;
            }
        }
        return nullptr;
    }

    const ComplaintRecord* findComplaint(int complaintNumber) const {
        for (const ComplaintRecord& complaint : complaints) {
            if (complaint.number == complaintNumber) {
                return &complaint;
            }
        }
        return nullptr;
    }

    string chooseDepartment() {
        while (true) {
            clearScreen();
            cout << "========================================\n";
            cout << "         Employee Department Menu       \n";
            cout << "========================================\n";
            cout << "1. Electrical workers\n";
            cout << "2. Cleaning Workers\n";
            cout << "3. Plumbers\n";
            cout << "4. Coach Workers\n";
            cout << "5. Back\n\n";

            int choice = readInt("Enter your choice: ");
            switch (choice) {
                case 1: return "Electrical workers";
                case 2: return "Cleaning Workers";
                case 3: return "Plumbers";
                case 4: return "Coach Workers";
                case 5: return "";
                default:
                    cout << "Please choose a valid option.\n";
                    pauseScreen();
            }
        }
    }

    void addComplaint(bool addedByAdmin) {
        clearScreen();
        cout << "========================================\n";
        cout << "          Add New Complaint             \n";
        cout << "========================================\n";

        int complaintNumber = readInt("Enter complaint number: ");
        if (complaintExists(complaintNumber)) {
            cout << "A complaint with this number already exists.\n";
            pauseScreen();
            return;
        }

        ComplaintRecord record;
        record.number = complaintNumber;
        record.customerName = readNonEmptyLine("Enter customer name: ");
        record.date = readNonEmptyLine("Enter date (dd/mm/yyyy): ");
        record.description = readNonEmptyLine("Enter complaint description: ");
        record.status = addedByAdmin ? "In Progress" : "Pending";

        complaints.push_back(record);
        saveComplaints();

        cout << "\nComplaint added successfully.\n";
        pauseScreen();
    }

    void addRating() {
        clearScreen();
        cout << "========================================\n";
        cout << "             Add Rating                 \n";
        cout << "========================================\n";

        string review = readNonEmptyLine("Write your review: ");
        ratings.push_back(review);
        saveRatings();

        cout << "\nThank you for your feedback.\n";
        pauseScreen();
    }

    void viewAllComplaints() const {
        clearScreen();
        cout << "========================================\n";
        cout << "            Complaint List              \n";
        cout << "========================================\n";

        if (complaints.empty()) {
            cout << "No complaints found.\n";
            pauseScreen();
            return;
        }

        for (const ComplaintRecord& complaint : complaints) {
            cout << "Complaint No : " << complaint.number << '\n';
            cout << "Name         : " << complaint.customerName << '\n';
            cout << "Date         : " << complaint.date << '\n';
            cout << "Status       : " << complaint.status << '\n';
            cout << "Description  : " << complaint.description << '\n';
            cout << "----------------------------------------\n";
        }

        pauseScreen();
    }

    void searchComplaint() const {
        clearScreen();
        cout << "========================================\n";
        cout << "            Search Complaint            \n";
        cout << "========================================\n";

        int complaintNumber = readInt("Enter complaint number: ");
        const ComplaintRecord* complaint = findComplaint(complaintNumber);

        if (!complaint) {
            cout << "Complaint not found.\n";
            pauseScreen();
            return;
        }

        cout << "\nComplaint found:\n";
        cout << "Complaint No : " << complaint->number << '\n';
        cout << "Name         : " << complaint->customerName << '\n';
        cout << "Date         : " << complaint->date << '\n';
        cout << "Status       : " << complaint->status << '\n';
        cout << "Description  : " << complaint->description << '\n';
        pauseScreen();
    }

    void updateComplaintStatus() {
        clearScreen();
        cout << "========================================\n";
        cout << "         Update Complaint Status        \n";
        cout << "========================================\n";

        int complaintNumber = readInt("Enter complaint number: ");
        ComplaintRecord* complaint = findComplaint(complaintNumber);

        if (!complaint) {
            cout << "Complaint not found.\n";
            pauseScreen();
            return;
        }

        cout << "\nCurrent status: " << complaint->status << "\n";
        cout << "1. Pending\n";
        cout << "2. In Progress\n";
        cout << "3. Resolved\n";
        int choice = readInt("Choose new status: ");

        switch (choice) {
            case 1: complaint->status = "Pending"; break;
            case 2: complaint->status = "In Progress"; break;
            case 3: complaint->status = "Resolved"; break;
            default:
                cout << "Invalid option.\n";
                pauseScreen();
                return;
        }

        saveComplaints();
        cout << "Complaint status updated.\n";
        pauseScreen();
    }

    void deleteComplaint() {
        clearScreen();
        cout << "========================================\n";
        cout << "            Delete Complaint            \n";
        cout << "========================================\n";

        int complaintNumber = readInt("Enter complaint number to delete: ");
        auto it = find_if(
            complaints.begin(),
            complaints.end(),
            [complaintNumber](const ComplaintRecord& complaint) {
                return complaint.number == complaintNumber;
            }
        );

        if (it == complaints.end()) {
            cout << "Complaint not found.\n";
            pauseScreen();
            return;
        }

        if (it->status != "Resolved") {
            cout << "Only resolved complaints can be deleted.\n";
            pauseScreen();
            return;
        }

        complaints.erase(it);
        saveComplaints();
        cout << "Complaint deleted successfully.\n";
        pauseScreen();
    }

    void printComplaint() const {
        clearScreen();
        cout << "========================================\n";
        cout << "            Print Complaint             \n";
        cout << "========================================\n";

        int complaintNumber = readInt("Enter complaint number: ");
        const ComplaintRecord* complaint = findComplaint(complaintNumber);

        if (!complaint) {
            cout << "Complaint not found.\n";
            pauseScreen();
            return;
        }

        cout << "\n========== COMPLAINT RECEIPT ==========\n";
        cout << "Complaint Number : " << complaint->number << '\n';
        cout << "Customer Name    : " << complaint->customerName << '\n';
        cout << "Date             : " << complaint->date << '\n';
        cout << "Status           : " << complaint->status << '\n';
        cout << "Description      : " << complaint->description << '\n';
        cout << "=======================================\n";
        pauseScreen();
    }

    void showDepartmentEmployees(const string& department) const {
        auto it = employees.find(department);
        if (it == employees.end() || it->second.empty()) {
            cout << "No employees found in this department.\n";
            return;
        }

        for (size_t i = 0; i < it->second.size(); ++i) {
            cout << i + 1 << ". " << it->second[i] << '\n';
        }
    }

    void addEmployees() {
        string department = chooseDepartment();
        if (department.empty()) {
            return;
        }

        clearScreen();
        cout << "========================================\n";
        cout << "            Add Employees               \n";
        cout << "========================================\n";
        cout << "Department: " << department << "\n\n";

        int count = readInt("How many employees do you want to add? ");
        for (int i = 0; i < count; ++i) {
            string name = readNonEmptyLine("Enter employee name: ");
            employees[department].push_back(name);
        }

        saveEmployees();
        cout << "\nEmployee list updated successfully.\n";
        pauseScreen();
    }

    void removeEmployee() {
        string department = chooseDepartment();
        if (department.empty()) {
            return;
        }

        clearScreen();
        cout << "========================================\n";
        cout << "           Remove Employee              \n";
        cout << "========================================\n";
        cout << "Department: " << department << "\n\n";

        auto& departmentEmployees = employees[department];
        if (departmentEmployees.empty()) {
            cout << "No employees available to remove.\n";
            pauseScreen();
            return;
        }

        showDepartmentEmployees(department);
        int index = readInt("\nEnter employee number to remove: ");
        if (index < 1 || index > static_cast<int>(departmentEmployees.size())) {
            cout << "Invalid employee number.\n";
            pauseScreen();
            return;
        }

        cout << departmentEmployees[index - 1] << " removed successfully.\n";
        departmentEmployees.erase(departmentEmployees.begin() + index - 1);
        saveEmployees();
        pauseScreen();
    }

    void updateEmployeeName() {
        string department = chooseDepartment();
        if (department.empty()) {
            return;
        }

        clearScreen();
        cout << "========================================\n";
        cout << "           Update Employee              \n";
        cout << "========================================\n";
        cout << "Department: " << department << "\n\n";

        auto& departmentEmployees = employees[department];
        if (departmentEmployees.empty()) {
            cout << "No employees available to update.\n";
            pauseScreen();
            return;
        }

        showDepartmentEmployees(department);
        int index = readInt("\nEnter employee number to update: ");
        if (index < 1 || index > static_cast<int>(departmentEmployees.size())) {
            cout << "Invalid employee number.\n";
            pauseScreen();
            return;
        }

        string newName = readNonEmptyLine("Enter new employee name: ");
        departmentEmployees[index - 1] = newName;
        saveEmployees();

        cout << "Employee updated successfully.\n";
        pauseScreen();
    }

    void viewEmployees() const {
        clearScreen();
        cout << "========================================\n";
        cout << "            Employee Details            \n";
        cout << "========================================\n";

        const vector<string> sections = {
            "Electrical workers",
            "Cleaning Workers",
            "Plumbers",
            "Coach Workers"
        };

        for (const string& section : sections) {
            cout << '\n' << '[' << section << ']' << '\n';
            showDepartmentEmployees(section);
        }

        pauseScreen();
    }

    void employeeMenu() {
        while (true) {
            clearScreen();
            cout << "========================================\n";
            cout << "          Employee Management           \n";
            cout << "========================================\n";
            cout << "1. View employees\n";
            cout << "2. Add employees\n";
            cout << "3. Remove employee\n";
            cout << "4. Update employee name\n";
            cout << "5. Back\n\n";

            int choice = readInt("Enter your choice: ");
            switch (choice) {
                case 1: viewEmployees(); break;
                case 2: addEmployees(); break;
                case 3: removeEmployee(); break;
                case 4: updateEmployeeName(); break;
                case 5: return;
                default:
                    cout << "Please choose a valid option.\n";
                    pauseScreen();
            }
        }
    }

    void viewRatings() const {
        clearScreen();
        cout << "========================================\n";
        cout << "               Ratings                  \n";
        cout << "========================================\n";

        if (ratings.empty()) {
            cout << "No ratings available.\n";
            pauseScreen();
            return;
        }

        for (size_t i = 0; i < ratings.size(); ++i) {
            cout << i + 1 << ". " << ratings[i] << '\n';
        }

        pauseScreen();
    }

public:
    ComplaintManagementSystem() {
        loadData();
    }

    void customerMenu() {
        while (true) {
            clearScreen();
            cout << "========================================\n";
            cout << "             Customer Menu              \n";
            cout << "========================================\n";
            cout << "1. Register a complaint\n";
            cout << "2. Search complaint by number\n";
            cout << "3. Give rating / review\n";
            cout << "4. Back to main menu\n\n";

            int choice = readInt("Enter your choice: ");
            switch (choice) {
                case 1: addComplaint(false); break;
                case 2: searchComplaint(); break;
                case 3: addRating(); break;
                case 4: return;
                default:
                    cout << "Please choose a valid option.\n";
                    pauseScreen();
            }
        }
    }

    void adminMenu() {
        clearScreen();
        cout << "========================================\n";
        cout << "              Admin Login               \n";
        cout << "========================================\n";

        string username = readNonEmptyLine("Username: ");
        string password = readNonEmptyLine("Password: ");

        if (username != "admin" || password != "admin") {
            cout << "\nInvalid username or password.\n";
            pauseScreen();
            return;
        }

        while (true) {
            clearScreen();
            cout << "========================================\n";
            cout << "               Admin Menu               \n";
            cout << "========================================\n";
            cout << "1. Add complaint\n";
            cout << "2. View all complaints\n";
            cout << "3. Search complaint\n";
            cout << "4. Update complaint status\n";
            cout << "5. Delete resolved complaint\n";
            cout << "6. Print complaint\n";
            cout << "7. Manage employees\n";
            cout << "8. View ratings\n";
            cout << "9. Logout\n\n";

            int choice = readInt("Enter your choice: ");
            switch (choice) {
                case 1: addComplaint(true); break;
                case 2: viewAllComplaints(); break;
                case 3: searchComplaint(); break;
                case 4: updateComplaintStatus(); break;
                case 5: deleteComplaint(); break;
                case 6: printComplaint(); break;
                case 7: employeeMenu(); break;
                case 8: viewRatings(); break;
                case 9: return;
                default:
                    cout << "Please choose a valid option.\n";
                    pauseScreen();
            }
        }
    }

    void run() {
        while (true) {
            clearScreen();
            cout << "========================================\n";
            cout << "      Complaint Management System       \n";
            cout << "========================================\n";
            cout << "1. Customer\n";
            cout << "2. Administrator\n";
            cout << "3. Exit\n\n";

            int choice = readInt("Enter your choice: ");
            switch (choice) {
                case 1: customerMenu(); break;
                case 2: adminMenu(); break;
                case 3:
                    clearScreen();
                    cout << "Thank you for using the system.\n";
                    return;
                default:
                    cout << "Please choose a valid option.\n";
                    pauseScreen();
            }
        }
    }
};

int main() {
    ComplaintManagementSystem system;
    system.run();
    return 0;
}
