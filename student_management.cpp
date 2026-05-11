#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// ---------- Constants ----------
const string DB_FILE = "students.csv";

// ---------- Login ----------
bool login()
{
    string username, password;
    const string correctUsername = "admin";
    const string correctPassword = "admin123";

    cout << "\t\t\t*************************************************\n";
    cout << "\t\t\t*                                               *\n";
    cout << "\t\t\t*       -----------------------------           *\n";
    cout << "\t\t\t*          STUDENT DATA MANAGEMENT              *\n";
    cout << "\t\t\t*       -----------------------------           *\n";
    cout << "\t\t\t*                                               *\n";
    cout << "\t\t\t*             Brought To You By                 *\n";
    cout << "\t\t\t*         1. Asliraf Samaylan                   *\n";
    cout << "\t\t\t*         2. Suraia Tabassoom Ruhi              *\n";
    cout << "\t\t\t*         3. Sumaia Tarannoom Mahi              *\n";
    cout << "\t\t\t*                                               *\n";
    cout << "\t\t\t*************************************************\n\n";

    cout << "    -------------------------------\n";
    cout << "               LOGIN\n";
    cout << "    -------------------------------\n\n";

    cout << "ENTER USERNAME: ";
    cin >> username;
    cout << "ENTER PASSWORD: ";
    cin >> password;

    if (username == correctUsername && password == correctPassword)
    {
        cout << "\nWELCOME! LOGIN SUCCESSFUL.\n\n";
        return true;
    }
    else
    {
        cout << "\nINVALID CREDENTIALS. ACCESS DENIED.\n";
        return false;
    }
}

// ---------- Student Node ----------
struct Student
{
    string id;
    string name;
    int age;
    float cgpa;
    string major;
    Student *next;
};

// ---------- Determine Major from ID ----------
string getMajorFromID(const string &id)
{
    if (id.find("CE") != string::npos)
        return "CCE";
    else if (id.find("C") != string::npos)
        return "CSE";
    else if (id.find("E") != string::npos)
        return "EEE";
    else
        return "Others";
}

// ---------- MajorLinkedList ----------
class MajorLinkedList
{
private:
    Student *head;
    string majorName;

public:
    MajorLinkedList(const string &name) : head(nullptr), majorName(name) {}

    // ---------- Add ----------
    void addStudent(const string &id, const string &name, int age, float cgpa, const string &major, bool silent = false)
    {
        Student *newStudent = new Student{id, name, age, cgpa, major, nullptr};
        if (!head)
        {
            head = newStudent;
        }
        else
        {
            Student *temp = head;
            while (temp->next)
                temp = temp->next;
            temp->next = newStudent;
        }
        if (!silent)
            cout << "Student added successfully to " << major << " major!\n";
    }

    // ---------- Display ----------
    void displayStudents() const
    {
        if (!head)
        {
            cout << "  No students enrolled.\n";
            return;
        }

        cout << "\n| " << setw(12) << left << "ID"
             << " | " << setw(22) << left << "Name"
             << " | " << setw(5) << left << "Age"
             << " | " << setw(6) << left << "CGPA"
             << " | " << setw(8) << left << "Major"
             << " |\n";
        cout << string(67, '-') << '\n';

        Student *temp = head;
        while (temp)
        {
            cout << "| " << setw(12) << left << temp->id
                 << " | " << setw(22) << left << temp->name
                 << " | " << setw(5) << left << temp->age
                 << " | " << setw(6) << left << fixed << setprecision(2) << temp->cgpa
                 << " | " << setw(8) << left << temp->major
                 << " |\n";
            temp = temp->next;
        }
    }

