#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <string>

using namespace std;

// ==========================================
// 1. STUDENT CLASS (Encapsulation & Metrics)
// ==========================================
class Student {
private:
    string name;
    int math, english, computer;
    float attendance;   // percentage (0 - 100)
    float studyHours;   // hours per week

public:
    Student(string n, int m, int e, int c, float att, float hrs)
        : name(n), math(m), english(e), computer(c), attendance(att), studyHours(hrs) {}

    string getName() const { return name; }
    float getAttendance() const { return attendance; }
    float getStudyHours() const { return studyHours; }

    float getMeanScore() const {
        return (math + english + computer) / 3.0f;
    }

    // Standard Deviation of student's own marks (consistency check)
    float getStandardDeviation() const {
        float mean = getMeanScore();
        float variance = (pow(math - mean, 2) + pow(english - mean, 2) + pow(computer - mean, 2)) / 3.0f;
        return sqrt(variance);
    }

    string getWeakestSubject() const {
        if (math <= english && math <= computer) return "Mathematics (" + to_string(math) + ")";
        if (english <= math && english <= computer) return "English (" + to_string(english) + ")";
        return "Computer Science (" + to_string(computer) + ")";
    }

    // Rule-based Risk Modeling (0 to 100 Risk Score)
    int calculateRiskScore() const {
        int risk = 0;
        float avg = getMeanScore();

        if (avg < 50) risk += 45;
        else if (avg < 65) risk += 25;
        else if (avg < 75) risk += 10;

        if (attendance < 65.0f) risk += 35;
        else if (attendance < 75.0f) risk += 20;

        if (studyHours < 5.0f) risk += 20;
        else if (studyHours < 10.0f) risk += 10;

        return (risk > 100) ? 100 : risk;
    }

    string getRiskLevel() const {
        int r = calculateRiskScore();
        if (r >= 60) return "HIGH RISK";
        if (r >= 30) return "MODERATE RISK";
        return "LOW RISK (SAFE)";
    }

    string getRecommendation() const {
        vector<string> tips;
        if (getMeanScore() < 65) tips.push_back("Focus on weakest subject: " + getWeakestSubject());
        if (attendance < 75.0f) tips.push_back("Increase class attendance above 80%");
        if (studyHours < 10.0f) tips.push_back("Add +4 weekly self-study hours");
        if (getStandardDeviation() > 15.0f) tips.push_back("Balance study time across all subjects");

        if (tips.empty()) return "Maintain current momentum; ready for advanced coursework.";

        string result = "";
        for (size_t i = 0; i < tips.size(); i++) {
            result += tips[i];
            if (i + 1 < tips.size()) result += " | ";
        }
        return result;
    }
};

// ==========================================
// 2. ANALYZER CLASS (File I/O & Class Stats)
// ==========================================
class RiskAnalyzer {
private:
    vector<Student> students;

public:
    void createSampleCSV(const string& filename) {
        ofstream out(filename);
        out << "Name,Math,English,Computer,Attendance,StudyHours\n";
        out << "Ayesha Khan,85,78,90,92,16\n";
        out << "Bilal Ahmed,45,52,48,60,4\n";
        out << "Zainab Tariq,72,64,55,74,8\n";
        out << "Hamza Ali,91,84,88,95,18\n";
        out << "Sara Malik,58,49,62,68,6\n";
        out.close();
    }

    bool loadFromCSV(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "[Info] '" << filename << "' not found. Creating sample dataset...\n";
            createSampleCSV(filename);
            file.open(filename);
            if (!file.is_open()) return false;
        }

        students.clear();
        string line;
        getline(file, line); // Skip header row

        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string name, mStr, eStr, cStr, attStr, hrsStr;

            getline(ss, name, ',');
            getline(ss, mStr, ',');
            getline(ss, eStr, ',');
            getline(ss, cStr, ',');
            getline(ss, attStr, ',');
            getline(ss, hrsStr, ',');

