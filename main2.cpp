
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

//       **************************************************************** Base User *************************************************************
class User {
protected:
    string username;
    string password;
public:
    User(string u="", string p=""): username(u), password(p) {}
    string getUsername() const { return username; }
    string getPassword() const { return password; }
};

//        **************************************************************** Lecture ***************************************************************
class Lecture {
    string title, content;
public:
    Lecture(string t="", string c=""): title(t), content(c) {}
    string getTitle() const { return title; }
    string getContent() const { return content; }
};

//         ***************************************************************** Quiz ***************************************************************
class Quiz {
    string question, answer;
    int marks;
public:
    Quiz(string q="", string a="", int m=0): question(q), answer(a), marks(m) {}
    string getQuestion() const { return question; }
    string getAnswer() const { return answer; }
    int getMarks() const { return marks; }
};

//        **************************************************************** Assignment ************************************************************
class Assignment {
    string desc;
public:
    Assignment(string d=""): desc(d) {}
    string getDesc() const { return desc; }
};

//          ************************************************************ Forward Declaration *****************************************************
class Instructor;

//          ************************************************************** Course ****************************************************************
class Course {
public:
    string name, code;
    Instructor* instructor;
    vector<Lecture> lectures;
    vector<Quiz> quizzes;
    vector<Assignment> assignments;

    Course(string n="", string c=""): name(n), code(c), instructor(nullptr) {}

    void addLecture(Lecture l) { lectures.push_back(l); }
    void addQuiz(Quiz q) { quizzes.push_back(q); }
    void addAssignment(Assignment a) { assignments.push_back(a); }

    void removeLecture(int index) {
        if(index >=0 && index < lectures.size()) lectures.erase(lectures.begin()+index);
    }

    void removeQuiz(int index) {
        if(index >=0 && index < quizzes.size()) quizzes.erase(quizzes.begin()+index);
    }

    void removeAssignment(int index) {
        if(index >=0 && index < assignments.size()) assignments.erase(assignments.begin()+index);
    }

    void showLectures() { 
        for(int i=0;i<lectures.size();i++)
            cout << i << ". " << lectures[i].getTitle() << "\n" << lectures[i].getContent() << "\n";
    }
    void showAssignments() {
        for(int i=0;i<assignments.size();i++)
            cout << i << ". " << assignments[i].getDesc() << "\n";
    }
    void showQuizzes() {
        for(int i=0;i<quizzes.size();i++)
            cout << i << ". " << quizzes[i].getQuestion() << " (" << quizzes[i].getMarks() << ")\n";
    }
};

//                      ******************************************* Derived Student ***********************************************************
class Student: public User {
    int id;
    vector<Course*> enrolled;
    int totalMarks = 0;
    int obtainedMarks = 0;
    int assignmentsDone = 0;
public:
    Student(string u="", string p="", int i=0): User(u,p), id(i) {}

    int getId() const { return id; }
    int getAssignmentsDone() const { return assignmentsDone; }
    int getObtainedMarks() const { return obtainedMarks; }
    int getTotalMarks() const { return totalMarks; }

    void enroll(Course* c) {
        enrolled.push_back(c);
        cout << "? Enrolled in " << c->name << "\n";
    }

    void unenroll(string code) {
        for(int i=0;i<enrolled.size();i++){
            if(enrolled[i]->code == code){
                cout << "? Unenrolled from " << enrolled[i]->name << "\n";
                enrolled.erase(enrolled.begin()+i);
                return;
            }
        }
        cout << "? Not enrolled in this course.\n";
    }

    void showCourses() {
        cout << "--- My Courses ---\n";
        for(auto &c: enrolled)
            cout << c->name << " (" << c->code << ")\n";
    }
    void viewLectures(string code) {
        for(auto &c: enrolled)
            if(c->code==code) c->showLectures();
    }
    void viewAssignments(string code) {
        for(auto &c: enrolled)
            if(c->code==code) c->showAssignments();
    }
    void attemptQuizzes(string code) {
        for(auto &c: enrolled) {
            if(c->code==code) {
                cin.ignore();
                for(auto &q: c->quizzes) {
                    string ans;
                    cout << q.getQuestion() << " ? ";
                    getline(cin, ans);
                    totalMarks += q.getMarks();
                    if(ans == q.getAnswer()) {
                        cout << "? Correct (" << q.getMarks() << ")\n";
                        obtainedMarks += q.getMarks();
                    } else {
                        cout << "? Wrong (0)\n";
                    }
                }
            }
        }
    }
    void submitAssignment(string code) {
        for(auto &c: enrolled) {
            if(c->code==code) {
                c->showAssignments();
                assignmentsDone++;
                cout << "? Assignment submitted!\n";
            }
        }
    }
    void viewProgress() {
        cout << "\n===== Progress Report =====\n";
        cout << "Student: " << username << " (ID: " << id << ")\n";
        cout << "Assignments submitted: " << assignmentsDone << "\n";
        cout << "Quiz Marks: " << obtainedMarks << "/" << totalMarks << "\n";
        cout << "===========================\n";
    }

