#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

using namespace std;

// Base user class
class User {
public:
    string firstname;
    string surname;
    string dob;
    string username;
    string password;

    virtual void getfullname() {
        cout << "#   Enter firstname: ";
        getline(cin, firstname);

        cout << "#   Enter surname: ";
        getline(cin, surname);

        cout << "#   Enter username: ";
        getline(cin, username);

        cout << "#   Enter password: ";
        getline(cin, password);
    }
};

class Child : public User {
public:
    string middlename;
    string mother;
    string father;
    string village;
    string chief;
    string district;

    void getfullname() override {
        cout << "###########################################" << endl;
        cout << "#          Child Registration form        #" << endl;
        cout << "###########################################" << endl;

        User::getfullname();
        cout << "#   Enter middlename: ";
        getline(cin, middlename);
        cout << "#   Enter date of birth (dd-mm-yyyy): ";
        getline(cin, dob);
        cout << "#   Enter mother's name: ";
        getline(cin, mother);
        cout << "#   Enter father's name: ";
        getline(cin, father);
        cout << "#   Enter village: ";
        getline(cin, village);
        cout << "#   Enter chief: ";
        getline(cin, chief);
        cout << "#   Enter district: ";
        getline(cin, district);

        cout << "###########################################" << endl;
    }

    string generateChildRecordID() {
        string firstPart = firstname.substr(0, 3);
        string secondPart = surname.substr(0, 3);
        string datePart = dob.substr(0, 2) + dob.substr(3, 2) + dob.substr(6, 4);

        for (char &c : firstPart) c = toupper(c);
        for (char &c : secondPart) c = toupper(c);
        for (char &c : datePart) c = toupper(c);

        return firstPart + "-" + secondPart + "-" + datePart + "-";
    }

    string saveToCSV() {
        ofstream file("Children.csv", ios::app);
        string recordID; // Declare recordID variable to store ID

        if (file.is_open()) {
            if (file.tellp() == 0) {
                file << "Record ID,Full Name,Date of Birth,Mother's Name,Father's Name,Village,Chief,District\n";
            }

            recordID = generateChildRecordID(); // Generate the Record ID
            file << recordID << "," << firstname << " " << middlename << " " << surname << ","
                 << dob << "," << mother << "," << father << ","
                 << village << "," << chief << "," << district << "\n";

            file.close();
            cout << "Child registered successfully in CSV!" << endl;
        } else {
            cout << "Unable to open file for writing." << endl;
        }

        return recordID; // Return the generated Record ID
    }

    void readChildrenRecords() {
        ifstream file("Children.csv");
        if (!file.is_open()) {
            cout << "Unable to open Children.csv for reading." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            cout << line << endl; // Print each line (record)
        }

        file.close();
    }

    void updateChildRecord(const string& recordID) {
        vector<string> records;
        ifstream file("Children.csv");
        string line;
        bool found = false;

        while (getline(file, line)) {
            if (line.find(recordID) != string::npos) {
                cout << "Updating record: " << line << endl;
                getfullname(); // Get new details
                string updatedRecord = generateChildRecordID() + firstname + " " + middlename + " " + surname + ","
                                       + dob + "," + mother + "," + father + "," + village + "," + chief + "," + district;
                records.push_back(updatedRecord);
                found = true;
            } else {
                records.push_back(line);
            }
        }
        file.close();

        if (found) {
            ofstream outFile("Children.csv");
            for (const auto& rec : records) {
                outFile << rec << "\n"; // Write back all records
            }
            outFile.close();
            cout << "Child record updated successfully!" << endl;
            readChildrenRecords(); // Show records after update
        } else {
            cout << "Record ID not found." << endl;
        }
    }

    void deleteChildRecord(const string& recordID) {
        vector<string> records;
        ifstream file("Children.csv");
        string line;
        bool found = false;

        while (getline(file, line)) {
            if (line.find(recordID) == string::npos) {
                records.push_back(line); // Keep records not matching the ID
            } else {
                cout << "Deleting record: " << line << endl;
                found = true;
            }
        }
        file.close();

        if (found) {
            ofstream outFile("Children.csv");
            for (const auto& rec : records) {
                outFile << rec << "\n"; // Write back remaining records
            }
            outFile.close();
            cout << "Child record deleted successfully!" << endl;
            readChildrenRecords(); // Show records after deletion
        } else {
            cout << "Record ID not found." << endl;
        }
    }
};