    // ---------- Search ----------
    bool searchStudent(const string &id)
    {
        Student *temp = head;
        while (temp)
        {
            if (temp->id == id)
            {
                cout << "\nStudent Found:\n";
                cout << "| " << setw(12) << left << temp->id
                     << " | " << setw(22) << left << temp->name
                     << " | " << setw(5) << left << temp->age
                     << " | " << setw(6) << left << fixed << setprecision(2) << temp->cgpa
                     << " | " << setw(8) << left << temp->major
                     << " |\n";
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    // ---------- Update ----------
    bool updateStudent(const string &id)
    {
        Student *temp = head;
        while (temp)
        {
            if (temp->id == id)
            {
                cout << "\nEnter New Name: ";
                cin.ignore();
                getline(cin, temp->name);
                cout << "Enter New Age: ";
                cin >> temp->age;
                cout << "Enter New CGPA: ";
                cin >> temp->cgpa;

                cout << "\nStudent updated successfully:\n";
                cout << "| " << setw(12) << left << temp->id
                     << " | " << setw(22) << left << temp->name
                     << " | " << setw(5) << left << temp->age
                     << " | " << setw(6) << left << fixed << setprecision(2) << temp->cgpa
                     << " | " << setw(8) << left << temp->major
                     << " |\n";
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    // ---------- Delete ----------
    bool deleteStudent(const string &id)
    {
        Student *temp = head;
        Student *prev = nullptr;

        while (temp)
        {
            if (temp->id == id)
            {
                if (prev)
                    prev->next = temp->next;
                else
                    head = temp->next;
                delete temp;
                cout << "Student deleted successfully.\n";
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }

    // ---------- File: Save (append this major's records) ----------
    void saveToFile(ofstream &out) const
    {
        Student *temp = head;
        while (temp)
        {
            // Format: id|name|age|cgpa|major
            out << temp->id << "|"
                << temp->name << "|"
                << temp->age << "|"
                << fixed << setprecision(2) << temp->cgpa << "|"
                << temp->major << "\n";
            temp = temp->next;
        }
    }

    // ---------- File: Load from a parsed record ----------
    void loadStudent(const string &id, const string &name, int age, float cgpa, const string &major)
    {
        addStudent(id, name, age, cgpa, major, true); // silent = no console output
    }

    // ---------- Destructor ----------
    ~MajorLinkedList()
    {
        while (head)
        {
            Student *toDelete = head;
            head = head->next;
            delete toDelete;
        }
    }
};

// ---------- CourseManager ----------
class CourseManager
{
private:
    vector<string> courses;

public:
    void addCourse(const string &course)
    {
        courses.push_back(course);
    }

    void displayCourses() const
    {
        if (courses.empty())
        {
            cout << "No courses available.\n";
            return;
        }
        cout << "\n--- Available Courses ---\n";
        cout << "| " << setw(4) << left << "No."
             << " | " << setw(32) << left << "Course Name"
             << " |\n";
        cout << string(42, '-') << '\n';
        for (size_t i = 0; i < courses.size(); ++i)
        {
            cout << "| " << setw(4) << left << i + 1
                 << " | " << setw(32) << left << courses[i]
                 << " |\n";
        }
    }
};

// ---------- File I/O ----------

// Save all majors to CSV
void saveAllToFile(MajorLinkedList &CSE, MajorLinkedList &EEE,
                  MajorLinkedList &CCE, MajorLinkedList &Others)
{
    ofstream out(DB_FILE);
    if (!out.is_open())
    {
        cout << "[Warning] Could not save to file.\n";
        return;
    }
    CSE.saveToFile(out);
    EEE.saveToFile(out);
    CCE.saveToFile(out);
    Others.saveToFile(out);
    out.close();
}

// Load all records from CSV into correct major list
void loadFromFile(MajorLinkedList &CSE, MajorLinkedList &EEE,
                  MajorLinkedList &CCE, MajorLinkedList &Others)
{
    ifstream in(DB_FILE);
    if (!in.is_open())
        return; // No file yet — first run

    string line;
    int loaded = 0;
    while (getline(in, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);
        string id, name, ageStr, cgpaStr, major;

        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, ageStr, '|');
        getline(ss, cgpaStr, '|');
        getline(ss, major, '|');

        if (id.empty() || name.empty())
            continue;

        int age = stoi(ageStr);
        float cgpa = stof(cgpaStr);

        if (major == "CSE")
            CSE.loadStudent(id, name, age, cgpa, major);
        else if (major == "EEE")
            EEE.loadStudent(id, name, age, cgpa, major);
        else if (major == "CCE")
            CCE.loadStudent(id, name, age, cgpa, major);
        else
            Others.loadStudent(id, name, age, cgpa, major);

        loaded++;
    }
    in.close();

    if (loaded > 0)
        cout << "[Database] Loaded " << loaded << " student record(s) from " << DB_FILE << ".\n";
}

// ---------- Main ----------
int main()
{
    // Login — exit if credentials are wrong
    if (!login())
        return 1;

    // Initialize major lists
    MajorLinkedList CSE("CSE"), EEE("EEE"), CCE("CCE"), Others("Others");

    // Load persisted data
    loadFromFile(CSE, EEE, CCE, Others);

    // Predefined courses
    CourseManager cseCourses, eeeCourses, cceCourses, otherCourses;

    cseCourses.addCourse("Data Structures and Algorithms");
    cseCourses.addCourse("Mathematics");
    cseCourses.addCourse("Physics");
    cseCourses.addCourse("Computer Programming 1");
    cseCourses.addCourse("Digital Logic Design");

    eeeCourses.addCourse("Circuits and Systems");
    eeeCourses.addCourse("Electromagnetics");
    eeeCourses.addCourse("Power Systems");
    eeeCourses.addCourse("Control Systems");

    cceCourses.addCourse("Wireless Communication");
    cceCourses.addCourse("Digital Signal Processing");
    cceCourses.addCourse("Data Networks");
    cceCourses.addCourse("Embedded Systems");

    otherCourses.addCourse("Basic English");
    otherCourses.addCourse("Introduction to Psychology");
    otherCourses.addCourse("Environmental Science");

    int choice;
    do
    {
        cout << "\n--- Student and Course Management System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Available Courses\n";
        cout << "4. Search Student\n";
        cout << "5. Update Student\n";
        cout << "6. Delete Student\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            string id, name;
            int age;
            float cgpa;

            cout << "Enter Student Roll Number: ";
            cin >> id;
            cout << "Enter Student Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter Student Age: ";
            cin >> age;
            cout << "Enter Student CGPA: ";
            cin >> cgpa;

            string major = getMajorFromID(id);

            if (major == "CCE")
                CCE.addStudent(id, name, age, cgpa, major);
            else if (major == "CSE")
                CSE.addStudent(id, name, age, cgpa, major);
            else if (major == "EEE")
                EEE.addStudent(id, name, age, cgpa, major);
            else
                Others.addStudent(id, name, age, cgpa, major);

            saveAllToFile(CSE, EEE, CCE, Others);
            break;
        }
        case 2:
        {
            cout << "\n--- All Students ---\n";
            cout << "\nCSE Students:\n";
            CSE.displayStudents();
            cout << "\nEEE Students:\n";
            EEE.displayStudents();
            cout << "\nCCE Students:\n";
            CCE.displayStudents();
            cout << "\nOther Students:\n";
            Others.displayStudents();
            break;
        }
        case 3:
        {
            cout << "\n1. CSE\n2. EEE\n3. CCE\n4. Others\n";
            cout << "Enter your choice: ";
            int courseChoice;
            cin >> courseChoice;
            switch (courseChoice)
            {
            case 1: cseCourses.displayCourses(); break;
            case 2: eeeCourses.displayCourses(); break;
            case 3: cceCourses.displayCourses(); break;
            case 4: otherCourses.displayCourses(); break;
            default: cout << "Invalid choice.\n";
            }
            break;
        }
        case 4:
        {
            cout << "Enter Student ID to search: ";
            string id;
            cin >> id;
            string major = getMajorFromID(id);
            bool found = false;
            if (major == "CCE")       found = CCE.searchStudent(id);
            else if (major == "CSE")  found = CSE.searchStudent(id);
            else if (major == "EEE")  found = EEE.searchStudent(id);
            else                      found = Others.searchStudent(id);
            if (!found)
                cout << "Student not found with ID: " << id << "\n";
            break;
        }
        case 5:
        {
            cout << "Enter Student ID to update: ";
            string id;
            cin >> id;
            string major = getMajorFromID(id);
            bool found = false;
            if (major == "CCE")       found = CCE.updateStudent(id);
            else if (major == "CSE")  found = CSE.updateStudent(id);
            else if (major == "EEE")  found = EEE.updateStudent(id);
            else                      found = Others.updateStudent(id);
            if (!found)
                cout << "Student not found with ID: " << id << "\n";
            else
                saveAllToFile(CSE, EEE, CCE, Others);
            break;
        }
        case 6:
        {
            cout << "Enter Student ID to delete: ";
            string id;
            cin >> id;
            string major = getMajorFromID(id);
            bool found = false;
            if (major == "CCE")       found = CCE.deleteStudent(id);
            else if (major == "CSE")  found = CSE.deleteStudent(id);
            else if (major == "EEE")  found = EEE.deleteStudent(id);
            else                      found = Others.deleteStudent(id);
            if (!found)
                cout << "Student not found with ID: " << id << "\n";
            else
                saveAllToFile(CSE, EEE, CCE, Others);
            break;
        }
        case 7:
            cout << "Exiting. Data saved to " << DB_FILE << ".\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 7);

    return 0;
}