            students.emplace_back(
                name, stoi(mStr), stoi(eStr), stoi(cStr), stof(attStr), stof(hrsStr)
            );
        }
        file.close();
        return !students.empty();
    }

    void addStudentManually() {
        string name;
        int m, e, c;
        float att, hrs;

        cin.ignore();
        cout << "Enter Student Name: ";
        getline(cin, name);
        cout << "Math Marks (0-100): "; cin >> m;
        cout << "English Marks (0-100): "; cin >> e;
        cout << "Computer Marks (0-100): "; cin >> c;
        cout << "Attendance % (0-100): "; cin >> att;
        cout << "Weekly Study Hours: "; cin >> hrs;

        students.emplace_back(name, m, e, c, att, hrs);
        cout << "Student added successfully!\n";
    }

    void generateFullReport() const {
        if (students.empty()) {
            cout << "No student records loaded.\n";
            return;
        }

        ofstream reportFile("risk_report.txt");
        float totalClassMean = 0;
        int highRiskCount = 0;

        cout << "\n====================================================================\n";
        cout << "     STUDENT ACADEMIC PERFORMANCE & DROPOUT RISK PREDICTOR (OOP)\n";
        cout << "====================================================================\n";
        reportFile << "STUDENT ACADEMIC PERFORMANCE & DROPOUT RISK REPORT\n\n";

        for (const auto& s : students) {
            float mean = s.getMeanScore();
            float sd = s.getStandardDeviation();
            int riskScore = s.calculateRiskScore();
            string riskLevel = s.getRiskLevel();
            string weakSub = s.getWeakestSubject();
            string plan = s.getRecommendation();

            totalClassMean += mean;
            if (riskScore >= 60) highRiskCount++;

            cout << fixed << setprecision(2);
            cout << "\nStudent: " << s.getName()
                 << " | Mean: " << mean << "%"
                 << " | Std Dev: " << sd
                 << "\nAttendance: " << s.getAttendance() << "%"
                 << " | Study Hrs/Wk: " << s.getStudyHours()
                 << " | Weakest: " << weakSub
                 << "\nRisk Score: " << riskScore << "/100 -> [" << riskLevel << "]"
                 << "\nAction Plan: " << plan << "\n";
            cout << "--------------------------------------------------------------------\n";

            reportFile << s.getName() << " | Mean: " << mean << "% | Risk: "
                       << riskLevel << " (" << riskScore << "/100) | Plan: " << plan << "\n";
        }

        float classAvg = totalClassMean / students.size();
        float varianceSum = 0;
        for (const auto& s : students) {
            varianceSum += pow(s.getMeanScore() - classAvg, 2);
        }
        float classSD = sqrt(varianceSum / students.size());

        cout << "\n=== OVERALL CLASS STATISTICAL SUMMARY ===\n";
        cout << "Total Students Analyzed : " << students.size() << endl;
        cout << "Class Mean Score        : " << classAvg << "%\n";
        cout << "Class Standard Deviation: " << classSD << endl;
        cout << "High-Risk Students      : " << highRiskCount << endl;
        cout << "\n[Saved detailed report to 'risk_report.txt']\n";

        reportFile.close();
    }
};

// ==========================================
// 3. MAIN DRIVER MENU
// ==========================================
int main() {
    RiskAnalyzer analyzer;
    analyzer.loadFromCSV("students.csv");

    int choice;
    do {
        cout << "\n===== ACADEMIC RISK ANALYZER MENU =====\n";
        cout << "1. Run Full Statistical & Risk Analysis (from CSV)\n";
        cout << "2. Add a New Student Record Manually\n";
        cout << "3. Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                analyzer.generateFullReport();
                break;
            case 2:
                analyzer.addStudentManually();
                break;
            case 3:
                cout << "Exiting Analyzer. Good luck!\n";
                break;
            default:
                cout << "Invalid option!\n";
        }
    } while (choice != 3);

    return 0;
}