    //            --------------------------------------------------- Serialization for saving progress -------------------------------------------------
    string serialize() {
        return username + "|" + password + "|" + to_string(id) + "|" + to_string(assignmentsDone) + "|" + to_string(obtainedMarks) + "|" + to_string(totalMarks) + "\n";
    }

    void deserialize(string data) {
        size_t pos=0, prev=0; vector<string> tokens;
        while((pos=data.find('|',prev))!=string::npos){
            tokens.push_back(data.substr(prev,pos-prev));
            prev=pos+1;
        }
        tokens.push_back(data.substr(prev));
        if(tokens.size()==6){
            username = tokens[0];
            password = tokens[1];
            id = stoi(tokens[2]);
            assignmentsDone = stoi(tokens[3]);
            obtainedMarks = stoi(tokens[4]);
            totalMarks = stoi(tokens[5]);
        }
    }
};

//                     ************************************************** Derived Instructor ******************************************************
class Instructor: public User {
    int id;
public:
    Instructor(string u="", string p="", int i=0): User(u,p), id(i) {}
    int getId() const { return id; }

    void addLecture(Course* c) {
        cin.ignore();
        string t, cont;
        cout << "Enter lecture title: "; getline(cin, t);
        cout << "Enter lecture content: "; getline(cin, cont);
        c->addLecture(Lecture(t, cont));
        cout << "? Lecture added!\n";
    }
    void addAssignment(Course* c) {
        cin.ignore();
        string d; cout << "Enter assignment desc: "; getline(cin, d);
        c->addAssignment(Assignment(d));
        cout << "? Assignment added!\n";
    }
    void addQuiz(Course* c) {
        cin.ignore();
        string q,a; int m;
        cout << "Enter question: "; getline(cin, q);
        cout << "Enter answer: "; getline(cin, a);
        cout << "Enter marks: "; cin >> m;
        c->addQuiz(Quiz(q,a,m));
        cout << "? Quiz added!\n";
    }

    void deleteLecture(Course* c){
        c->showLectures();
        int idx; cout << "Enter lecture index to delete: "; cin >> idx;
        c->removeLecture(idx);
        cout << "? Lecture deleted.\n";
    }

    void deleteAssignment(Course* c){
        c->showAssignments();
        int idx; cout << "Enter assignment index to delete: "; cin >> idx;
        c->removeAssignment(idx);
        cout << "? Assignment deleted.\n";
    }

    void deleteQuiz(Course* c){
        c->showQuizzes();
        int idx; cout << "Enter quiz index to delete: "; cin >> idx;
        c->removeQuiz(idx);
        cout << "? Quiz deleted.\n";
    }
};

//            **************************************************************** System ***************************************************************
class System {
public:
    vector<Student> students;
    vector<Instructor> instructors;
    vector<Course> courses;

    System() {
        courses.push_back(Course("OOP","301"));
        courses.push_back(Course("DS","302"));
        courses.push_back(Course("DBMS","303"));

        instructors.push_back(Instructor("Ali","123",1));
        instructors.push_back(Instructor("Sara","456",2));
        instructors.push_back(Instructor("Ahmed","789",3));

        courses[0].instructor = &instructors[0];
        courses[1].instructor = &instructors[1];
        courses[2].instructor = &instructors[2];
    }

    void saveStudents() {
        ofstream f("students.txt");
        for(auto &s: students) f << s.serialize();
    }

    void loadStudents() {
        ifstream f("students.txt");
        string line;
        while(getline(f,line)){
            Student s;
            s.deserialize(line);
            students.push_back(s);
        }
    }

    Student* loginStudent(string u,string p){
        for(auto &s: students) if(s.getUsername()==u && s.getPassword()==p) return &s;
        return nullptr;
    }

    Instructor* loginInstructor(string u,string p){
        for(auto &i: instructors) if(i.getUsername()==u && i.getPassword()==p) return &i;
        return nullptr;
    }

    Course* findCourse(string c){
        for(auto &co: courses) if(co.code==c) return &co;
        return nullptr;
    }

    void showCourses(){
        cout<<"===== Courses =====\n";
        for(auto &c: courses){
            cout<<"Course: "<<c.name<<" ("<<c.code<<")";
            if(c.instructor) cout<<" | Instructor: "<<c.instructor->getUsername();
            cout<<"\n";
        }
    }

    void deleteStudent(){
        cout << "Students List:\n";
        for(int i=0;i<students.size();i++)
            cout << i << ". " << students[i].getUsername() << "\n";
        int idx; cout << "Enter index of student to delete: "; cin >> idx;
        if(idx>=0 && idx<students.size()){
            cout << "? Student " << students[idx].getUsername() << " deleted.\n";
            students.erase(students.begin()+idx);
        }
    }