class Doctor : public User {
public:
    string Resident;
    string hospital_Address;
    string cellphone;
    string practice_number;

    void doctorinfo() {
        cout << "##########################################" << endl;
        cout << "#         Doctor Registration form       #" << endl;
        cout << "##########################################" << endl;

        User::getfullname();
        cout << "#   Enter practice number: ";
        getline(cin, practice_number);
        cout << "#   Enter Residence (Hospital/Clinic): ";
        getline(cin, Resident);
        cout << "#   Enter Hospital Address: ";
        getline(cin, hospital_Address);
        cout << "#   Enter doctor cellphone: ";
        getline(cin, cellphone);

        cout << "###########################################" << endl;
    }

    void saveToCSV() {
        ofstream file("Doctors.csv", ios::app);
        if (file.is_open()) {
            if (file.tellp() == 0) {
                file << "Full Name,Practice Number,Residence,Hospital Address,Cellphone\n";
            }
            file << firstname << " " << surname << "," << practice_number << "," << Resident << ","
                 << hospital_Address << "," << cellphone << "\n";
            file.close();
            cout << "Doctor registered successfully in CSV!" << endl;
        } else {
            cout << "Unable to open file for writing." << endl;
        }
    }

    void readDoctorRecords() {
        ifstream file("Doctors.csv");
        if (!file.is_open()) {
            cout << "Unable to open Doctors.csv for reading." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            cout << line << endl; // Print each line (record)
        }

        file.close();
    }
};

class Nurse : public User {
private:
    string title;
    string clinic;
    string clinic_Address;
    string practice_number;
    string cellphone;

public:
    void Nurseinfo() {
        cout << "#########################################\n";
        cout << "#          Nurse Registration Form      #\n";
        cout << "#########################################\n";

        cout << "#   Enter Title: ";
        getline(cin, title);
        User::getfullname();

        cout << "#   Enter practice number: ";
        getline(cin, practice_number);
        cout << "#   Enter clinic: ";
        getline(cin, clinic);
        cout << "#   Enter Clinic Address: ";
        getline(cin, clinic_Address);
        cout << "#   Enter cellphone: ";
        getline(cin, cellphone);

        cout << "#########################################\n";
    }

    void saveToCSV() {
        ofstream file("Nurses.csv", ios::app);
        if (file.is_open()) {
            if (file.tellp() == 0) {
                file << "Title,Full Name,Practice Number,Clinic,Clinic Address,Cellphone\n";
            }
            file << title << "," << firstname << " " << surname << "," << practice_number << ","
                 << clinic << "," << clinic_Address << "," << cellphone << "\n";
            file.close();
            cout << "Nurse registered successfully in CSV!" << endl;
        } else {
            cout << "Unable to open file for writing." << endl;
        }
    }

    void readNurseRecords() {
        ifstream file("Nurses.csv");
        if (!file.is_open()) {
            cout << "Unable to open Nurses.csv for reading." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            cout << line << endl; // Print each line (record)
        }

        file.close();
    }
};

class Treatment_Record {
public:
    string treatment;
    string child_record;
    string weight;
    string height;
    string clinic;

    virtual void Records() {
        cout << "#   Enter treatment: ";
        getline(cin, treatment);
        cout << "#   Enter child record: ";
        getline(cin, child_record);
        cout << "#   Enter weight: ";
        getline(cin, weight);
        cout << "#   Enter height: ";
        getline(cin, height);
        cout << "#   Enter clinic: ";
        getline(cin, clinic);
    }

    void saveToCSV() {
        ofstream file("TreatmentRecords.csv", ios::app);
        if (file.is_open()) {
            if (file.tellp() == 0) {
                file << "Treatment,Child Record,Weight,Height,Clinic\n";
            }
            file << treatment << "," << child_record << "," << weight << "," << height << "," << clinic << "\n";
            file.close();
            cout << "Treatment record saved successfully!" << endl;
        } else {
            cout << "Unable to open file for writing." << endl;
        }
    }

    void readTreatmentRecords() {
        ifstream file("TreatmentRecords.csv");
        if (!file.is_open()) {
            cout << "Unable to open TreatmentRecords.csv for reading." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            cout << line << endl; // Print each line (record)
        }

        file.close();
    }
};

class Vaccination {
public:
    string vaccine;
    string child_record;
    string date;
    string clinic;