    void showAllProgress() {
        cout << "\n===== Students Progress =====\n";
        for(auto &s : students) {
            cout << "Student: " << s.getUsername() << " (ID: " << s.getId() << ")\n";
            cout << "Assignments submitted: " << s.getAssignmentsDone() << "\n";
            cout << "Quiz Marks: " << s.getObtainedMarks() << "/" << s.getTotalMarks() << "\n";
            cout << "-----------------------------\n";
        }
    }
};

//                    ********************************************************** MAIN ***************************************************************
int main(){
    System sys;
    sys.loadStudents();

    int opt;
    while(true){
        cout<<"\n===== LMS Menu =====\n";
        cout<<"1. Student SignUp\n2. Student Login\n3. Show Courses\n4. Instructor Login\n5. Delete Student\n6. Exit\nChoose: ";
        cin>>opt;

        if(opt==1){
            string u,p; int id;
            cin.ignore();
            cout<<"Username: "; getline(cin,u);
            cout<<"Password: "; getline(cin,p);
            cout<<"ID: "; cin>>id;
            sys.students.push_back(Student(u,p,id));
            sys.saveStudents();
            cout<<"? Student created!\n";
        }
        else if(opt==2){
            string u,p; cin.ignore();
            cout<<"Username: "; getline(cin,u);
            cout<<"Password: "; getline(cin,p);
            Student* s = sys.loginStudent(u,p);
            if(!s){ cout<<"? Invalid login\n"; continue;}
            cout<<"? Welcome "<<s->getUsername()<<"\n";

            int ch;
            while(true){
                cout<<"\n--- Student Menu ---\n1. Show Courses\n2. Enroll\n3. My Courses\n4. View Lectures\n5. View Assignments\n6. Attempt Quizzes\n7. Submit Assignment\n8. Unenroll Course\n9. View Progress\n10. Logout\nChoose: ";
                cin>>ch;
                if(ch==1) sys.showCourses();
                else if(ch==2){ string c; cout<<"Course code: "; cin>>c; Course* co=sys.findCourse(c); if(co) s->enroll(co); }
                else if(ch==3) s->showCourses();
                else if(ch==4){ string c; cout<<"Course code: "; cin>>c; s->viewLectures(c); }
                else if(ch==5){ string c; cout<<"Course code: "; cin>>c; s->viewAssignments(c); }
                else if(ch==6){ string c; cout<<"Course code: "; cin>>c; s->attemptQuizzes(c); }
                else if(ch==7){ string c; cout<<"Course code: "; cin>>c; s->submitAssignment(c); }
                else if(ch==8){ string c; cout<<"Course code: "; cin>>c; s->unenroll(c); }
                else if(ch==9){ s->viewProgress(); }
                else break;
                sys.saveStudents();
            }
        }
        else if(opt==3) sys.showCourses();
        else if(opt==4){
            string u,p; cin.ignore();
            cout<<"Username: "; getline(cin,u);
            cout<<"Password: "; getline(cin,p);
            Instructor* ins = sys.loginInstructor(u,p);
            if(!ins){ cout<<"? Invalid login\n"; continue;}
            cout<<"? Welcome Instructor "<<ins->getUsername()<<"\n";

            int ch;
            while(true){
                cout<<"\n--- Instructor Menu ---\n1. Add Lecture\n2. Add Assignment\n3. Add Quiz\n4. Delete Lecture\n5. Delete Assignment\n6. Delete Quiz\n7. View Students Progress\n8. Back\nChoose: ";
                cin>>ch;
                if(ch==1){ string c; cout<<"Course code: "; cin>>c; Course* co=sys.findCourse(c); if(co) ins->addLecture(co); }
                else if(ch==2){ string c; cout<<"Course code: "; cin>>c; Course* co=sys.findCourse(c); if(co) ins->addAssignment(co); }
                else if(ch==3){ string c; cout<<"Course code: "; cin>>c; Course* co=sys.findCourse(c); if(co) ins->addQuiz(co); }
                else if(ch==4){ string c; cout<<"Course code: "; cin>>c; Course* co=sys.findCourse(c); if(co) ins->deleteLecture(co); }
                else if(ch==5){ string c; cout<<"Course code: "; cin>>c; Course* co=sys.findCourse(c); if(co) ins->deleteAssignment(co); }
                else if(ch==6){ string c; cout<<"Course code: "; cin>>c; Course* co=sys.findCourse(c); if(co) ins->deleteQuiz(co); }
                else if(ch==7){ sys.showAllProgress(); }
                else break;
            }
        }
        else if(opt==5){ sys.deleteStudent(); sys.saveStudents(); }
        else break;
    }
    cout<<"Exiting LMS...\n";
}

//                **************************************************************************************************************************************