    virtual void Records() {
        cout << "#   Enter vaccine: ";
        getline(cin, vaccine);
        cout << "#   Enter child record: ";
        getline(cin, child_record);
        cout << "#   Enter date (dd-mm-yyyy): ";
        getline(cin, date);
        cout << "#   Enter clinic: ";
        getline(cin, clinic);
    }

    void saveToCSV() {
        ofstream file("Vaccinations.csv", ios::app);
        if (file.is_open()) {
            if (file.tellp() == 0) {
                file << "Vaccine,Child Record,Date,Clinic\n";
            }
            file << vaccine << "," << child_record << "," << date << "," << clinic << "\n";
            file.close();
            cout << "Vaccination record saved successfully!" << endl;
        } else {
            cout << "Unable to open file for writing." << endl;
        }
    }

    void readVaccinationRecords() {
        ifstream file("Vaccinations.csv");
        if (!file.is_open()) {
            cout << "Unable to open Vaccinations.csv for reading." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            cout << line << endl; // Print each line (record)
        }

        file.close();
    }
};

class Medical {
public:
    string report;
    string child_record;
    string date;

    virtual void Records() {
        cout << "#   Enter report: ";
        getline(cin, report);
        cout << "#   Enter child record: ";
        getline(cin, child_record);
        cout << "#   Enter date (dd-mm-yyyy): ";
        getline(cin, date);
    }

    void saveToCSV() {
        ofstream file("MedicalReports.csv", ios::app);
        if (file.is_open()) {
            if (file.tellp() == 0) {
                file << "Report,Child Record,Date\n";
            }
            file << report << "," << child_record << "," << date << "\n";
            file.close();
            cout << "Medical report saved successfully!" << endl;
        } else {
            cout << "Unable to open file for writing." << endl;
        }
    }

    void readMedicalRecords() {
        ifstream file("MedicalReports.csv");
        if (!file.is_open()) {
            cout << "Unable to open MedicalReports.csv for reading." << endl;
            return;
        }

        string line;
        while (getline(file, line)) {
            cout << line << endl; // Print each line (record)
        }

        file.close();
    }
};

int main() {
    int choice;
    Child child;
    Doctor doctor;
    Nurse nurse;
    Treatment_Record treatment;
    Vaccination vaccination;
    Medical medical;

    do {
        cout << "\nMenu:\n";
        cout << "1. Register Child\n";
        cout << "2. Update Child Record\n";
        cout << "3. Delete Child Record\n";
        cout << "4. Display Children Records\n";
        cout << "5. Register Doctor\n";
        cout << "6. Display Doctor Records\n";
        cout << "7. Register Nurse\n";
        cout << "8. Display Nurse Records\n";
        cout << "9. Add Treatment Record\n";
        cout << "10. Display Treatment Records\n";
        cout << "11. Add Vaccination Record\n";
        cout << "12. Display Vaccination Records\n";
        cout << "13. Add Medical Report\n";
        cout << "14. Display Medical Reports\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Clear the input buffer

        switch (choice) {
            case 1: {
                child.getfullname();
                string recordID = child.saveToCSV(); // Save to CSV and get the Record ID
                cout << "Child Record ID generated: " << recordID << endl; // Display the ID
                break;
            }
            case 2: {
                string recordID;
                cout << "#   Enter Child Record ID to update: ";
                getline(cin, recordID);
                child.updateChildRecord(recordID);
                break;
            }
            case 3: {
                string recordID;
                cout << "#   Enter Child Record ID to delete: ";
                getline(cin, recordID);
                child.deleteChildRecord(recordID);
                break;
            }
            case 4:
                child.readChildrenRecords();
                break;
            case 5:
                doctor.doctorinfo();
                doctor.saveToCSV();
                break;
            case 6:
                doctor.readDoctorRecords();
                break;
            case 7:
                nurse.Nurseinfo();
                nurse.saveToCSV();
                break;
            case 8:
                nurse.readNurseRecords();
                break;
            case 9:
                treatment.Records();
                treatment.saveToCSV();
                break;
            case 10:
                treatment.readTreatmentRecords();
                break;
            case 11:
                vaccination.Records();
                vaccination.saveToCSV();
                break;
            case 12:
                vaccination.readVaccinationRecords();
                break;
            case 13:
                medical.Records();
                medical.saveToCSV();
                break;
            case 14:
                medical.readMedicalRecords();
                break;
            case 0:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 0);

    return 0;
}
